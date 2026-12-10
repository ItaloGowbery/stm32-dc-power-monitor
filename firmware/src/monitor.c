#include "monitor.h"

#include "board.h"
#include "number.h"
#include "stm32f411xe.h"

enum { WH_DIVISOR = 3600, EVENT_CAPACITY = 8, CSV_PERIOD_MS = 100 };

static const char *const states[] = {"INIT", "READY", "START", "ON", "TRIP"};
static const char *const reasons[] = {"NONE", "SENSOR", "OC", "UV", "OV", "PG_TIMEOUT", "PG_LOST", "SELECT"};
static const char *const notices[] = {
    "", "", "RESET", "GAP", "OLED_LOST", "OLED_OK", "ENERGY_MAX", "INA_CAL", "INA_MISMATCH"
};

typedef struct {
    monitor_frame frame;
    monitor_kind kind;
    uint32_t sequence;
} record;

static record events[EVENT_CAPACITY];
static unsigned head, queued;
static uint32_t next_sequence;

int32_t monitor_power_mw(const monitor_frame *frame)
{
    const int64_t product = (int64_t)frame->vout_mv * frame->current_ua;
    return (int32_t)((product + (product < 0 ? -500000 : 500000)) / 1000000);
}

monitor_kind monitor_integrate(energy_meter *meter, const monitor_frame *frame, uint32_t sample_ms)
{
    const bool valid = frame->valid == (MONITOR_VIN | MONITOR_LOAD);
    if (!valid || frame->state != POWER_ON) {
        const bool gap = meter->tracking && !valid;
        meter->tracking = false;
        return gap ? MONITOR_GAP : MONITOR_SAMPLE;
    }

    const bool had_sample = meter->tracking;
    const uint32_t elapsed = sample_ms - meter->last_ms;
    const uint32_t previous_power = meter->last_power_mw;
    const int32_t power = monitor_power_mw(frame);
    meter->last_power_mw = power > 0 ? (uint32_t)power : 0U;
    meter->last_ms = sample_ms;
    meter->tracking = true;
    if (!had_sample || meter->total_uwh == UINT64_MAX) return MONITOR_SAMPLE;
    if (elapsed >= MAX_SAMPLE_AGE_MS) return MONITOR_GAP;

    /* INA219 range and permitted calibration bound P below 129 W and elapsed below 8 ms. */
    const uint32_t fraction = previous_power * elapsed + meter->remainder;
    const uint32_t whole = fraction / WH_DIVISOR;
    if (UINT64_MAX - meter->total_uwh <= whole) {
        meter->total_uwh = UINT64_MAX;
        return MONITOR_ENERGY_MAX;
    }
    meter->total_uwh += whole;
    meter->remainder = fraction % WH_DIVISOR;
    return MONITOR_SAMPLE;
}

const char *monitor_state_name(power_state state)
{
    return states[state];
}

const char *monitor_reason_name(trip_reason reason)
{
    return reasons[reason];
}

void monitor_event(monitor_kind kind, const monitor_frame *frame)
{
    const uint32_t mask = __get_PRIMASK();
    __disable_irq();
    /* Preserve the latest transitions under UART backpressure. Missing seq values are observable. */
    if (queued == EVENT_CAPACITY) {
        head = (head + 1U) % EVENT_CAPACITY;
        --queued;
    }
    events[(head + queued) % EVENT_CAPACITY] = (record){*frame, kind, next_sequence++};
    ++queued;
    __set_PRIMASK(mask);
}

static bool dequeue(record *entry, const monitor_frame *frame, bool sample_due)
{
    const uint32_t mask = __get_PRIMASK();
    __disable_irq();
    const bool have_entry = queued != 0U || sample_due;
    if (queued != 0U) {
        *entry = events[head];
        head = (head + 1U) % EVENT_CAPACITY;
        --queued;
    } else if (sample_due) {
        *entry = (record){*frame, MONITOR_SAMPLE, next_sequence++};
    }
    __set_PRIMASK(mask);
    return have_entry;
}

static void format_record(char *line, const record *entry)
{
    const monitor_frame *f = &entry->frame;
    char *out = number_unsigned(line, f->time_ms);
    out = text_append(out, entry->kind == MONITOR_SAMPLE ? ",SAMPLE," : ",EVENT,");
    if (f->valid & MONITOR_VIN) out = number_unsigned(out, f->vin_mv);
    *out++ = ',';
    if (f->valid & MONITOR_LOAD) out = number_unsigned(out, f->vout_mv);
    *out++ = ',';
    if (f->valid & MONITOR_LOAD) {
        int32_t ma = f->current_ua / 1000;
        if (ma < 0) *out++ = '-';
        out = number_unsigned(out, (uint32_t)(ma < 0 ? -ma : ma));
    }
    *out++ = ',';
    if (f->valid & MONITOR_LOAD) {
        int32_t mw = monitor_power_mw(f);
        if (mw < 0) *out++ = '-';
        out = number_unsigned(out, (uint32_t)(mw < 0 ? -mw : mw));
    }
    *out++ = ',';
    out = number_unsigned(out, f->energy_uwh);
    *out++ = ',';
    out = number_unsigned(out, (uint32_t)f->limit_ua / 1000U);
    *out++ = ',';
    out = text_append(out, states[f->state]);
    *out++ = ',';
    out = text_append(out, entry->kind <= MONITOR_STATE ? reasons[f->reason] : notices[entry->kind]);
    *out++ = ',';
    *out++ = (char)('0' + f->valid);
    *out++ = ',';
    out = number_unsigned(out, entry->sequence);
    *text_append(out, "\r\n") = 0;
}

void monitor_uart(const monitor_frame *frame)
{
    static char line[144];
    static const char *cursor = "t_ms,kind,vin_mv,vout_mv,i_ma,p_mw,e_uwh,lim_ma,state,cause,valid,seq\r\n";
    static uint32_t last_sample;
    const uint32_t now = (uint32_t)frame->time_ms;

    if (*cursor == 0) {
        record entry;
        if (!dequeue(&entry, frame, now - last_sample >= CSV_PERIOD_MS)) return;
        if (entry.kind == MONITOR_SAMPLE) last_sample = now;
        format_record(line, &entry);
        cursor = line;
    }
    for (unsigned sent = 0; sent < 12U && *cursor; ++sent) {
        if (!board_uart_try_putc(*cursor)) break;
        ++cursor;
    }
}
