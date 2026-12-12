#ifndef BUTTON_H
#define BUTTON_H

typedef enum {
    BUTTON_NONE,
    BUTTON_SHORT_PRESS,
    BUTTON_LONG_PRESS
} button_event_t;

/* Call once every millisecond after initializing the button GPIO. */
button_event_t button_tick(void);

#endif
