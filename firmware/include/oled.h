#ifndef EFUSE_OLED_H
#define EFUSE_OLED_H

#include "monitor.h"

typedef enum { OLED_STARTING, OLED_READY, OLED_FAILED } oled_status;

void oled_render(const monitor_frame *frame, bool energy_page);
/* Each call makes at most one I²C transaction. */
oled_status oled_step(bool allow_restart);

#endif
