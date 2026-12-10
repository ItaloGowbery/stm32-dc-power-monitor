#include "oled.h"

#include "board.h"
#include "i2c.h"
#include "number.h"

#if EFUSE_OLED_ROWS != 32 && EFUSE_OLED_ROWS != 64
#error "OLED_ROWS must be 32 or 64"
#endif

enum {
    COLUMNS = 128, PAGES = EFUSE_OLED_ROWS / 8, CHAR_WIDTH = 6, CHARS = COLUMNS / CHAR_WIDTH,
    TILE = 4, TILES_PER_PAGE = COLUMNS / TILE, TILES = PAGES * TILES_PER_PAGE,
    OLED_TIMEOUT_MS = 2, RETRY_MS = 100, HEARTBEAT_MS = 1000
};

/* Five pixel columns per glyph, least-significant bit at the top. */
static const uint8_t digits[][5] = {
    {0x3e,0x51,0x49,0x45,0x3e}, {0x00,0x42,0x7f,0x40,0x00}, {0x62,0x51,0x49,0x49,0x46},
    {0x22,0x49,0x49,0x49,0x36}, {0x18,0x14,0x12,0x7f,0x10}, {0x2f,0x49,0x49,0x49,0x31},
    {0x3e,0x49,0x49,0x49,0x32}, {0x01,0x71,0x09,0x05,0x03}, {0x36,0x49,0x49,0x49,0x36},
    {0x26,0x49,0x49,0x49,0x3e}
};
static const uint8_t letters[][5] = {
    {0x7e,0x09,0x09,0x09,0x7e}, {0x7f,0x49,0x49,0x49,0x36}, {0x3e,0x41,0x41,0x41,0x22},
    {0x7f,0x41,0x41,0x22,0x1c}, {0x7f,0x49,0x49,0x49,0x41}, {0x7f,0x09,0x09,0x09,0x01},
    {0x3e,0x41,0x49,0x49,0x7a}, {0x7f,0x08,0x08,0x08,0x7f}, {0x00,0x41,0x7f,0x41,0x00},
    {0x20,0x40,0x41,0x3f,0x01}, {0x7f,0x08,0x14,0x22,0x41}, {0x7f,0x40,0x40,0x40,0x40},
    {0x7f,0x02,0x0c,0x02,0x7f}, {0x7f,0x04,0x08,0x10,0x7f}, {0x3e,0x41,0x41,0x41,0x3e},
    {0x7f,0x09,0x09,0x09,0x06}, {0x3e,0x41,0x51,0x21,0x5e}, {0x7f,0x09,0x19,0x29,0x46},
    {0x26,0x49,0x49,0x49,0x32}, {0x01,0x01,0x7f,0x01,0x01}, {0x3f,0x40,0x40,0x40,0x3f},
    {0x1f,0x20,0x40,0x20,0x1f}, {0x3f,0x40,0x38,0x40,0x3f}, {0x63,0x14,0x08,0x14,0x63},
    {0x07,0x08,0x70,0x08,0x07}, {0x61,0x51,0x49,0x45,0x43}
};

static uint8_t image[PAGES][COLUMNS], sent[PAGES][COLUMNS];
static uint32_t known[PAGES];
static unsigned next_tile, phase;
static uint8_t address;
static bool first_ack;
static oled_status status;
static uint32_t failed_at, last_write;

static uint8_t pixels(char value, unsigned col)
{
    if (value >= '0' && value <= '9') return digits[value - '0'][col];
    if (value >= 'A' && value <= 'Z') return letters[value - 'A'][col];
    if (value == '.') return col == 2U ? 0x60 : 0;
    if (value == '-' || value == '_') return value == '-' ? 0x08 : 0x40;
    return 0;
}

static void row(unsigned page, const char *text)
{
    unsigned col = 0;
    for (; col < CHARS && *text; ++col, ++text) {
        for (unsigned i = 0; i < 5U; ++i) image[page][col * CHAR_WIDTH + i] = pixels(*text, i);
    }
    for (col *= CHAR_WIDTH; col < COLUMNS; ++col) image[page][col] = 0;
}

static void gauge(unsigned page, const char *label, bool valid, int32_t milli, const char *units)
{
    char line[CHARS + 1];
    char *out = text_append(line, label);
    out = valid ? number_fixed_milli(out, milli) : text_append(out, "---");
    *text_append(out, units) = 0;
    row(page, line);
}

void oled_render(const monitor_frame *frame, bool energy_page)
{
    static bool previous_page;
    if (energy_page != previous_page) {
        next_tile = 0;
        previous_page = energy_page;
    }
    char line[32];
    char *out = text_append(line, monitor_state_name(frame->state));
    if (frame->state == POWER_TRIP) out = text_append(text_append(out, " "), monitor_reason_name(frame->reason));
    else if (!(frame->valid & MONITOR_LOAD)) out = text_append(out, " SENSOR");
    *out = 0;
    row(0, line);

    if (energy_page) {
        const uint64_t energy_mwh = frame->energy_uwh / 1000U;
        if (energy_mwh <= INT32_MAX) gauge(1, "E ", true, (int32_t)energy_mwh, " WH");
        else row(1, "E >2147483 WH");
        gauge(2, "LIM ", true, frame->limit_ua / 1000, " A");
        gauge(3, "VIN ", (frame->valid & MONITOR_VIN) != 0U, (int32_t)frame->vin_mv, " V");
    } else {
        const bool valid = (frame->valid & MONITOR_LOAD) != 0U;
        gauge(1, "VOUT ", valid, (int32_t)frame->vout_mv, " V");
        gauge(2, "I    ", valid, frame->current_ua / 1000, " A");
        gauge(3, "P    ", valid, monitor_power_mw(frame), " W");
    }
}

