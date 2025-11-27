#ifndef BUTTONS_H
#define BUTTONS_H

#include "iot_button.h"

typedef void (*button_callback_t)(int btn_index, button_event_t event);

// Public function to set up all buttons
void buttons_init(button_callback_t cb);

#endif // BUTTONS_H