#ifndef EFUSE_PROTECTION_H
#define EFUSE_PROTECTION_H

#include <stdbool.h>
#include <stdint.h>

typedef enum { POWER_INIT, POWER_READY, POWER_START, POWER_ON, POWER_TRIP } power_state;
typedef enum { TRIP_NONE, TRIP_SENSOR, TRIP_OC, TRIP_UV, TRIP_OV, TRIP_PG_TIMEOUT,
               TRIP_PG_LOST, TRIP_SELECT } trip_reason;
enum { MAX_SAMPLE_AGE_MS = 8, DEBOUNCE_MS = 25 };

typedef struct {
    uint32_t at_ms, vin_mv;
    int32_t current_ua;
    bool valid;
} power_reading;

typedef struct {
    uint32_t candidate_at;
    bool candidate, stable, seen, settled;
} debounced_input;

typedef struct {
    power_state state;
    trip_reason reason;
    uint32_t off_at, started_at, qualified_at;
    int32_t limit_ua;
    bool qualified, release_seen, pressed_in_ready;
    debounced_input rearm, selector;
} protection;

void protection_init(protection *p, uint32_t now);
void protection_tick(protection *p, uint32_t now, const power_reading *reading,
                     bool pg, bool rearm_pressed, bool select_low, bool oled_present);
bool protection_load_enabled(const protection *p);
bool protection_reading_fresh(const power_reading *reading, uint32_t now);
bool protection_debounce(debounced_input *input, bool raw, uint32_t now);

#endif
