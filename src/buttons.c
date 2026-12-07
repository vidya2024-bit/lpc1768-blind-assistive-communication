#include "LPC17xx.h"
#include "config.h"
#include "buttons.h"

static const uint8_t pins[4] = { BUTTON_WATER_PIN, BUTTON_FOOD_PIN, BUTTON_ASSIST_PIN, BUTTON_EMERGENCY_PIN };
static uint8_t candidate[4], stable[4], long_sent;
static uint32_t changed_at[4], emergency_down_at;

void buttons_init(void) {
    uint32_t i;
    LPC_PINCON->PINSEL4 &= ~0xFFu; /* P2.0-P2.3 as GPIO */
    LPC_GPIO2->FIODIR &= ~((1u<<pins[0])|(1u<<pins[1])|(1u<<pins[2])|(1u<<pins[3]));
    for (i=0; i<4; ++i) {
        LPC_PINCON->PINMODE4 &= ~(3u << (pins[i]*2u)); /* pull-up */
        candidate[i] = stable[i] = (uint8_t)((LPC_GPIO2->FIOPIN >> pins[i]) & 1u);
        changed_at[i] = 0;
    }
    long_sent = 0; emergency_down_at = 0;
}

button_t buttons_poll(uint32_t now_ms) {
    uint32_t i;
    button_t event = BUTTON_NONE;
    for (i=0; i<4; ++i) {
        uint8_t raw = (uint8_t)((LPC_GPIO2->FIOPIN >> pins[i]) & 1u);
        if (raw != candidate[i]) { candidate[i] = raw; changed_at[i] = now_ms; }
        if (raw != stable[i] && (uint32_t)(now_ms - changed_at[i]) >= DEBOUNCE_MS) {
            stable[i] = raw;
            if (i == 3u) {
                if (stable[i] == 0u) { emergency_down_at = now_ms; long_sent = 0; }
                else { emergency_down_at = 0; }
            } else if (stable[i] == 0u && event == BUTTON_NONE) event = (button_t)(i+1u);
        }
    }
    if (stable[3] == 0u && !long_sent && (uint32_t)(now_ms-emergency_down_at) >= EMERGENCY_HOLD_MS) {
        long_sent = 1; event = BUTTON_EMERGENCY;
    }
    return event;
}
