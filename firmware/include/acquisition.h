#ifndef EFUSE_ACQUISITION_H
#define EFUSE_ACQUISITION_H

#include <stdint.h>

typedef enum { ACQ_OK, ACQ_MISSING, ACQ_TIMEOUT, ACQ_BUS, ACQ_INVALID, ACQ_PENDING } acq_status;

typedef struct {
    uint32_t vdda_mv;
    uint32_t vin_mv;
    uint32_t vout_mv;
} analog_sample;

typedef struct {
    uint32_t vout_mv;
    int32_t shunt_ua;
    int32_t register_ua;
} ina_sample;

void analog_init(void);
acq_status analog_read(analog_sample *sample);
acq_status ina219_configure(void);
acq_status ina219_read(ina_sample *sample);
acq_status ina219_trigger(void);
acq_status ina219_poll(uint32_t *vout_mv, int32_t *current_ua);

#endif
