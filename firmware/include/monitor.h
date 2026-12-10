#ifndef EFUSE_MONITOR_H
#define EFUSE_MONITOR_H

#include "protection.h"

typedef enum {
    MONITOR_SAMPLE, MONITOR_STATE, MONITOR_RESET, MONITOR_GAP,
    MONITOR_OLED_LOST, MONITOR_OLED_OK, MONITOR_ENERGY_MAX,
    MONITOR_INA_CAL, MONITOR_INA_MISMATCH
} monitor_kind;

enum { MONITOR_VIN = 1, MONITOR_LOAD = 2 };

typedef struct {
    uint64_t time_ms, energy_uwh;
    uint32_t vin_mv, vout_mv;
    int32_t current_ua, limit_ua;
    power_state state;
    trip_reason reason;
    unsigned valid;
} monitor_frame;

typedef struct {
    uint64_t total_uwh;
    uint32_t last_ms, remainder, last_power_mw;
    bool tracking;
} energy_meter;

int32_t monitor_power_mw(const monitor_frame *frame);
monitor_kind monitor_integrate(energy_meter *meter, const monitor_frame *frame, uint32_t sample_ms);
const char *monitor_state_name(power_state state);
const char *monitor_reason_name(trip_reason reason);
/* Shared by SysTick and foreground; queue space is reserved for events. */
void monitor_event(monitor_kind kind, const monitor_frame *frame);
void monitor_uart(const monitor_frame *frame);

#endif
