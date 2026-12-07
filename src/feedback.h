#ifndef FEEDBACK_H
#define FEEDBACK_H
#include <stdint.h>
typedef enum { FEEDBACK_IDLE, FEEDBACK_SENDING, FEEDBACK_ACK, FEEDBACK_ERROR } feedback_state_t;
void feedback_init(void);
void feedback_set(feedback_state_t state, uint8_t request_type, uint32_t now_ms);
void feedback_poll(uint32_t now_ms);
#endif
