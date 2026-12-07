#ifndef REQUESTS_H
#define REQUESTS_H
#include <stdint.h>
#include "buttons.h"
typedef struct { uint8_t id; const char *name; } request_t;
request_t requests_create(button_t button);
#endif
