#include "monitor.h"

enum { MAX_SAMPLE_GAP_MS = 500, ENERGY_DIVISOR = 3600 };

void monitor_update(monitor_t *monitor, const ina219_sample_t *sample,
                    uint32_t now, uint32_t shunt_mohm)
{
    if (shunt_mohm == 0U) {
        monitor->valid = false;
        return;
    }

    const int32_t current_ma = (int32_t)((int64_t)sample->shunt_uv / shunt_mohm);
    const int32_t power_mw = (int32_t)((int64_t)sample->bus_mv * current_ma / 1000);
    const uint32_t elapsed = now - monitor->sampled_at;
    if (monitor->valid && elapsed <= MAX_SAMPLE_GAP_MS && monitor->power_mw > 0) {
        /* mW × ms / 3600 = µWh. Keep the fraction for the next sample. */
        const uint64_t scaled = (uint64_t)monitor->power_mw * elapsed + monitor->energy_remainder;
        monitor->energy_uwh += scaled / ENERGY_DIVISOR;
        monitor->energy_remainder = (uint32_t)(scaled % ENERGY_DIVISOR);
    }
    monitor->current_ma = current_ma;
    monitor->power_mw = power_mw;
    monitor->sampled_at = now;
    monitor->valid = true;
}

void monitor_reset_energy(monitor_t *monitor, uint32_t now)
{
    monitor->energy_uwh = 0;
    monitor->energy_remainder = 0;
    monitor->sampled_at = now;
}
