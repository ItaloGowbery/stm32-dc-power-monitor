#include "button.h"
#include "gpio.h"
#include "monitor.h"
#include "oled_text.h"
#include "timebase.h"

#if OLED_ROWS != 32 && OLED_ROWS != 64
#error "OLED_ROWS precisa ser 32 ou 64"
#endif
#if SHUNT_MOHM < 0 || ALERT_MA < 0
#error "SHUNT_MOHM e ALERT_MA devem ser nao negativos"
#endif

enum { SAMPLE_MS = 200, DISPLAY_MS = 500 };

static volatile uint32_t page_events;
static volatile uint32_t reset_events;
static monitor_t monitor;
static ina219_sample_t measurement;
static ina219_status_t sensor_status;
static uint8_t oled_address;

static void button_on_tick(void)
{
    switch (button_tick()) {
    case BUTTON_SHORT_PRESS: ++page_events; break;
    case BUTTON_LONG_PRESS: ++reset_events; break;
    case BUTTON_NONE: break;
    }
}

static bool over_limit(void)
{
    return monitor.valid && ALERT_MA != 0 && monitor.current_ma > ALERT_MA;
}

static i2c_result_t show_line(uint8_t row, const char *text)
{
    /* On the 64-row yellow/blue module, pages 0 and 1 form the yellow header. */
    const bool large = OLED_ROWS == 64;
    return oled_line(oled_address, (uint8_t)(row * (large ? 2U : 1U)), text, large);
}

static i2c_result_t show_value(uint8_t row, char label, int64_t milli, const char *unit)
{
    char line[28];
    char *out = line;
    *out++ = label;
    *out++ = ' ';
    if (milli < 0) {
        *out++ = '-';
    }
    const uint64_t value = milli < 0 ? (uint64_t)(-(milli + 1)) + 1U : (uint64_t)milli;
    uint64_t whole = value / 1000U;
    char reversed[18];
    unsigned digits = 0;
    do {
        reversed[digits++] = (char)('0' + whole % 10U);
        whole /= 10U;
    } while (whole != 0U);
    while (digits != 0U) {
        *out++ = reversed[--digits];
    }
    *out++ = '.';
    *out++ = (char)('0' + value / 100U % 10U);
    *out++ = (char)('0' + value / 10U % 10U);
    *out++ = (char)('0' + value % 10U);
    *out++ = ' ';
    while (*unit != '\0') {
        *out++ = *unit++;
    }
    *out = '\0';
    return show_line(row, line);
}

static bool display_initialize(void)
{
    oled_address = i2c_write(0x3C, NULL, 0) == I2C_ACK ? 0x3C : 0x3D;
    return ssd1306_init(oled_address, OLED_ROWS) == I2C_ACK &&
           oled_clear(oled_address, OLED_ROWS) == I2C_ACK;
}

static bool show_energy_hint(void)
{
    const uint8_t page = OLED_ROWS == 64 ? 6U : 3U;
    if (oled_line(oled_address, page, "ZERAR - SEGURE 2 S", false) != I2C_ACK) {
        return false;
    }
    /* Clear the lower half of the previous screen's large last line. */
    return OLED_ROWS == 32 || oled_line(oled_address, 7, "", false) == I2C_ACK;
}

static bool display_measurements(bool energy_page)
{
    if (sensor_status != INA219_OK) {
        return show_line(0, "FALHA INA219") == I2C_ACK &&
               show_line(1, "V ---") == I2C_ACK &&
               show_line(2, "I ---") == I2C_ACK &&
               show_line(3, "P ---") == I2C_ACK;
    }
    if (!monitor.valid) {
        return show_line(0, "CONFIGURE SHUNT") == I2C_ACK &&
               show_value(1, 'V', measurement.bus_mv, "V") == I2C_ACK &&
               show_value(2, 'S', measurement.shunt_uv, "MV") == I2C_ACK &&
               show_line(3, "I E P INDISPONIVEIS") == I2C_ACK;
    }
    const char *status = over_limit() ? "CORRENTE ALTA" : (ALERT_MA != 0 ? "NORMAL" : "SEM LIMIAR");
    if (show_line(0, status) != I2C_ACK) {
        return false;
    }
    if (energy_page) {
        return show_value(1, 'E', (int64_t)(monitor.energy_uwh / 1000U), "WH") == I2C_ACK &&
               show_value(2, 'L', ALERT_MA, "A") == I2C_ACK &&
               show_energy_hint();
    }
    return show_value(1, 'V', measurement.bus_mv, "V") == I2C_ACK &&
           show_value(2, 'I', monitor.current_ma, "A") == I2C_ACK &&
           show_value(3, 'P', monitor.power_mw, "W") == I2C_ACK;
}

int main(void)
{
    gpio_init_button();
    board_start_timebase(button_on_tick);
    i2c_init();
    bool display_ready = display_initialize();
    uint32_t sampled_at = board_millis() - SAMPLE_MS;
    uint32_t displayed_at = board_millis() - DISPLAY_MS;
    uint32_t previous_page = 0;
    uint32_t previous_reset = 0;

    for (;;) {
        const uint32_t now = board_millis();
        const uint32_t page = page_events;
        const uint32_t reset = reset_events;
        if (reset != previous_reset) {
            monitor_reset_energy(&monitor, now);
        }
        if (now - sampled_at >= SAMPLE_MS) {
            sampled_at = now;
            sensor_status = ina219_sample(&measurement);
            if (sensor_status == INA219_OK) {
                monitor_update(&monitor, &measurement, board_millis(), SHUNT_MOHM);
            } else {
                monitor.valid = false;
            }
            gpio_set_alert(sensor_status != INA219_OK || over_limit());
        }
        if (now - displayed_at >= DISPLAY_MS || page != previous_page || reset != previous_reset) {
            displayed_at = now;
            if (!display_ready) {
                display_ready = display_initialize();
            }
            if (display_ready) {
                display_ready = display_measurements((page & 1U) != 0U);
            }
        }
        previous_page = page;
        previous_reset = reset;
        __asm volatile ("wfi");
    }
}
