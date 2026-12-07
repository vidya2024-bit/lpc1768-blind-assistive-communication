#ifndef BUTTONS_H
#define BUTTONS_H
#include <stdint.h>
typedef enum { BUTTON_NONE=0, BUTTON_WATER, BUTTON_FOOD, BUTTON_ASSIST, BUTTON_EMERGENCY } button_t;
void buttons_init(void);
button_t buttons_poll(uint32_t now_ms);
#endif
\n