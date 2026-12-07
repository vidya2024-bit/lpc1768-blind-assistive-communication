#include "requests.h"
static uint8_t next_id = 1u;
request_t requests_create(button_t button) {
    static const char *const names[] = { "", "WATER", "FOOD", "ASSISTANCE", "EMERGENCY" };
    request_t r = { 0u, "" };
    if (button < BUTTON_WATER || button > BUTTON_EMERGENCY) return r;
    r.id = next_id++;
    if (next_id > 99u) next_id = 1u;
    r.name = names[(unsigned)button];
    return r;
}
