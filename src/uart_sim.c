#include "uart_sim.h"
#include <stdio.h>
#include <string.h>

static char    tx_buf[UART_TX_BUF_SIZE];
static uint32_t head = 0;
static uint32_t tail = 0;

void UART_Init(void) {
    head = 0;
    tail = 0;
    printf("[UART] Initialized @ 115200 baud (simulated)\n");
}

void UART_SendString(const char *str) {
    while (*str) {
        uint32_t next = (head + 1) % UART_TX_BUF_SIZE;
        if (next == tail) {
            /* buffer full: in real firmware this would either block
             * or drop the byte + increment an overrun counter */
            UART_Flush();
        }
        tx_buf[head] = *str++;
        head = next;
    }
}

/* Drains the ring buffer to the "physical" line (stdout here).
 * On real hardware this body would instead be the UART TXE ISR. */
void UART_Flush(void) {
    while (tail != head) {
        putchar(tx_buf[tail]);
        tail = (tail + 1) % UART_TX_BUF_SIZE;
    }
    fflush(stdout);
}
