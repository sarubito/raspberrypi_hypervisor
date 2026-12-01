#ifndef UART_H
#define UART_H

#include "../base/custom_types.h"

#define UART_REGISTER_BASE 0xFE201000ULL


bool uart_init();
void uart_send(char c);
char uart_receive(void);

#endif // UART_H