#ifndef UART_H
#define UART_H

#include <stdint.h>
#include <stdbool.h>

void UART_Init(void);
void UART_SendByte(uint8_t data);
void UART_SendString(const char *text);
bool UART_ReadByte(uint8_t *data);
bool UART_TakeRxOverflow(void);

#endif
