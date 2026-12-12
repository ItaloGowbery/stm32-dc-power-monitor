#ifndef GPIO_H
#define GPIO_H

#include <stdbool.h>

void board_hold_outputs_low(void);
void gpio_set_alert(bool alert);
void gpio_init_button(void);
bool gpio_button_pressed(void);

#endif
