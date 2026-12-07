#include "LPC17xx.h"
#include "config.h"
#include "feedback.h"
static feedback_state_t state;
static uint8_t type;
static uint32_t started;
static void pin_write(uint32_t port, uint32_t pin, uint8_t on) {
    LPC_GPIO_TypeDef *gpio;
    switch (port) {
        case 0u: gpio=LPC_GPIO0; break;
        case 1u: gpio=LPC_GPIO1; break;
        case 2u: gpio=LPC_GPIO2; break;
        case 3u: gpio=LPC_GPIO3; break;
        default: gpio=LPC_GPIO4; break;
    }
    if (on) gpio->FIOSET = 1u<<pin;
    else gpio->FIOCLR = 1u<<pin;
}
void feedback_init(void) {
    LPC_PINCON->PINSEL3 &= ~((3u<<4)|(3u<<8)|(3u<<10)); /* P1.18, P1.20, P1.21 GPIO */
    LPC_PINCON->PINSEL4 &= ~(3u<<(BUZZER_PIN*2u));
    LPC_GPIO1->FIODIR |= (1u<<LED_SEND_PIN)|(1u<<LED_ACK_PIN)|(1u<<LED_ERROR_PIN);
    LPC_GPIO2->FIODIR |= 1u<<BUZZER_PIN;
    feedback_set(FEEDBACK_IDLE, 0u, 0u);
}
void feedback_set(feedback_state_t s, uint8_t request_type, uint32_t now_ms) {
    state=s; type=request_type; started=now_ms;
    pin_write(1u,LED_SEND_PIN,0u); pin_write(1u,LED_ACK_PIN,0u); pin_write(1u,LED_ERROR_PIN,0u);
    pin_write(BUZZER_PORT,BUZZER_PIN,0u);
    if (s==FEEDBACK_SENDING) pin_write(1u,LED_SEND_PIN,1u);
    if (s==FEEDBACK_ACK) pin_write(1u,LED_ACK_PIN,1u);
    if (s==FEEDBACK_ERROR) pin_write(1u,LED_ERROR_PIN,1u);
}
void feedback_poll(uint32_t now_ms) {
    uint32_t elapsed=now_ms-started, on=0u;
    if (state==FEEDBACK_SENDING) on=(elapsed%500u)<100u;
    else if (state==FEEDBACK_ACK) on=(elapsed%700u)<100u;
    else if (state==FEEDBACK_ERROR) on=(elapsed%250u)<100u;
    else if (type==1u) on=(elapsed<120u);
    else if (type==2u) on=(elapsed<120u || (elapsed>=240u && elapsed<360u));
    else if (type==3u) on=(elapsed<120u || (elapsed>=240u && elapsed<360u) || (elapsed>=480u && elapsed<600u));
    else if (type==4u) on=(elapsed<200u || (elapsed>=350u && elapsed<550u) || (elapsed>=700u && elapsed<1200u));
    pin_write(BUZZER_PORT,BUZZER_PIN,(uint8_t)on);
    if ((state==FEEDBACK_ACK || state==FEEDBACK_ERROR) && elapsed>1200u) feedback_set(FEEDBACK_IDLE,0u,now_ms);
}
