#include "diagnostics.h"

#include "acquisition.h"
#include "board.h"
#include "i2c.h"

enum { DIAGNOSTIC_UART_TIMEOUT_MS = 50 };
static bool ina_configured;

static const char *status_name(acq_status status)
{
    static const char *const labels[] = {
        [ACQ_OK] = "OK", [ACQ_MISSING] = "NACK", [ACQ_TIMEOUT] = "TIMEOUT",
        [ACQ_BUS] = "BUS", [ACQ_INVALID] = "INVALID"
    };
    return (unsigned)status < sizeof(labels) / sizeof(labels[0]) ? labels[status] : "UNKNOWN";
}

static const char *probe_oled(void)
{
    const i2c_result first = i2c_write(0x3c, NULL, 0);
    const i2c_result second = i2c_write(0x3d, NULL, 0);
    if (first == I2C_OK && second == I2C_OK) return "BOTH";
    if (first == I2C_OK && second == I2C_NACK) return "0x3c";
    if (first == I2C_NACK && second == I2C_OK) return "0x3d";
    if (first == I2C_NACK && second == I2C_NACK) return "ABSENT";
    return "I2C_ERROR";
}

static void text(const char *value, uint32_t start)
{
    while (*value != '\0' && board_uart_putc(*value, start, DIAGNOSTIC_UART_TIMEOUT_MS)) ++value;
}

static void field(const char *key, uint32_t magnitude, bool negative, uint32_t start)
{
    char buffer[12];
    char *end = buffer + sizeof(buffer) - 1;
    *end = '\0';
    do {
        *--end = (char)('0' + magnitude % 10U);
        magnitude /= 10U;
    } while (magnitude != 0U);
    if (negative) *--end = '-';
    text(key, start);
    text(end, start);
}

static void signed_field(const char *key, int32_t value, uint32_t start)
{
    const bool negative = value < 0;
    field(key, negative ? 0U - (uint32_t)value : (uint32_t)value, negative, start);
}

void diagnostics_init(void)
{
    i2c_init();
    analog_init();
    ina_configured = false;
}

void diagnostics_report(uint32_t timestamp)
{
    analog_sample adc;
    ina_sample ina;
    const acq_status adc_status = analog_read(&adc);
    acq_status sensor_status = ina_configured ? ACQ_OK : ina219_configure();
    if (sensor_status == ACQ_OK) sensor_status = ina219_read(&ina);
    ina_configured = sensor_status == ACQ_OK;
    const char *oled = probe_oled();

    const uint32_t start = board_millis();
    field("ACQ ms=", timestamp, false, start);
    text(" load=OFF adc=", start);
    text(status_name(adc_status), start);
    if (adc_status == ACQ_OK) {
        field(" vdda_mv=", adc.vdda_mv, false, start);
        field(" vin_mv=", adc.vin_mv, false, start);
        field(" vout_adc_mv=", adc.vout_mv, false, start);
    }
    text(" ina=", start);
    text(status_name(sensor_status), start);
    if (sensor_status == ACQ_OK) {
        field(" vout_mv=", ina.vout_mv, false, start);
        signed_field(" shunt_ua=", ina.shunt_ua, start);
        signed_field(" register_ua=", ina.register_ua, start);
    }
    text(" oled_ack=", start);
    text(oled, start);
    text("\r\n", start);
}
