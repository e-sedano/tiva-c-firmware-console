
#include <stdint.h>
#include "tm4c123gh6pm.h"
#include "adc.h"

#define ADC_TIMEOUT 100000U
#define ADC_MAX_VALUE 4095U
#define ADC_REFERENCE_MV 3300U

volatile uint16_t adcValue = ADC_ERROR;
volatile uint32_t voltageMV = 0U;

volatile uint32_t adcSampleCount = 0U;
volatile uint32_t adcErrorCount = 0U;
volatile uint8_t adcReadStatus = 1U;

static uint8_t adcInitialized = 0U;

void ADC_Init(void)
{
    uint32_t timeout = ADC_TIMEOUT;

    adcInitialized = 0U;
    adcValue = ADC_ERROR;
    voltageMV = 0U;
    adcSampleCount = 0U;
    adcErrorCount = 0U;
    adcReadStatus = 1U;

    /* Enable peripheral clocks */
    SYSCTL_RCGCGPIO_R |= 0x10U;
    SYSCTL_RCGCADC_R |= 0x01U;

    /* Wait for Port E */
    while((SYSCTL_PRGPIO_R & 0x10U) == 0U)
    {
        if(timeout-- == 0U)
        {
            return;
        }
    }

    /* Wait for ADC0 */
    timeout = ADC_TIMEOUT;

    while((SYSCTL_PRADC_R & 0x01U) == 0U)
    {
        if(timeout-- == 0U)
        {
            return;
        }
    }

    /* Configure PE3 as analog input */
    GPIO_PORTE_DIR_R &= ~0x08U;
    GPIO_PORTE_AFSEL_R |= 0x08U;
    GPIO_PORTE_DEN_R &= ~0x08U;
    GPIO_PORTE_AMSEL_R |= 0x08U;

    /* Disable Sample Sequencer 3 */
    ADC0_ACTSS_R &= ~0x08U;

    /* Select software triggering */
    ADC0_EMUX_R &= ~0xF000U;

    /* Select AIN0 */
    ADC0_SSMUX3_R = 0x00U;

    /* Configure single sample */
    ADC0_SSCTL3_R = 0x06U;

    /* Disable interrupts */
    ADC0_IM_R &= ~0x08U;

    /* Clear completion flag */
    ADC0_ISC_R = 0x08U;

    /* Enable Sample Sequencer 3 */
    ADC0_ACTSS_R |= 0x08U;

    adcInitialized = 1U;
}

uint16_t ADC_Read(void)
{
    uint32_t timeout = ADC_TIMEOUT;
    uint16_t result;

    if(adcInitialized == 0U)
    {
        return ADC_ERROR;
    }

    /* Trigger conversion */
    ADC0_PSSI_R = 0x08U;

    /* Wait for completion */
    while((ADC0_RIS_R & 0x08U) == 0U)
    {
        if(timeout-- == 0U)
        {
            return ADC_ERROR;
        }
    }

    /* Read 12-bit result */
    result = (uint16_t)(ADC0_SSFIFO3_R & 0x0FFFU);

    /* Clear completion flag */
    ADC0_ISC_R = 0x08U;

    return result;
}

void ADC_Update(void)
{
    uint16_t sample = ADC_Read();

    if(sample == ADC_ERROR)
    {
        adcValue = ADC_ERROR;
        voltageMV = 0U;
        adcReadStatus = 1U;
        adcErrorCount++;
        return;
    }

    /* Store latest measurement */
    adcValue = sample;

    /* Convert to millivolts */
    voltageMV = ((uint32_t)sample * ADC_REFERENCE_MV)
                / ADC_MAX_VALUE;

    adcReadStatus = 0U;
    adcSampleCount++;
}

uint16_t ADC_GetValue(void)
{
    return adcValue;
}

uint32_t ADC_GetVoltageMV(void)
{
    return voltageMV;
}

