#include "led.h"
#include "tm4c123gh6pm.h"

#define RED_LED     0x02U
#define BLUE_LED    0x04U
#define GREEN_LED   0x08U

/* Exclude pins assigned to alternate functions. */
static uint32_t LED_GpioMask(void)
{
    return (RED_LED | BLUE_LED | GREEN_LED) & ~GPIO_PORTF_AFSEL_R;
}

void LED_Init(void)
{
    
    SYSCTL_RCGCGPIO_R |= (1U << 5);

    while((SYSCTL_PRGPIO_R & (1U << 5)) == 0U)
    {
    }

    GPIO_PORTF_DIR_R |= RED_LED | BLUE_LED | GREEN_LED;

    GPIO_PORTF_DEN_R |= RED_LED | BLUE_LED | GREEN_LED;

    GPIO_PORTF_DATA_R &= ~LED_GpioMask();
}

void LED_SetColor(uint8_t color)
{
    
    GPIO_PORTF_DATA_R &= ~LED_GpioMask();

    GPIO_PORTF_DATA_R |= (color & LED_GpioMask());
}

void LED_OffAll(void)
{
    GPIO_PORTF_DATA_R &= ~LED_GpioMask();
}
