
#ifndef ADC_H
#define ADC_H

#include <stdint.h>

#define ADC_ERROR 0xFFFFU

void ADC_Init(void);
uint16_t ADC_Read(void);

void ADC_Update(void);
uint16_t ADC_GetValue(void);
uint32_t ADC_GetVoltageMV(void);

#endif
