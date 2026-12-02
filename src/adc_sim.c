#include "adc_sim.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

/* On real hardware this would read raw ADC counts and apply the
 * sensor's conversion formula (e.g. LM35: V = Temp * 10mV).
 * Here we model a slowly drifting sensor with a random walk so the
 * demo shows realistic, gradually changing values instead of noise. */

static float sim_temp     = 26.0f;
static float sim_humidity = 55.0f;

void ADC_Init(void) {
    srand((unsigned int)time(NULL));
    printf("[ADC] Initialized, 12-bit, 2 channels (TEMP, HUMIDITY)\n");
}

static float drift(float value, float min, float max, float step) {
    float delta = ((float)(rand() % 200) - 100.0f) / 100.0f * step; /* -step..+step */
    value += delta;
    if (value < min) value = min;
    if (value > max) value = max;
    return value;
}

float ADC_ReadTemperature(void) {
    sim_temp = drift(sim_temp, 15.0f, 45.0f, 1.2f);
    return sim_temp;
}

float ADC_ReadHumidity(void) {
    sim_humidity = drift(sim_humidity, 20.0f, 90.0f, 2.5f);
    return sim_humidity;
}
