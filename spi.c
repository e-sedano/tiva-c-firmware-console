#include "clock.h"
#include <stdint.h>
#include "spi.h"
#include "tm4c123gh6pm.h"

/******************************************************************************
 * SPI Status Register Masks
 ******************************************************************************/
#define SPI_SR_TFE      0x01U  /* Transmit FIFO empty */
#define SPI_SR_TNF      0x02U  /* Transmit FIFO not full */
#define SPI_SR_RNE      0x04U  /* Receive FIFO not empty */
#define SPI_SR_RFF      0x08U  /* Receive FIFO full */
#define SPI_SR_BSY      0x10U  /* SSI peripheral busy */

void SPI_Init(void)
{
    /* Enable GPIO Port A and SSI0 clocks */
    SYSCTL_RCGCGPIO_R |= 0x01U;
    SYSCTL_RCGCSSI_R |= 0x01U;

    /* Wait until peripherals are ready */
    while((SYSCTL_PRGPIO_R & 0x01U) == 0U)
    {
    }

    while((SYSCTL_PRSSI_R & 0x01U) == 0U)
    {
    }

    /* Disable SSI0 before configuration */
    SSI0_CR1_R &= ~0x02U;

    /* Configure PA2-PA5 for SSI0 */
    GPIO_PORTA_AFSEL_R |= 0x3CU;

    /* Select SSI0 alternate functions */
    GPIO_PORTA_PCTL_R =
        (GPIO_PORTA_PCTL_R & ~0x00FFFF00U) | 0x00222200U;

    /* Enable digital functions and disable analog */
    GPIO_PORTA_DEN_R |= 0x3CU;
    GPIO_PORTA_AMSEL_R &= ~0x3CU;

    /* Set SSI0 to master mode */
    SSI0_CR1_R &= ~0x04U;

    /* Use system clock */
    SSI0_CC_R = 0x00U;

    /* Set SPI clock to 1 MHz (16 or 80 MHz system clock) */
    SSI0_CPSR_R = Clock_GetFrequency() / 1000000U;

    /* Configure 8-bit data and SPI Mode 0 */
    SSI0_CR0_R = 0x07U;

    /* Enable SSI0 */
    SSI0_CR1_R |= 0x02U;
}


uint8_t SPI_Transfer(uint8_t data)
{
	uint8_t receivedData;
	
	/*	Wait until transmit FIFO has space	*/
	while((SSI0_SR_R & 0x02U) == 0U){}
	
	/*	Send our byte		*/
	SSI0_DR_R = data;
	
	/*	Wait until received data is available	*/
	while((SSI0_SR_R & 0x04U) == 0U){}
	
	/*	Read the received byte	*/
	receivedData = (uint8_t)(SSI0_DR_R & 0xFFU);
	
	/*	return the received byte	*/
	return receivedData;
}

uint8_t SPI_IsBusy(void)
{
    if((SSI0_SR_R & SPI_SR_BSY) != 0U)
    {
        return 1U;
    }

    return 0U;
}