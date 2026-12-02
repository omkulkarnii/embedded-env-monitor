#ifndef GPIO_SIM_H
#define GPIO_SIM_H

#include <stdint.h>

/*
 * On a real MCU (e.g. STM32/AVR), GPIO is controlled through
 * memory-mapped registers, usually accessed via a struct overlaid
 * on a fixed address, e.g.:
 *
 *   #define GPIOA ((GPIO_TypeDef *) 0x40020000)
 *
 * Here we don't have real hardware, so we simulate the register
 * block in normal RAM. The rest of the firmware is written exactly
 * as it would be against real registers -- this is the standard way
 * to unit-test/demo embedded drivers without a board.
 */
typedef struct {
    volatile uint8_t LED_STATUS;     /* bit0 = status LED   */
    volatile uint8_t BUZZER_STATUS;  /* bit0 = buzzer output */
} GPIO_TypeDef;

extern GPIO_TypeDef GPIOA;

void GPIO_Init(void);
void GPIO_WriteLED(uint8_t state);
void GPIO_WriteBuzzer(uint8_t state);

#endif /* GPIO_SIM_H */
