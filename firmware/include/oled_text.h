#ifndef OLED_TEXT_H
#define OLED_TEXT_H

#include "ssd1306.h"

i2c_result_t oled_clear(uint8_t address, uint8_t rows);
i2c_result_t oled_line(uint8_t address, uint8_t page, const char *text);

#endif
