#ifndef MONITOR_H
#define MONITOR_H

#include "ina219.h"

#include <stdbool.h>

enum { MONITOR_AVERAGE_SAMPLES = 8 };

typedef struct {
    uint32_t bus_mv;
    int32_t current_ma;
    int32_t power_mw;
} monitor_reading_t;

typedef struct {
    int32_t current_ma;
    int32_t power_mw;
    uint64_t energy_uwh;
    uint32_t energy_remainder;
    uint32_t sampled_at;
    bool valid;
    uint8_t reading_count;
    uint8_t next_reading;
    monitor_reading_t readings[MONITOR_AVERAGE_SAMPLES];
} monitor_t;

void monitor_update(monitor_t *monitor, const ina219_sample_t *sample,
                    uint32_t now, uint32_t shunt_mohm);
monitor_reading_t monitor_average(const monitor_t *monitor);
void monitor_reset_energy(monitor_t *monitor, uint32_t now);

#endif
