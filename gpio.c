#include "tm4c123gh6pm.h"
#include "gpio.h"

void GPIO_PortF_OutputInit(unsigned char pins)
{
    SYSCTL_RCGCGPIO_R |= 0x20;

    GPIO_PORTF_DIR_R |= pins;    // output
    GPIO_PORTF_DEN_R |= pins;    // digital enable
}

void GPIO_PortF_InputInit(unsigned char pins)
{
    SYSCTL_RCGCGPIO_R |= 0x20;

    GPIO_PORTF_DIR_R &= ~pins;   // input
    GPIO_PORTF_DEN_R |= pins;    // digital enable
    GPIO_PORTF_PUR_R |= pins;    // pull-up resistor
}

void GPIO_PortF_Write(unsigned char pins, unsigned char value)
{
    if(value == GPIO_HIGH)
    {
        GPIO_PORTF_DATA_R |= pins;
    }
    else
    {
        GPIO_PORTF_DATA_R &= ~pins;
    }
}

unsigned char GPIO_PortF_Read(unsigned char pins)
{
    return GPIO_PORTF_DATA_R & pins;
}