#include "control.h"

#include "acquisition.h"
#include "board.h"
#include "i2c.h"
#include "monitor.h"
#include "oled.h"
#include "protection.h"
#include "stm32f411xe.h"

enum {
    SAMPLE_PERIOD_MS = 4, INA_SETTLE_TICKS = 2, INA_POLL_LIMIT_MS = 5,
    CONFIG_RETRY_MS = 100, UI_PERIOD_MS = 250, INA_AUDIT_PERIOD_SAMPLES = 4,
    PIN_MENU = 1, PIN_REARM = 0, PIN_SELECTOR = 1, PIN_PG = 13
};

static protection state;
/* SysTick owns the state. Foreground commits shared readings with IRQs masked. */
static power_reading reading;
static uint32_t load_mv, epochs;
static unsigned valid_channels;
static uint64_t visible_energy;
static volatile bool ready, display_responsive, energy_page;
static debounced_input menu;
static bool menu_was_released;
static energy_meter energy;
static bool configured, conversion_pending;
static uint32_t triggered_at, last_config, last_display, last_feed;
static unsigned samples_until_audit;
static ina_audit next_audit;

static monitor_frame frame_at(uint32_t now)
{
    const unsigned valid = now - reading.at_ms < MAX_SAMPLE_AGE_MS ? valid_channels : 0U;
    return (monitor_frame){((uint64_t)epochs << 32) | now, visible_energy, reading.vin_mv,
                           load_mv, reading.current_ua, state.limit_ua, state.state, state.reason, valid};
}

static monitor_frame snapshot(void)
{
    const uint32_t mask = __get_PRIMASK();
    __disable_irq();
    const monitor_frame result = frame_at(board_millis());
    __set_PRIMASK(mask);
    return result;
}

static void record_notice(monitor_kind kind)
{
    const uint32_t mask = __get_PRIMASK();
    __disable_irq();
    const monitor_frame frame = frame_at(board_millis());
    monitor_event(kind, &frame);
    __set_PRIMASK(mask);
}

static void publish(uint32_t at, uint32_t vin, uint32_t vout, int32_t current_ua, unsigned valid)
{
    const uint32_t mask = __get_PRIMASK();
    __disable_irq();
    const uint32_t now = board_millis();
    if (now - at >= MAX_SAMPLE_AGE_MS) valid = 0;
    reading.at_ms = at;
    reading.vin_mv = vin;
    reading.current_ua = current_ua;
    reading.valid = valid == (MONITOR_VIN | MONITOR_LOAD);
    load_mv = vout;
    valid_channels = valid;
    const monitor_frame frame = frame_at(now);
    __set_PRIMASK(mask);

    const monitor_kind notice = monitor_integrate(&energy, &frame, at);
    __disable_irq();
    visible_energy = energy.total_uwh;
    if (notice != MONITOR_SAMPLE) record_notice(notice);
    __set_PRIMASK(mask);
}

bool control_init(void)
{
    i2c_init();
    analog_init();
    GPIOA->MODER &= ~(3UL << (2U * PIN_MENU));
    GPIOA->PUPDR &= ~(3UL << (2U * PIN_MENU));
    GPIOB->MODER &= ~((3UL << (2U * PIN_REARM)) | (3UL << (2U * PIN_SELECTOR)) | (3UL << (2U * PIN_PG)));
    GPIOB->PUPDR &= ~((3UL << (2U * PIN_REARM)) | (3UL << (2U * PIN_SELECTOR)) | (3UL << (2U * PIN_PG)));
    if (!board_watchdog_start()) return false;

    const uint32_t now = board_millis();
    protection_init(&state, now);
    last_feed = now;
    last_config = now - CONFIG_RETRY_MS;
    last_display = now - SAMPLE_PERIOD_MS;
    /* The first collection is at least six ticks after VIN sense was enabled. */
    triggered_at = now;
    record_notice(MONITOR_RESET);
    __DMB();
    ready = true;
    return true;
}

void control_tick(uint32_t now)
{
    if (!ready) return;
    if (now == 0U) ++epochs;
    const uint32_t pins = GPIOB->IDR;
    const power_state previous = state.state;
    const int32_t previous_limit = state.limit_ua;
    protection_tick(&state, now, &reading, (pins & (1UL << PIN_PG)) != 0U,
                    (pins & (1UL << PIN_REARM)) == 0U, (pins & (1UL << PIN_SELECTOR)) == 0U,
                    display_responsive);
    if (previous != state.state) {
        board_apply_control(protection_load_enabled(&state), state.state == POWER_ON,
                            state.state == POWER_TRIP);
    }
    if (previous != state.state || previous_limit != state.limit_ua) {
        const monitor_frame frame = frame_at(now);
        monitor_event(MONITOR_STATE, &frame);
    }

    const bool menu_down = (GPIOA->IDR & (1UL << PIN_MENU)) == 0U;
    if (protection_debounce(&menu, menu_down, now) && !menu_down) {
        if (menu_was_released) energy_page = !energy_page;
        menu_was_released = true;
    }
}

