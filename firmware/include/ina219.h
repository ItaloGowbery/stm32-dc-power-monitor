#ifndef INA219_H
#define INA219_H

#include <stdint.h>

typedef enum { INA219_OK, INA219_BUS, INA219_TIMEOUT, INA219_RANGE } ina219_status_t;

/* Última transação I²C que falhou e etapa do acesso ao INA219. */
extern volatile uint32_t ina219_last_i2c_result;
extern volatile uint32_t ina219_last_i2c_stage;
extern volatile uint32_t ina219_last_i2c_phase;

typedef struct {
    uint32_t bus_mv;
    int32_t shunt_uv;
} ina219_sample_t;

ina219_status_t ina219_sample(ina219_sample_t *sample);
void ina219_set_address(uint8_t address);

#endif
