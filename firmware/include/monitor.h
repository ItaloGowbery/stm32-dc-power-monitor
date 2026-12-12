#ifndef MONITOR_H
#define MONITOR_H

#include "ina219.h"

#include <stdbool.h>

typedef struct {
    int32_t current_ma;
    int32_t power_mw;
    uint64_t energy_uwh;
    uint32_t energy_remainder;
    uint32_t sampled_at;
    bool valid;
} monitor_t;

void monitor_update(monitor_t *monitor, const ina219_sample_t *sample,
                    uint32_t now, uint32_t shunt_mohm);
void monitor_reset_energy(monitor_t *monitor, uint32_t now);

#endif
