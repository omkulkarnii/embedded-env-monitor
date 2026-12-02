#ifndef ADC_SIM_H
#define ADC_SIM_H

void  ADC_Init(void);
float ADC_ReadTemperature(void); /* returns degrees C  */
float ADC_ReadHumidity(void);    /* returns % relative  */

#endif /* ADC_SIM_H */
