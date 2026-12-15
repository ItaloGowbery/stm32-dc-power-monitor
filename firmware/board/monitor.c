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
    if (!monitor->valid || elapsed > MAX_SAMPLE_GAP_MS) {
        monitor->reading_count = 0;
        monitor->next_reading = 0;
    }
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

    monitor->readings[monitor->next_reading] = (monitor_reading_t) {
        .bus_mv = sample->bus_mv,
        .current_ma = current_ma,
        .power_mw = power_mw,
    };
    monitor->next_reading = (uint8_t)((monitor->next_reading + 1) % MONITOR_AVERAGE_SAMPLES);
    if (monitor->reading_count < MONITOR_AVERAGE_SAMPLES) {
        ++monitor->reading_count;
    }
}

monitor_reading_t monitor_average(const monitor_t *monitor)
{
    const uint8_t count = monitor->reading_count;
    if (!monitor->valid || count == 0U) {
        return (monitor_reading_t) {0};
    }

    uint64_t bus_sum = 0;
    int64_t current_sum = 0;
    int64_t power_sum = 0;
    for (uint8_t i = 0; i < count; ++i) {
        bus_sum += monitor->readings[i].bus_mv;
        current_sum += monitor->readings[i].current_ma;
        power_sum += monitor->readings[i].power_mw;
    }
    return (monitor_reading_t) {
        .bus_mv = (uint32_t)(bus_sum / count),
        .current_ma = (int32_t)(current_sum / count),
        .power_mw = (int32_t)(power_sum / count),
    };
}

void monitor_reset_energy(monitor_t *monitor, uint32_t now)
{
    monitor->energy_uwh = 0;
    monitor->energy_remainder = 0;
    monitor->sampled_at = now;
}
