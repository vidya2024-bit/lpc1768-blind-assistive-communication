#ifndef UART1_H
#define UART1_H
#include <stdint.h>
void uart1_init(uint32_t baud);
void uart1_putc(char c);
void uart1_write(const char *s);
int uart1_getc(char *c);
#endif
\n