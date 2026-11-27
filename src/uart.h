#ifndef UART_H
#define UART_H

#include <stdint.h>

void uart_init(void);
int uart_read(void);
void uart_write_byte(uint8_t value);
void uart_write(const char *text);

#endif
