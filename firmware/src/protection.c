#include "protection.h"

enum {
    DEBOUNCE_MS = 25, OFF_DWELL_MS = 50, VIN_QUALIFY_MS = 30, START_WINDOW_MS = 60,
    MAX_SAMPLE_AGE_MS = 8, VIN_TRIP_MV = 10800, VIN_REARM_MV = 11400, VIN_MAX_MV = 13200,
    LIMIT_LOW_UA = 500000, LIMIT_HIGH_UA = 1500000
};

static bool debounce(debounced_input *input, bool raw, uint32_t now)
{
    if (!input->seen || input->candidate != raw) {
        input->seen = true;
        input->candidate = raw;
        input->candidate_at = now;
    }
    if ((now - input->candidate_at) >= DEBOUNCE_MS && (!input->settled || input->stable != raw)) {
        input->settled = true;
        input->stable = raw;
        return true;
    }
    return false;
}

void protection_init(protection *p, uint32_t now)
{
    p->state = POWER_INIT;
    p->reason = TRIP_NONE;
    p->off_at = now;
    p->started_at = 0;
    p->qualified_at = 0;
    p->limit_ua = LIMIT_LOW_UA;
    p->qualified = false;
    p->release_seen = false;
    p->pressed_in_ready = false;
    p->rearm = (debounced_input){0};
    p->selector = (debounced_input){0};
}

bool protection_load_enabled(const protection *p)
{
    return p->state == POWER_START || p->state == POWER_ON;
}

bool protection_reading_fresh(const power_reading *reading, uint32_t now)
{
    return reading->valid && (now - reading->at_ms) < MAX_SAMPLE_AGE_MS;
}

static bool overcurrent(int32_t value, int32_t limit)
{
    return value >= limit || value <= -limit;
}

static void trip(protection *p, trip_reason reason, uint32_t now)
{
    p->state = POWER_TRIP;
    p->reason = reason;
    p->off_at = now;
    p->qualified = false;
    p->release_seen = false;
    p->pressed_in_ready = false;
}

static trip_reason active_fault(const protection *p, uint32_t now, const power_reading *reading,
                                bool pg, int32_t selected_limit)
{
    if (!protection_reading_fresh(reading, now)) return TRIP_SENSOR;
    if (overcurrent(reading->current_ua, p->limit_ua)) return TRIP_OC;
    if (reading->vin_mv < VIN_TRIP_MV) return TRIP_UV;
    if (reading->vin_mv > VIN_MAX_MV) return TRIP_OV;
    if (selected_limit != p->limit_ua) return TRIP_SELECT;
    if (p->state == POWER_ON && !pg) return TRIP_PG_LOST;
    if (p->state == POWER_START && (now - p->started_at) >= START_WINDOW_MS) return TRIP_PG_TIMEOUT;
    return TRIP_NONE;
}

void protection_tick(protection *p, uint32_t now, const power_reading *reading,
                     bool pg, bool rearm_pressed, bool select_low, bool oled_present)
{
    const bool rearm_changed = debounce(&p->rearm, rearm_pressed, now);
    (void)debounce(&p->selector, select_low, now);
    const int32_t selected_limit = p->selector.stable ? LIMIT_LOW_UA : LIMIT_HIGH_UA;

    if (protection_load_enabled(p)) {
        const trip_reason fault = active_fault(p, now, reading, pg, selected_limit);
        if (fault != TRIP_NONE) trip(p, fault, now);
        else if (pg) p->state = POWER_ON;
        return;
    }

    const bool selector_stable = p->selector.settled && p->selector.stable == select_low;
    if (selector_stable && p->state != POWER_TRIP) p->limit_ua = selected_limit;
    const bool inputs_ok = selector_stable && oled_present && !pg && protection_reading_fresh(reading, now) &&
                           reading->vin_mv >= VIN_REARM_MV && reading->vin_mv <= VIN_MAX_MV &&
                           !overcurrent(reading->current_ua, selected_limit);
    if (!inputs_ok) {
        if (p->state == POWER_READY) p->state = POWER_INIT;
        p->qualified = false;
        p->release_seen = false;
        p->pressed_in_ready = false;
        return;
    }
    if (!p->qualified) {
        p->qualified_at = now;
        p->qualified = true;
    }
    if ((now - p->off_at) < OFF_DWELL_MS || (now - p->qualified_at) < VIN_QUALIFY_MS) return;
    if (p->state == POWER_INIT) p->state = POWER_READY;
    if (!p->rearm.settled) return;

    if (!p->rearm.stable) {
        /* A button held before the inputs were qualified cannot arm the load. */
        if (rearm_changed && p->pressed_in_ready) {
            p->state = POWER_START;
            p->reason = TRIP_NONE;
            p->limit_ua = selected_limit;
            p->started_at = now;
            p->pressed_in_ready = false;
        } else if (!rearm_pressed) {
            p->release_seen = true;
        }
    } else if (rearm_changed && p->release_seen) {
        p->pressed_in_ready = true;
    }
}
