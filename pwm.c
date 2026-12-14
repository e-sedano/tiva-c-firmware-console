#include "clock.h"
#include <stdint.h>
#include "tm4c123gh6pm.h"
#include "pwm.h"

#define PWM_TIMEOUT     100000U
#define PWM_FREQ        1000U
#define PWM_DIVIDER     2U
#define PWM_OUTPUT      0x20U

static uint32_t pwmPeriod;
static uint8_t pwmActive = 0U;
static uint8_t pwmInitialized = 0U;

volatile uint8_t pwmInitStatus = 1U;
volatile uint8_t pwmDutyCycle = 0U;

void PWM_Init(void)
{
    uint32_t timeout = PWM_TIMEOUT;

    pwmInitialized = 0U;
    pwmActive = 0U;
    pwmInitStatus = 1U;

    /* Enable Port F and PWM1 clocks */
    SYSCTL_RCGCGPIO_R |= 0x20U;
    SYSCTL_RCGCPWM_R |= 0x02U;

    /* Wait for Port F */
    while((SYSCTL_PRGPIO_R & 0x20U) == 0U)
    {
        if(timeout-- == 0U)
        {
            return;
        }
    }

    /* Wait for PWM1 */
    timeout = PWM_TIMEOUT;

    while((SYSCTL_PRPWM_R & 0x02U) == 0U)
    {
        if(timeout-- == 0U)
        {
            return;
        }
    }

    /* PWM clock = system clock / 2 */
    SYSCTL_RCC_R = (SYSCTL_RCC_R & ~0x000E0000U) | 0x00100000U;
    pwmPeriod = Clock_GetFrequency() / (PWM_DIVIDER * PWM_FREQ);
    if((pwmPeriod < 2U) || (pwmPeriod > 65536U))
    {
        return;
    }

    PWM1_ENABLE_R &= ~PWM_OUTPUT;

    /* Disable Generator 2 */
    PWM1_2_CTL_R = 0U;

    /* Configure PWM actions */
    PWM1_2_GENB_R = 0x0000080CU;

    /* Configure period and compare value */
    PWM1_2_LOAD_R = pwmPeriod - 1U;
    PWM1_2_CMPB_R = (pwmPeriod / 2U) - 1U;

    /* Enable Generator 2 */
    PWM1_2_CTL_R = 0x01U;

    pwmInitialized = 1U;
    pwmInitStatus = 0U;

    PWM1_2_GENB_R = 0x08U;
    pwmDutyCycle = 0U;
    pwmActive = 0U;
}

void PWM_SetDutyCycle(uint8_t dutyCycle)
{
    uint32_t highTicks;

    if((pwmInitialized == 0U) || (pwmActive == 0U))
    {
        return;
    }

    if(dutyCycle > 100U)
    {
        dutyCycle = 100U;
    }

    pwmDutyCycle = dutyCycle;

    /* Fully OFF */
    if(dutyCycle == 0U)
    {
        PWM1_2_GENB_R = 0x00000008U;
    }
    /* Fully ON */
    else if(dutyCycle == 100U)
    {
        PWM1_2_GENB_R = 0x0000000CU;
    }
    else
    {
        highTicks = (pwmPeriod * dutyCycle) / 100U;

        PWM1_2_CMPB_R =
            (pwmPeriod - 1U) - highTicks;

        PWM1_2_GENB_R = 0x0000080CU;
    }

    PWM1_ENABLE_R |= PWM_OUTPUT;
}

uint8_t PWM_Enable(void)
{
    if(pwmInitialized == 0U)
    {
        return 1U;
    }
    PWM1_ENABLE_R &= ~PWM_OUTPUT;
    GPIO_PORTF_DATA_R &= ~0x02U;
    /* Configure PF1 for M1PWM5 */
    GPIO_PORTF_DIR_R |= 0x02U;
    GPIO_PORTF_AFSEL_R |= 0x02U;
    GPIO_PORTF_DEN_R |= 0x02U;
    GPIO_PORTF_AMSEL_R &= ~0x02U;

    GPIO_PORTF_PCTL_R =
        (GPIO_PORTF_PCTL_R & ~0x000000F0U)
        | 0x00000050U;

    pwmActive = 1U;
    PWM_SetDutyCycle(0U);
    return 0U;
}

void PWM_Disable(void)
{
    if(pwmInitialized == 0U)
    {
        return;
    }
    PWM1_ENABLE_R &= ~PWM_OUTPUT;
    GPIO_PORTF_DATA_R &= ~0x02U;
    GPIO_PORTF_AFSEL_R &= ~0x02U;
    GPIO_PORTF_PCTL_R &= ~0x000000F0U;
    pwmActive = 0U;
    pwmDutyCycle = 0U;
}
