#include "gpio.h"
#include "ina219.h"
#include "ssd1306.h"
#include "timebase.h"

enum { OLED_ADDRESS = 0x3C, OLED_ROWS = 64 };

static volatile i2c_result_t oled_status;
static volatile ina219_status_t ina_status;
static volatile ina219_sample_t last_sample;
static volatile uint32_t samples_completed;

static i2c_result_t oled_pattern(void)
{
    i2c_result_t result = ssd1306_init(OLED_ADDRESS, OLED_ROWS);
    uint8_t pixels[SSD1306_CHUNK];
    for (uint8_t page = 0; page < OLED_ROWS / 8U && result == I2C_ACK; ++page) {
        for (unsigned i = 0; i < sizeof(pixels); ++i) {
            pixels[i] = ((i / 8U + page) & 1U) == 0U ? 0x00U : 0xffU;
        }
        for (unsigned column = 0; column < 128U && result == I2C_ACK; column += SSD1306_CHUNK) {
            result = ssd1306_write(OLED_ADDRESS, page, (uint8_t)column, pixels, sizeof(pixels));
        }
    }
    return result;
}

int main(void)
{
    board_start_timebase(NULL);
    i2c_init();
    oled_status = oled_pattern();
    for (;;) {
        ina219_sample_t sample;
        ina_status = ina219_sample(&sample);
        if (ina_status == INA219_OK) {
            last_sample = sample;
        }
        ++samples_completed;
        gpio_set_alert(ina_status != INA219_OK || oled_status != I2C_ACK);
        const uint32_t start = board_millis();
        while (board_millis() - start < 500U) {
            __asm volatile ("wfi");
        }
    }
}
