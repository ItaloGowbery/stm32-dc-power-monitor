#include "ina219.h"
#include "i2c.h"
#include "timebase.h"

enum {
    ADDRESS = 0x40,
    REG_CONFIG = 0,
    REG_SHUNT = 1,
    REG_BUS = 2,
    CONFIG_TRIGGER = 0x399B,
    CNVR = 1U << 1,
    OVF = 1U << 0,
    SHUNT_LIMIT_COUNTS = 32000,
    CONVERSION_TIMEOUT_MS = 10
};

static i2c_result_t read_register(uint8_t reg, uint16_t *value)
{
    /* The INA219 retains its pointer across STOP. This avoids the repeated START erratum. */
    const i2c_result_t result = i2c_write(ADDRESS, &reg, 1);
    return result == I2C_ACK ? i2c_read_word(ADDRESS, value) : result;
}

ina219_status_t ina219_sample(ina219_sample_t *sample)
{
    const uint8_t trigger[] = {REG_CONFIG, (uint8_t)(CONFIG_TRIGGER >> 8), (uint8_t)CONFIG_TRIGGER};
    if (i2c_write(ADDRESS, trigger, sizeof(trigger)) != I2C_ACK) {
        return INA219_BUS;
    }

    const uint32_t start = board_millis();
    uint16_t bus;
    do {
        if (read_register(REG_BUS, &bus) != I2C_ACK) {
            return INA219_BUS;
        }
        if (board_millis() - start >= CONVERSION_TIMEOUT_MS) {
            return INA219_TIMEOUT;
        }
    } while ((bus & CNVR) == 0U);

    uint16_t shunt;
    if (read_register(REG_SHUNT, &shunt) != I2C_ACK) {
        return INA219_BUS;
    }
    const int32_t counts = (shunt & 0x8000U) != 0U ? (int32_t)shunt - 65536 : (int32_t)shunt;
    if ((bus & OVF) != 0U || counts <= -SHUNT_LIMIT_COUNTS || counts >= SHUNT_LIMIT_COUNTS) {
        return INA219_RANGE;
    }
    sample->bus_mv = ((uint32_t)bus >> 3U) * 4U;
    sample->shunt_uv = counts * 10;
    return INA219_OK;
}
