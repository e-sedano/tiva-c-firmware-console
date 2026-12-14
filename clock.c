#include <stdint.h>
#include "tm4c123gh6pm.h"
#include "clock.h"

#define CLOCK_TIMEOUT 1000000U
#define CLOCK_FREQ    80000000U

static uint32_t systemClockHz = 0U;

uint8_t Clock_Init(void)
{
    uint32_t timeout = CLOCK_TIMEOUT;

    systemClockHz = 0U;

    /* Use RCC2 */
    SYSCTL_RCC2_R |= 0x80000000U;

    /* Bypass PLL during configuration */
    SYSCTL_RCC2_R |= 0x00000800U;

    /* Enable main oscillator */
    SYSCTL_RCC_R &= ~0x00000001U;

    /* Select 16 MHz crystal */
    SYSCTL_RCC_R =
        (SYSCTL_RCC_R & ~0x000007C0U)
        | 0x00000540U;

    /* Select main oscillator */
    SYSCTL_RCC2_R &= ~0x00000070U;

    /* Power on PLL */
    SYSCTL_RCC2_R &= ~0x00002000U;

    /* Use 400 MHz PLL */
    SYSCTL_RCC2_R |= 0x40000000U;

    /* Divide 400 MHz by 5 */
    SYSCTL_RCC2_R =
        (SYSCTL_RCC2_R & ~0x1FC00000U)
        | (4U << 22);

    /* Enable system clock divider */
    SYSCTL_RCC_R |= 0x00400000U;

    /* Wait for PLL lock */
    while((SYSCTL_RIS_R & 0x00000040U) == 0U)
    {
        if(timeout-- == 0U)
        {
            return 1U;
        }
    }

    /* Switch to PLL clock */
    SYSCTL_RCC2_R &= ~0x00000800U;

    systemClockHz = CLOCK_FREQ;

    return 0U;
}

uint32_t Clock_GetFrequency(void)
{
    return systemClockHz;
}