static bool changed(unsigned tile)
{
    const unsigned page = tile / TILES_PER_PAGE;
    const unsigned start = (tile % TILES_PER_PAGE) * TILE;
    if (!(known[page] & (1U << (tile % TILES_PER_PAGE)))) return true;
    for (unsigned i = start; i < start + TILE; ++i) {
        if (image[page][i] != sent[page][i]) return true;
    }
    return false;
}

static i2c_result send_tile(unsigned tile)
{
    const unsigned page = tile / TILES_PER_PAGE;
    const unsigned col = tile % TILES_PER_PAGE * TILE;
    /* Co=1 before each address command, then Co=0 and D/C=1 for the data. */
    uint8_t bytes[7 + TILE] = {0x80, (uint8_t)(0xb0U | page), 0x80, (uint8_t)(col & 15U),
                               0x80, (uint8_t)(0x10U | (col >> 4)), 0x40};
    for (unsigned i = 0; i < TILE; ++i) bytes[7 + i] = image[page][col + i];
    const i2c_result result = i2c_write_bounded(address, bytes, sizeof(bytes), OLED_TIMEOUT_MS);
    if (result == I2C_OK) {
        for (unsigned i = 0; i < TILE; ++i) sent[page][col + i] = bytes[7 + i];
        known[page] |= 1UL << (tile % TILES_PER_PAGE);
        last_write = board_millis();
    }
    return result;
}

static oled_status fail(void)
{
    failed_at = board_millis();
    return status = OLED_FAILED;
}

oled_status oled_step(bool allow_restart)
{
    /* Command sequences stay smaller than a tile transaction. Page addressing is explicit. */
    static const uint8_t init[][10] = {
        {9, 0x00, 0xae, 0xd5, 0x80, 0xa8, EFUSE_OLED_ROWS - 1, 0xd3, 0x00, 0x40},
        {9, 0x00, 0x8d, 0x14, 0x20, 0x02, 0xa1, 0xc8, 0xda, EFUSE_OLED_ROWS == 64 ? 0x12 : 0x02},
        {9, 0x00, 0x81, 0x7f, 0xd9, 0xf1, 0xdb, 0x40, 0xa4, 0xa6}
    };
    static const uint8_t enable[] = {0x00, 0xaf};
    const uint32_t now = board_millis();
    if (status == OLED_FAILED) {
        if (!allow_restart || now - failed_at < RETRY_MS) return status;
        status = OLED_STARTING;
        phase = 0;
        for (unsigned page = 0; page < PAGES; ++page) known[page] = 0;
    }
    if (phase < 2U) {
        const i2c_result result = i2c_write_bounded((uint8_t)(0x3cU + phase), 0, 0, OLED_TIMEOUT_MS);
        if (result != I2C_OK && result != I2C_NACK) return fail();
        const bool ack = result == I2C_OK;
        if (phase == 0U) first_ack = ack;
        else {
            if (ack == first_ack) return fail();
            address = ack ? 0x3d : 0x3c;
        }
        ++phase;
        return status;
    }
    if (phase < 5U) {
        const uint8_t *sequence = init[phase - 2U];
        if (i2c_write_bounded(address, sequence + 1, sequence[0], OLED_TIMEOUT_MS) != I2C_OK) return fail();
        ++phase;
        return status;
    }

    /* State and trip cause occupy the top row and get first use of the bus. */
    for (unsigned tile = 0; tile < TILES_PER_PAGE; ++tile) {
        if (changed(tile)) return send_tile(tile) == I2C_OK ? status : fail();
    }
    for (unsigned step = 0; step < TILES - TILES_PER_PAGE; ++step) {
        const unsigned tile = TILES_PER_PAGE + next_tile;
        next_tile = (next_tile + 1U) % (TILES - TILES_PER_PAGE);
        if (changed(tile)) return send_tile(tile) == I2C_OK ? status : fail();
    }
    if (status == OLED_STARTING) {
        if (i2c_write_bounded(address, enable, sizeof(enable), OLED_TIMEOUT_MS) != I2C_OK) return fail();
        status = OLED_READY;
        last_write = board_millis();
    } else if (now - last_write >= HEARTBEAT_MS) {
        static const uint8_t nop[] = {0x00, 0xe3};
        if (i2c_write_bounded(address, nop, sizeof(nop), OLED_TIMEOUT_MS) != I2C_OK) return fail();
        last_write = board_millis();
    }
    return status;
}
