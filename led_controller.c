#include "led_controller.h"
#include "led.h"
#include "blink.h"
#include "pwm.h"
#include "adc.h"

#define ADC_MAX_VALUE 4095U

volatile uint32_t ledAdcUpdateCount = 0U;

static LEDMode currentMode = LED_MODE_GPIO;

void LEDController_Init(void)
{
    PWM_Disable();
    Blink_Stop();
    currentMode = LED_MODE_GPIO;
}

uint8_t LEDController_SetMode(LEDMode mode)
{
    if((mode != LED_MODE_GPIO) && (mode != LED_MODE_PWM_MANUAL) &&
       (mode != LED_MODE_PWM_ADC))
    {
        return 1U;
    }
    if(mode == currentMode)
    {
        return 0U;
    }
    Blink_Stop();
    PWM_Disable();
    LED_OffAll();
    currentMode = LED_MODE_GPIO;
    if(mode != LED_MODE_GPIO)
    {
        if(PWM_Enable() != 0U)
        {
            return 1U;
        }
    }
    currentMode = mode;
    return 0U;
}

LEDMode LEDController_GetMode(void)
{
    return currentMode;
}

uint8_t LEDController_SetBrightness(uint8_t duty)
{
    if((currentMode != LED_MODE_PWM_MANUAL) || (duty > 100U))
    {
        return 1U;
    }
    PWM_SetDutyCycle(duty);
    return 0U;
}

void LEDController_Update(void)
{
    uint16_t sample;
    uint8_t dutyCycle;
    if(currentMode == LED_MODE_GPIO)
    {
        Blink_Update();
    }
    else if(currentMode == LED_MODE_PWM_ADC)
    {
        /* Retrieve latest ADC sample */
        sample = ADC_GetValue();

        if(sample > ADC_MAX_VALUE)
        {
            PWM_SetDutyCycle(0U);
            return;
        }

        /* Convert ADC sample to brightness */
        dutyCycle = (uint8_t)
            (((uint32_t)sample * 100U) / ADC_MAX_VALUE);

        PWM_SetDutyCycle(dutyCycle);
        ledAdcUpdateCount++;
    }
}
