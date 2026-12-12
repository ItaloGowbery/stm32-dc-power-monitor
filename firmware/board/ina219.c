#include "ina219.h"
#include "i2c.h"
#include "timebase.h"

#include <stdbool.h>

enum {
    REG_CONFIG = 0,
    REG_SHUNT = 1,
    REG_BUS = 2,
    CONFIG_CONTINUOUS = 0x399F,
    CNVR = 1U << 1,
    OVF = 1U << 0,
    SHUNT_LIMIT_COUNTS = 32000,
    CONVERSION_TIMEOUT_MS = 10
};

enum {
    STAGE_CONFIG_WRITE = 1,
    STAGE_BUS_POINTER,
    STAGE_BUS_READ,
    STAGE_SHUNT_POINTER,
    STAGE_SHUNT_READ
};

volatile uint32_t ina219_last_i2c_result;
volatile uint32_t ina219_last_i2c_stage;
volatile uint32_t ina219_last_i2c_phase;
static bool configured;
static uint8_t device_address = 0x40U;

void ina219_set_address(uint8_t address)
{
    if (address >= 0x40U && address <= 0x4FU && address != device_address) {
        device_address = address;
        configured = false;
    }
}

static void record_i2c_failure(i2c_result_t result, uint32_t stage)
{
    ina219_last_i2c_result = (uint32_t)result;
    ina219_last_i2c_stage = stage;
    ina219_last_i2c_phase = i2c_last_failure_phase;
}

static i2c_result_t read_register(uint8_t reg, uint16_t *value,
                                  uint32_t pointer_stage, uint32_t read_stage)
{
    /* The INA219 retains its pointer across STOP. This avoids the repeated START erratum. */
    i2c_result_t result = i2c_write(device_address, &reg, 1);
    if (result != I2C_ACK) {
        record_i2c_failure(result, pointer_stage);
        return result;
    }
    result = i2c_read_word(device_address, value);
    if (result != I2C_ACK) {
        record_i2c_failure(result, read_stage);
    }
    return result;
}

ina219_status_t ina219_sample(ina219_sample_t *sample)
{
    ina219_last_i2c_result = I2C_ACK;
    ina219_last_i2c_stage = 0;
    ina219_last_i2c_phase = I2C_PHASE_NONE;
    if (!configured) {
        const uint8_t configuration[] = {
            REG_CONFIG, (uint8_t)(CONFIG_CONTINUOUS >> 8), (uint8_t)CONFIG_CONTINUOUS
        };
        const i2c_result_t result = i2c_write(device_address, configuration, sizeof(configuration));
        if (result != I2C_ACK) {
            record_i2c_failure(result, STAGE_CONFIG_WRITE);
            return INA219_BUS;
        }
        configured = true;
    }

    const uint32_t start = board_millis();
    uint16_t bus;
    if (read_register(REG_BUS, &bus, STAGE_BUS_POINTER, STAGE_BUS_READ) != I2C_ACK) {
        configured = false;
        return INA219_BUS;
    }
    while ((bus & CNVR) == 0U) {
        if (board_millis() - start >= CONVERSION_TIMEOUT_MS) {
            configured = false;
            return INA219_TIMEOUT;
        }
        if (read_register(REG_BUS, &bus, STAGE_BUS_POINTER, STAGE_BUS_READ) != I2C_ACK) {
            configured = false;
            return INA219_BUS;
        }
    }

    uint16_t shunt;
    if (read_register(REG_SHUNT, &shunt, STAGE_SHUNT_POINTER, STAGE_SHUNT_READ) != I2C_ACK) {
        configured = false;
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
