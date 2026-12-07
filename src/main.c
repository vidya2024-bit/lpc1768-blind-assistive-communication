#include "LPC17xx.h"
#include "config.h"
#include "buttons.h"
#include "uart1.h"
#include "requests.h"
#include "feedback.h"
#include "protocol.h"
#include <stdint.h>
#include <stdio.h>

static volatile uint32_t system_ms;
static uint8_t pending_id, acknowledged;
static uint32_t request_started;
static char rx_line[32];
static uint8_t rx_len;

void SysTick_Handler(void) { ++system_ms; }
static void send_request(button_t b, uint32_t now) {
    request_t r;
    char msg[40];
    if (pending_id) { feedback_set(FEEDBACK_ERROR,0u,now); return; }
    r=requests_create(b);
    if (!r.id) return;
    pending_id=r.id; acknowledged=0u; request_started=now;
    (void)sprintf(msg,"REQ,%02u,%s\r\n",(unsigned)r.id,r.name);
    feedback_set(FEEDBACK_SENDING,(uint8_t)b,now);
    uart1_write(msg);
}

static void send_status(void) {
    char msg[40];
    if (!pending_id) (void)sprintf(msg,"STATE,00,IDLE\r\n");
    else (void)sprintf(msg,"STATE,%02u,%s\r\n",(unsigned)pending_id,acknowledged?"ACKNOWLEDGED":"WAITING_FOR_ACK");
    uart1_write(msg);
}

static void process_line(const char *line, uint32_t now) {
    parsed_command_t c=protocol_parse(line);
    char msg[32];
    if (c.command==CMD_STATUS) { send_status(); return; }
    if (!pending_id || c.id!=pending_id) { uart1_write("ERR,UNKNOWN_ID\r\n"); return; }
    if (c.command==CMD_ACK) {
        acknowledged=1u;
        feedback_set(FEEDBACK_ACK,0u,now);
        (void)sprintf(msg,"STATE,%02u,ACKNOWLEDGED\r\n",(unsigned)pending_id); uart1_write(msg);
    } else if (c.command==CMD_DONE) {
        (void)sprintf(msg,"STATE,%02u,COMPLETED\r\n",(unsigned)pending_id); uart1_write(msg);
        pending_id=0u; acknowledged=0u; feedback_set(FEEDBACK_ACK,0u,now);
    } else uart1_write("ERR,BAD_COMMAND\r\n");
}

static void poll_uart(uint32_t now) {
    char c;
    while (uart1_getc(&c)) {
        if (c=='\r' || c=='\n') {
            if (rx_len) { rx_line[rx_len]='\0'; process_line(rx_line,now); rx_len=0u; }
        } else if (c>=32 && c<=126) {
            if (rx_len < sizeof(rx_line)-1u) rx_line[rx_len++]=c;
            else { rx_len=0u; uart1_write("ERR,LINE_TOO_LONG\r\n"); }
        }
    }
}

int main(void) {
    SysTick_Config(CPU_CLOCK_HZ/1000u);
    buttons_init(); feedback_init(); uart1_init(UART1_BAUD);
    uart1_write("READY,LPC1768\r\n");
    for (;;) {
        uint32_t now=system_ms;
        button_t b=buttons_poll(now);
        if (b!=BUTTON_NONE) send_request(b,now);
        poll_uart(now);
        if (pending_id && (uint32_t)(now-request_started)>=REQUEST_TIMEOUT_MS) {
            uart1_write("ERR,REQUEST_TIMEOUT\r\n"); pending_id=0u; acknowledged=0u;
            feedback_set(FEEDBACK_ERROR,0u,now);
        }
        feedback_poll(now);
    }
}
