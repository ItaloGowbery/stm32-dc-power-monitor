#ifndef INA219_H
#define INA219_H

#include <stdint.h>

typedef enum { INA219_OK, INA219_BUS, INA219_TIMEOUT, INA219_RANGE } ina219_status_t;

typedef struct {
    uint32_t bus_mv;
    int32_t shunt_uv;
} ina219_sample_t;

ina219_status_t ina219_sample(ina219_sample_t *sample);

#endif
