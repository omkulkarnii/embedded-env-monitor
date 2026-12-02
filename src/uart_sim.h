#ifndef UART_SIM_H
#define UART_SIM_H

#include <stdint.h>

#define UART_TX_BUF_SIZE 128

/*
 * Simulated UART peripheral with a TX ring buffer, the way you'd
 * write a real interrupt-driven UART driver: application code pushes
 * bytes into the buffer, and a "UART TX empty" interrupt drains it.
 * Here we drain it explicitly with UART_Flush() to keep the demo
 * deterministic (a real ISR would call this on the TXE interrupt).
 */
void UART_Init(void);
void UART_SendString(const char *str);
void UART_Flush(void);

#endif /* UART_SIM_H */
