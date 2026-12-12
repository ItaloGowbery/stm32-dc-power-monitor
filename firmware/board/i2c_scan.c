#include "gpio.h"
#include "i2c.h"
#include "timebase.h"

static volatile uint8_t scan_result[128];
static volatile uint32_t scans_completed;

int main(void)
{
    board_start_timebase(NULL);
    i2c_init();

    for (;;) {
        for (uint8_t address = 0x08U; address <= 0x77U; ++address) {
            scan_result[address] = (uint8_t)i2c_write(address, NULL, 0);
        }
        ++scans_completed;
        bool ina_present = false;
        for (uint8_t address = 0x40U; address <= 0x4FU; ++address) {
            ina_present = ina_present || scan_result[address] == I2C_ACK;
        }
        const bool oled_present = scan_result[0x3C] == I2C_ACK || scan_result[0x3D] == I2C_ACK;
        gpio_set_alert(!ina_present || !oled_present);

        const uint32_t start = board_millis();
        while (board_millis() - start < 1000U) {
            __asm volatile ("wfi");
        }
    }
}
