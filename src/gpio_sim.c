#include "gpio_sim.h"
#include <stdio.h>

/* This is our "peripheral register block" living in RAM. */
GPIO_TypeDef GPIOA;

void GPIO_Init(void) {
    GPIOA.LED_STATUS    = 0;
    GPIOA.BUZZER_STATUS = 0;
    printf("[GPIO] Initialized. LED=OFF BUZZER=OFF\n");
}

void GPIO_WriteLED(uint8_t state) {
    GPIOA.LED_STATUS = state ? 1 : 0;
    printf("[GPIO] LED  -> %s\n", state ? "ON " : "OFF");
}

void GPIO_WriteBuzzer(uint8_t state) {
    GPIOA.BUZZER_STATUS = state ? 1 : 0;
    printf("[GPIO] BUZZER -> %s\n", state ? "ON " : "OFF");
}
