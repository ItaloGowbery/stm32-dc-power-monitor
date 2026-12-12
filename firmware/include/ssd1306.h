#ifndef SSD1306_H
#define SSD1306_H

#include "i2c.h"

enum { SSD1306_CHUNK = 32 };

i2c_result_t ssd1306_init(uint8_t address, uint8_t rows);
i2c_result_t ssd1306_write(uint8_t address, uint8_t page, uint8_t column,
                          const uint8_t *pixels, size_t length);

#endif
