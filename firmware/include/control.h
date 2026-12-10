#ifndef EFUSE_CONTROL_H
#define EFUSE_CONTROL_H

#include <stdbool.h>
#include <stdint.h>

bool control_init(void);
void control_foreground(void);
void control_tick(uint32_t now);

#endif
