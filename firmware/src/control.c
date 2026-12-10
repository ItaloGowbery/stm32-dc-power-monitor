#include "control.h"

#include "acquisition.h"
#include "board.h"
#include "i2c.h"
#include "protection.h"
#include "stm32f411xe.h"

enum {
    SAMPLE_PERIOD_MS = 4, INA_SETTLE_TICKS = 2, INA_POLL_LIMIT_MS = 5,
    CONFIG_RETRY_MS = 100, OLED_RETRY_MS = 100,
    PIN_REARM = 0, PIN_SELECTOR = 1, PIN_PG = 13
};

static protection state;
/* The ISR owns the state. Foreground updates the shared reading with IRQs masked. */
static power_reading reading;
static volatile bool ready;
static volatile bool display_responsive;
static bool configured, conversion_pending;
static uint32_t triggered_at, last_config, last_probe, last_feed;

typedef struct {
    power_state state;
    trip_reason reason;
    int32_t limit_ua;
    bool fresh;
} control_snapshot;

static control_snapshot snapshot(uint32_t now)
{
    const uint32_t mask = __get_PRIMASK();
    __disable_irq();
    const control_snapshot result = {state.state, state.reason, state.limit_ua,
                                     protection_reading_fresh(&reading, now)};
    __set_PRIMASK(mask);
    return result;
}

static void publish(uint32_t at, uint32_t vin, int32_t current_ua, bool valid)
{
    const uint32_t mask = __get_PRIMASK();
    __disable_irq();
    reading.at_ms = at;
    reading.vin_mv = vin;
    reading.current_ua = current_ua;
    reading.valid = valid;
    __set_PRIMASK(mask);
}

bool control_init(void)
{
    i2c_init();
    analog_init();
    GPIOB->MODER &= ~((3UL << (2U * PIN_REARM)) | (3UL << (2U * PIN_SELECTOR)) | (3UL << (2U * PIN_PG)));
    GPIOB->PUPDR &= ~((3UL << (2U * PIN_REARM)) | (3UL << (2U * PIN_SELECTOR)) | (3UL << (2U * PIN_PG)));
    if (!board_watchdog_start()) return false;

    const uint32_t now = board_millis();
    protection_init(&state, now);
    last_feed = now;
    last_config = now - CONFIG_RETRY_MS;
    last_probe = now - OLED_RETRY_MS;
    /* The first collection is at least six ticks after VIN sense was enabled. */
    triggered_at = now;
    __DMB();
    ready = true;
    return true;
}

void control_tick(uint32_t now)
{
    if (!ready) return;
    const uint32_t pins = GPIOB->IDR;
    const power_state previous = state.state;
    protection_tick(&state, now, &reading, (pins & (1UL << PIN_PG)) != 0U,
                    (pins & (1UL << PIN_REARM)) == 0U, (pins & (1UL << PIN_SELECTOR)) == 0U,
                    display_responsive);
    if (previous != state.state) {
        board_apply_control(protection_load_enabled(&state), state.state == POWER_ON,
                            state.state == POWER_TRIP);
        if (state.state == POWER_TRIP) display_responsive = false;
    }
}

static void acquisition(uint32_t now)
{
    if (!configured) {
        if ((now - last_config) >= CONFIG_RETRY_MS) {
            last_config = now;
            configured = ina219_configure() == ACQ_OK;
        }
        return;
    }

    const uint32_t age = now - triggered_at;
    if (!conversion_pending) {
        if (age < SAMPLE_PERIOD_MS) return;
        triggered_at = now;
        conversion_pending = ina219_trigger() == ACQ_OK;
        if (conversion_pending) return;
    } else {
        if (age < INA_SETTLE_TICKS) return;
        int32_t current_ua;
        const acq_status status = ina219_poll_current(&current_ua);
        if (status == ACQ_PENDING && (board_millis() - triggered_at) < INA_POLL_LIMIT_MS) return;
        analog_sample adc;
        if (status == ACQ_OK && analog_read(&adc) == ACQ_OK) {
            const power_reading sample = {triggered_at, adc.vin_mv, current_ua, true};
            if (protection_reading_fresh(&sample, board_millis())) {
                publish(sample.at_ms, sample.vin_mv, sample.current_ua, true);
                conversion_pending = false;
                return;
            }
        }
    }

    publish(now, 0, 0, false);
    configured = false;
    conversion_pending = false;
    last_config = board_millis();
}

static void transmit_state(control_snapshot sample)
{
    static const char *const states[] = {"INIT", "READY", "START", "ON", "TRIP"};
    static const char *const causes[] = {"NONE", "SENSOR", "OC", "UV", "OV", "PG_TIMEOUT", "PG_LOST", "SELECT"};
    static const char *parts[6];
    static const char *cursor;
    static unsigned part = 6;
    static power_state last_state;
    static trip_reason last_reason;
    static int32_t last_limit;
    static bool sent_initial;

    if (part == 6) {
        if (sent_initial && sample.state == last_state && sample.reason == last_reason &&
            sample.limit_ua == last_limit) return;
        parts[0] = "STATE ";
        parts[1] = states[sample.state];
        parts[2] = " cause=";
        parts[3] = causes[sample.reason];
        parts[4] = sample.limit_ua == 500000 ? " lim_ma=500" : " lim_ma=1500";
        parts[5] = "\r\n";
        part = 0;
        cursor = parts[0];
        sent_initial = true;
        last_state = sample.state;
        last_reason = sample.reason;
        last_limit = sample.limit_ua;
    }
    for (unsigned byte = 0; byte < 8 && part < 6; ++byte) {
        if (!board_uart_try_putc(*cursor)) return;
        if (*++cursor == '\0' && ++part < 6) cursor = parts[part];
    }
}

void control_foreground(void)
{
    uint32_t now = board_millis();
    acquisition(now);
    now = board_millis();
    const control_snapshot sample = snapshot(now);
    const bool enabled = sample.state == POWER_START || sample.state == POWER_ON;
    if (!enabled && !display_responsive && (now - last_probe) >= OLED_RETRY_MS) {
        last_probe = now;
        const i2c_result a = i2c_write(0x3c, NULL, 0);
        const i2c_result b = i2c_write(0x3d, NULL, 0);
        display_responsive = (a == I2C_OK && b == I2C_NACK) || (b == I2C_OK && a == I2C_NACK);
    }
    if (now != last_feed && ((enabled && sample.fresh) || (!enabled && board_load_is_low()))) {
        board_watchdog_refresh();
        last_feed = now;
    }
    transmit_state(sample);
}
