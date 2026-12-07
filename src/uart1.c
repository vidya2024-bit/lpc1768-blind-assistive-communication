#include "LPC17xx.h"
#include "config.h"
#include "uart1.h"

void uart1_init(uint32_t baud) {
    uint32_t pclk, divisor;
    LPC_SC->PCONP |= (1u<<4);
    LPC_SC->PCLKSEL0 = (LPC_SC->PCLKSEL0 & ~(3u<<8)) | (1u<<8); /* PCLK=CCLK */
    LPC_PINCON->PINSEL0 = (LPC_PINCON->PINSEL0 & ~(3u<<30)) | (1u<<30); /* P0.15 TXD1 */
    LPC_PINCON->PINSEL1 = (LPC_PINCON->PINSEL1 & ~3u) | 1u;             /* P0.16 RXD1 */
    pclk = CPU_CLOCK_HZ; /* UART1 PCLK is configured to CCLK above. */
    divisor = (pclk + (8u*baud)) / (16u*baud);
    LPC_UART1->LCR = 0x83u; /* 8 data bits, no parity, one stop, DLAB */
    LPC_UART1->DLM = (divisor >> 8) & 0xFFu;
    LPC_UART1->DLL = divisor & 0xFFu;
    LPC_UART1->FDR = (1u<<4) | 0u;
    LPC_UART1->FCR = 0x07u;
    LPC_UART1->LCR = 0x03u;
}

void uart1_putc(char c) {
    while ((LPC_UART1->LSR & (1u<<5)) == 0u) { }
    LPC_UART1->THR = (uint8_t)c;
}

void uart1_write(const char *s) { while (*s) uart1_putc(*s++); }

int uart1_getc(char *c) {
    if ((LPC_UART1->LSR & 1u) == 0u) return 0;
    *c = (char)LPC_UART1->RBR;
    return 1;
}
