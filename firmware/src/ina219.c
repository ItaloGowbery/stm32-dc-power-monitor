#include "acquisition.h"

#include "board.h"
#include "calibration.h"
#include "i2c.h"

enum {
    ADDRESS = 0x40, REG_CONFIG = 0, REG_SHUNT = 1, REG_BUS = 2, REG_CURRENT = 4,
    REG_CAL = 5, CALIBRATION = 8192,
    CONFIG_IDLE = (1U << 13) | (2U << 11) | (3U << 7) | (3U << 3),
    CONFIG_SHUNT_AND_BUS = CONFIG_IDLE | 3U,
    CNVR = 2U, OVF = 1U, CONVERSION_TIMEOUT_MS = 5, SHUNT_SATURATION_COUNTS = 16000,
    SHUNT_LSB_UA = 200, CURRENT_LSB_UA = 100, CURRENT_AGREEMENT_UA = SHUNT_LSB_UA
};

static acq_status bus_status(i2c_result result)
{
    switch (result) {
    case I2C_OK: return ACQ_OK;
    case I2C_NACK: return ACQ_MISSING;
    case I2C_TIMEOUT: return ACQ_TIMEOUT;
    default: return ACQ_BUS;
    }
}

static acq_status write_reg(uint8_t reg, uint16_t value)
{
    const uint8_t data[] = {reg, (uint8_t)(value >> 8), (uint8_t)value};
    return bus_status(i2c_write(ADDRESS, data, sizeof(data)));
}

static acq_status read_reg(uint8_t reg, uint16_t *value)
{
    /* The INA219 keeps its pointer after STOP. Avoid the STM32 repeated-START erratum. */
    i2c_result result = i2c_write(ADDRESS, &reg, 1);
    if (result == I2C_OK) {
        result = i2c_read_word(ADDRESS, value);
    }
    return bus_status(result);
}

acq_status ina219_configure(void)
{
    uint16_t value;
    acq_status status = write_reg(REG_CONFIG, CONFIG_IDLE);
    if (status == ACQ_OK) status = read_reg(REG_CONFIG, &value);
    if (status != ACQ_OK) return status;
    if (value != CONFIG_IDLE) return ACQ_INVALID;

    status = write_reg(REG_CAL, CALIBRATION);
    if (status == ACQ_OK) status = read_reg(REG_CAL, &value);
    if (status != ACQ_OK) return status;
    return value == CALIBRATION ? ACQ_OK : ACQ_INVALID;
}

static int32_t signed_count(uint16_t word)
{
    return (word & 0x8000U) != 0U ? (int32_t)word - 65536 : (int32_t)word;
}

acq_status ina219_trigger(void)
{
    return write_reg(REG_CONFIG, CONFIG_SHUNT_AND_BUS);
}

static acq_status conversion_status(uint16_t *bus)
{
    const acq_status status = read_reg(REG_BUS, bus);
    if (status != ACQ_OK) return status;
    if ((*bus & CNVR) == 0U) return ACQ_PENDING;
    return (*bus & OVF) != 0U ? ACQ_INVALID : ACQ_OK;
}

static acq_status read_shunt(int32_t *current_ua)
{
    uint16_t shunt;
    const acq_status status = read_reg(REG_SHUNT, &shunt);
    if (status != ACQ_OK) return status;
    const int32_t raw = signed_count(shunt);
    if (raw <= -SHUNT_SATURATION_COUNTS || raw >= SHUNT_SATURATION_COUNTS) return ACQ_INVALID;
    *current_ua = raw * SHUNT_LSB_UA; /* 10 µV / 50 mΩ. */
    return ACQ_OK;
}

static int32_t correct_current(int32_t nominal)
{
#ifdef EFUSE_USE_CALIBRATION
    return calibration_apply(nominal, EFUSE_I_GAIN_PPM, EFUSE_I_OFFSET_UA);
#else
    return nominal;
#endif
}

static uint32_t bus_voltage_mv(uint16_t bus)
{
#ifdef EFUSE_USE_CALIBRATION
    const uint32_t nominal = ((uint32_t)bus >> 3) * 4U;
    return calibration_voltage((int32_t)nominal, EFUSE_VOUT_GAIN_PPM, 0);
#else
    return ((uint32_t)bus >> 3) * 4U;
#endif
}

static acq_status audit_conversion(ina_audit audit, int32_t shunt_ua)
{
    if (audit == INA_AUDIT_NONE) return ACQ_OK;
    uint16_t word;
    const acq_status status = read_reg(audit == INA_AUDIT_CAL ? REG_CAL : REG_CURRENT, &word);
    if (status != ACQ_OK) return status;
    if (audit == INA_AUDIT_CAL) return word == CALIBRATION ? ACQ_OK : ACQ_CAL_CHANGED;

    /* Equation 4 with CAL=8192 links the two signed codes in this triggered conversion. */
    const int32_t error_ua = signed_count(word) * CURRENT_LSB_UA - shunt_ua;
    return error_ua < -CURRENT_AGREEMENT_UA || error_ua > CURRENT_AGREEMENT_UA ? ACQ_INCONSISTENT : ACQ_OK;
}

acq_status ina219_poll(uint32_t *vout_mv, int32_t *current_ua, ina_audit audit)
{
    uint16_t bus;
    int32_t shunt_ua;
    acq_status status = conversion_status(&bus);
    if (status == ACQ_OK) status = read_shunt(&shunt_ua);
    if (status == ACQ_OK) status = audit_conversion(audit, shunt_ua);
    if (status != ACQ_OK) return status;
    *vout_mv = bus_voltage_mv(bus);
    *current_ua = correct_current(shunt_ua);
    return ACQ_OK;
}

acq_status ina219_read(ina_sample *sample)
{
    uint16_t bus, current, cal;
    int32_t shunt_ua;
    const uint32_t start = board_millis();
    acq_status status = ina219_trigger();
    if (status != ACQ_OK) return status;
    do {
        status = conversion_status(&bus);
        if (status != ACQ_OK && status != ACQ_PENDING) return status;
        if ((board_millis() - start) >= CONVERSION_TIMEOUT_MS) return ACQ_TIMEOUT;
    } while (status == ACQ_PENDING);

    status = read_shunt(&shunt_ua);
    if (status == ACQ_OK) status = read_reg(REG_CURRENT, &current);
    if (status == ACQ_OK) status = read_reg(REG_CAL, &cal);
    if (status != ACQ_OK) return status;
    if ((board_millis() - start) >= 8U) return ACQ_TIMEOUT;
    if (cal != CALIBRATION) return ACQ_INVALID;

    sample->vout_mv = bus_voltage_mv(bus);
    sample->shunt_ua = correct_current(shunt_ua);
    sample->register_ua = signed_count(current) * CURRENT_LSB_UA;
    return ACQ_OK;
}
