#ifndef TIMEBASE_H
#define TIMEBASE_H

#include <stdint.h>

void board_start_timebase(void (*on_tick)(void));
uint32_t board_millis(void);

#endif
