#ifndef EFUSE_BOARD_H
#define EFUSE_BOARD_H

#include <stdbool.h>
#include <stdint.h>

#define EFUSE_FIRMWARE_VERSION "0.2.0"
#define EFUSE_HARDWARE_REVISION "4768b8b"

/* Safe to call before .data and .bss are initialized. */
void board_hold_outputs_low(void);

bool board_init(void);
void board_enable_vin_sense(void);
uint32_t board_take_reset_flags(void);
uint32_t board_millis(void);
bool board_uart_putc(char character, uint32_t start_ms, uint32_t timeout_ms);
void board_idle(void);

#endif
