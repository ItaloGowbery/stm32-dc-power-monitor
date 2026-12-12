#include "button.h"
#include "gpio.h"

#include <stdint.h>

enum { DEBOUNCE_MS = 25, LONG_PRESS_MS = 2000 };

static bool stable_pressed;
static uint8_t debounce_ms;
static uint16_t held_ms;

button_event_t button_tick(void)
{
    if (gpio_button_pressed() == stable_pressed) {
        debounce_ms = 0;
    } else if (++debounce_ms == DEBOUNCE_MS) {
        debounce_ms = 0;
        stable_pressed = !stable_pressed;
        if (stable_pressed) {
            held_ms = 0;
            return BUTTON_NONE;
        }
        return held_ms < LONG_PRESS_MS ? BUTTON_SHORT_PRESS : BUTTON_NONE;
    }

    if (stable_pressed && held_ms < LONG_PRESS_MS && ++held_ms == LONG_PRESS_MS) {
        return BUTTON_LONG_PRESS;
    }
    return BUTTON_NONE;
}