/* Bus opportunity immediately after a trigger; the INA219 converts independently. */
static bool acquisition(uint32_t now)
{
    if (!configured) {
        if (now - last_config >= CONFIG_RETRY_MS) {
            last_config = now;
            configured = ina219_configure() == ACQ_OK;
            if (configured) {
                samples_until_audit = 0;
                next_audit = INA_AUDIT_CAL;
                return false;
            }
        }
        if (now - last_display < SAMPLE_PERIOD_MS) return false;
        analog_sample adc = {0};
        const bool vin_ok = analog_read(&adc) == ACQ_OK;
        publish(board_millis(), adc.vin_mv, 0, 0, vin_ok ? MONITOR_VIN : 0U);
        return true;
    }

    const uint32_t age = now - triggered_at;
    if (!conversion_pending) {
        if (age < SAMPLE_PERIOD_MS) return false;
        triggered_at = now;
        conversion_pending = ina219_trigger() == ACQ_OK;
        if (conversion_pending) return board_millis() == now;
        publish(now, 0, 0, 0, 0);
    } else {
        if (age < INA_SETTLE_TICKS) return false;
        uint32_t vout = 0;
        int32_t current_ua = 0;
        const ina_audit audit = samples_until_audit == 0U ? next_audit : INA_AUDIT_NONE;
        const acq_status status = ina219_poll(&vout, &current_ua, audit);
        if (status == ACQ_PENDING && board_millis() - triggered_at < INA_POLL_LIMIT_MS) return false;
        analog_sample adc = {0};
        const bool vin_ok = analog_read(&adc) == ACQ_OK;
        const unsigned valid = (vin_ok ? MONITOR_VIN : 0U) | (status == ACQ_OK ? MONITOR_LOAD : 0U);
        publish(triggered_at, adc.vin_mv, vout, current_ua, valid);
        conversion_pending = false;
        if (status == ACQ_OK) {
            if (audit != INA_AUDIT_NONE) {
                samples_until_audit = INA_AUDIT_PERIOD_SAMPLES - 1U;
                next_audit = audit == INA_AUDIT_CAL ? INA_AUDIT_CURRENT : INA_AUDIT_CAL;
            } else {
                --samples_until_audit;
            }
            return false;
        }
        if (status == ACQ_CAL_CHANGED) record_notice(MONITOR_INA_CAL);
        if (status == ACQ_INCONSISTENT) record_notice(MONITOR_INA_MISMATCH);
    }

    configured = false;
    conversion_pending = false;
    last_config = board_millis();
    return false;
}

static void update_display(bool enabled)
{
    static oled_status reported;
    const oled_status result = oled_step(!enabled);
    last_display = board_millis();
    display_responsive = result == OLED_READY;
    if (result != reported && result != OLED_STARTING) {
        if (result == OLED_READY) {
            record_notice(MONITOR_OLED_OK);
        } else if (result == OLED_FAILED) {
            record_notice(MONITOR_OLED_LOST);
        }
        reported = result;
    }
}

void control_foreground(void)
{
    static uint32_t last_ui;
    static bool shown_energy;
    static power_state shown_state;
    const bool display_slot = acquisition(board_millis());
    monitor_frame sample = snapshot();
    const bool enabled = sample.state == POWER_START || sample.state == POWER_ON;
    if (display_slot && (uint32_t)sample.time_ms == board_millis()) {
        update_display(enabled);
        sample = snapshot();
    }

    const uint32_t now = (uint32_t)sample.time_ms;
    const bool still_enabled = sample.state == POWER_START || sample.state == POWER_ON;
    if (energy.tracking && sample.valid != (MONITOR_VIN | MONITOR_LOAD)) {
        energy.tracking = false;
        record_notice(MONITOR_GAP);
    }
    if (now != last_feed && ((still_enabled && sample.valid == (MONITOR_VIN | MONITOR_LOAD)) ||
                             (!still_enabled && board_load_is_low()))) {
        board_watchdog_refresh();
        last_feed = now;
    }
    const bool page = energy_page;
    if (sample.state != shown_state || page != shown_energy || now - last_ui >= UI_PERIOD_MS) {
        oled_render(&sample, page);
        shown_state = sample.state;
        shown_energy = page;
        last_ui = now;
    }
    monitor_uart(&sample);
}
