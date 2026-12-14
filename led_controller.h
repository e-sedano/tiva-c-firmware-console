#ifndef LED_CONTROLLER_H
#define LED_CONTROLLER_H
#include <stdint.h>
typedef enum
{
    LED_MODE_GPIO = 0,
    LED_MODE_PWM_MANUAL,
    LED_MODE_PWM_ADC
} LEDMode;
void LEDController_Init(void);
uint8_t LEDController_SetMode(LEDMode mode);
LEDMode LEDController_GetMode(void);
uint8_t LEDController_SetBrightness(uint8_t duty);
void LEDController_Update(void);
#endif
