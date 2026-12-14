#ifndef PWM_H
#define PWM_H
#include <stdint.h>
void PWM_Init(void);
void PWM_SetDutyCycle(uint8_t dutyCycle);
uint8_t PWM_Enable(void);
void PWM_Disable(void);
#endif
