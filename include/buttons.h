#ifndef BUTTONS_H
#define BUTTONS_H

#include <stdint.h>

typedef enum {
    BTN_EVENT_NONE,
    BTN_EVENT_INC,
    BTN_EVENT_DEC,
    BTN_EVENT_START_PAUSE,
    BTN_EVENT_ABORT
} button_event_t;

void buttons_init(void);

button_event_t buttons_process(void);

#endif