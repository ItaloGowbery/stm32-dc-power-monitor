#include "button.h"
#include "gpio.h"
#include "i2c.h"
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
static uint8_t detected_ina_address;
static bool ina_address_scan_done;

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

static ina219_status_t sample_sensor(void)
{
    const ina219_status_t status = ina219_sample(&measurement);
    if (status == INA219_BUS || status == INA219_TIMEOUT) {
        /* Recover now; the next scheduled sample retries without hiding this failure. */
        i2c_init();
    }
    return status;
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

static i2c_result_t show_energy(uint64_t energy_uwh)
{
    char line[32];
    char reversed[20];
    char *out = line;
    unsigned digits = 0;
    uint64_t value = energy_uwh;
    *out++ = 'E';
    *out++ = ' ';
    do {
        reversed[digits++] = (char)('0' + value % 10U);
        value /= 10U;
    } while (value != 0U);
    while (digits != 0U) {
        *out++ = reversed[--digits];
    }
    *out++ = ' ';
    *out++ = 'u';
    *out++ = 'W';
    *out++ = 'h';
    *out = '\0';
    return show_line(1, line);
}

static bool display_initialize(void)
{
    oled_address = i2c_write(0x3C, NULL, 0) == I2C_ACK ? 0x3C : 0x3D;
    return ssd1306_init(oled_address, OLED_ROWS) == I2C_ACK &&
           oled_clear(oled_address, OLED_ROWS) == I2C_ACK;
}

static const char *i2c_failure_text(void)
{
    switch ((i2c_result_t)ina219_last_i2c_result) {
    case I2C_NACK: return "I2C NACK";
    case I2C_TIMEOUT: return "I2C TIMEOUT";
    case I2C_ERROR: return "I2C ERROR";
    case I2C_ACK: return "ADC TIMEOUT";
    default: return "ERRO DESCONH.";
    }
}

static const char *ina219_stage_text(void)
{
    switch (ina219_last_i2c_stage) {
    case 1: return "CONFIG WRITE";
    case 2: return "BUS POINTER";
    case 3: return "BUS READ";
    case 4: return "SHUNT POINTER";
    case 5: return "SHUNT READ";
    default: return "CONVERSAO";
    }
}

static const char *i2c_phase_text(void)
{
    switch ((i2c_phase_t)ina219_last_i2c_phase) {
    case I2C_PHASE_ADDRESS: return "PHASE ADDRESS";
    case I2C_PHASE_WRITE_DATA: return "PHASE TX DATA";
    case I2C_PHASE_READ_DATA: return "PHASE RX DATA";
    case I2C_PHASE_NONE: return "PHASE UNKNOWN";
    default: return "PHASE UNKNOWN";
    }
}

static void scan_ina_addresses(void)
{
    detected_ina_address = 0;
    for (uint8_t address = 0x40U; address <= 0x4FU; ++address) {
        if (i2c_write(address, NULL, 0) == I2C_ACK) {
            detected_ina_address = address;
            ina219_set_address(address);
            break;
        }
    }
    ina_address_scan_done = true;
}

static const char *ina_scan_text(void)
{
    if (detected_ina_address == 0U) {
        return "NO ACK 0x40-4F";
    }
    static char line[] = "ACK INA 0x40";
    line[11] = (char)('0' + (detected_ina_address & 0x0FU));
    if ((detected_ina_address & 0x0FU) > 9U) {
        line[11] = (char)('A' + (detected_ina_address & 0x0FU) - 10U);
    }
    return line;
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
        const char *cause = sensor_status == INA219_RANGE ? "INA FORA FAIXA" :
                            sensor_status == INA219_TIMEOUT ? "ADC TIMEOUT" :
                            i2c_failure_text();
        return show_line(0, "FALHA INA219") == I2C_ACK &&
               show_line(1, cause) == I2C_ACK &&
               show_line(2, ina219_stage_text()) == I2C_ACK &&
               show_line(3, ina_address_scan_done ? ina_scan_text() : i2c_phase_text()) == I2C_ACK;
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
        return show_energy(monitor.energy_uwh) == I2C_ACK &&
               show_value(2, 'L', ALERT_MA, "A") == I2C_ACK &&
               show_energy_hint();
    }
    const monitor_reading_t average = monitor_average(&monitor);
    return show_value(1, 'V', average.bus_mv, "V") == I2C_ACK &&
           show_value(2, 'I', average.current_ma, "A") == I2C_ACK &&
           show_value(3, 'P', average.power_mw, "W") == I2C_ACK;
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
            sensor_status = sample_sensor();
            if (sensor_status == INA219_OK) {
                ina_address_scan_done = false;
                detected_ina_address = 0;
                monitor_update(&monitor, &measurement, board_millis(), SHUNT_MOHM);
            } else {
                monitor.valid = false;
                if (!ina_address_scan_done && sensor_status == INA219_BUS &&
                    ina219_last_i2c_result == I2C_NACK &&
                    ina219_last_i2c_phase == I2C_PHASE_ADDRESS) {
                    scan_ina_addresses();
                }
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
