#include "ssd1306.h"

i2c_result_t ssd1306_init(uint8_t address, uint8_t rows)
{
    if (rows != 32U && rows != 64U) {
        return I2C_ERROR;
    }
    const uint8_t setup[] = {
        0x00, 0xae, 0xd5, 0x80, 0xa8, (uint8_t)(rows - 1U), 0xd3, 0x00,
        0x40, 0x8d, 0x14, 0x20, 0x02, 0xa1, 0xc8, 0xda,
        rows == 64U ? 0x12U : 0x02U, 0x81, 0x7f, 0xd9, 0xf1, 0xdb, 0x40,
        0xa4, 0xa6, 0xaf
    };
    return i2c_write(address, setup, sizeof(setup));
}

i2c_result_t ssd1306_write(uint8_t address, uint8_t page, uint8_t column,
                          const uint8_t *pixels, size_t length)
{
    if (page >= 8U || column >= 128U || length > SSD1306_CHUNK || length > 128U - column) {
        return I2C_ERROR;
    }
    /* Co=1 on positioning commands, then Co=0 and D/C=1 for pixel data. */
    uint8_t frame[7 + SSD1306_CHUNK];
    frame[0] = 0x80;
    frame[1] = (uint8_t)(0xb0U | page);
    frame[2] = 0x80;
    frame[3] = (uint8_t)(column & 15U);
    frame[4] = 0x80;
    frame[5] = (uint8_t)(0x10U | (column >> 4));
    frame[6] = 0x40;
    for (size_t i = 0; i < length; ++i) {
        frame[7U + i] = pixels[i];
    }
    return i2c_write(address, frame, 7U + length);
}
