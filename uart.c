#include "clock.h"
#include "tm4c123gh6pm.h"
#include "uart.h"
#include "ringbuffer.h"

static RingBuffer uartRxBuffer;

void UART0_Init(void){
    uint32_t baudDiv64 = (4U * Clock_GetFrequency() + 4800U) / 9600U;
	
		SYSCTL_RCGCUART_R |= 0x01;			// Enable UART0 clock
		SYSCTL_RCGCGPIO_R |= 0x01;			// Enable Port A clock
	
		while((SYSCTL_PRUART_R & 0x01U) == 0U) {}
        while((SYSCTL_PRGPIO_R & 0x01U) == 0U) {}
        UART0_CTL_R &= ~0x21U;						// Disable UART0 during setup
		
		UART0_IBRD_R = baudDiv64 / 64U;
		UART0_FBRD_R = baudDiv64 % 64U;
		UART0_LCRH_R = 0x70;						// 8 bit, FIFO enable
		UART0_CC_R = 0x00;							// Use system clock
	
		GPIO_PORTA_AFSEL_R |= 0x03;			// PA0, PA1 alternate function
		GPIO_PORTA_PCTL_R &= ~0x000000FF;
		GPIO_PORTA_PCTL_R |= 0x00000011;	//PA0/PA1 = UART
		GPIO_PORTA_DEN_R |= 0x03;					// Digital enable PA0, PA1
		GPIO_PORTA_AMSEL_R &= ~0x03;			// Digital analog on PA0, PA1
		
		
		
		/*	Initialize the UART driver's receive ring buffer	*/
		RingBuffer_Init(&uartRxBuffer);

		/*	clear any old/pending UART interrupt flags before enabling interrupts	*/
		UART0_ICR_R = 0x7FFU;
		
		/*
		* Set RX FIFO interrupt threshold to 1/8 full.
		*
		* RXIFLSEL is bits 5:3.
		* 000 = 1/8 full.
		*
		* This makes the UART react after fewer received characters	*/
		UART0_IFLS_R &= ~0x38U;
		
		
		/*	enable UART0 receive interrupt; Bit 4 = RX interrupt and Bit 6 = Receive Timeout interrupt	*/
		UART0_IM_R |= 0x50U;
		
		/*	enable UART0 interrupt inside the NVIC	*/
		NVIC_EN0_R |= (1U << 5);
		
		/*	enable UART, TX, & RX	*/
		UART0_CTL_R |= 0x301U; 				
}

/******************************************************************************
	Function: UART0_Handler
	
	Purpose:
		Transfers waiting UART hardware bytes into the software ring buffer
******************************************************************************/
void UART0_Handler(void)
{
		uint8_t receivedByte;
	
		
		/*
     * Keep reading while the hardware RX FIFO contains data.
     *
     * RXFE = 0 means the FIFO is NOT empty.
     */
		while((UART0_FR_R & 0x10U) == 0U)
		{
				/*	read one received byte from UART hardware	*/
				receivedByte = (uint8_t)(UART0_DR_R & 0xFFU);
				
				/*	Store it in the software ring buffer	*/
				(void)RingBuffer_Push(&uartRxBuffer, receivedByte);
		}
		
		/*	clear UART receive interrupt	*/
		UART0_ICR_R = 0x50U;
}



void UART0_SendChar(char c){
		
		while((UART0_FR_R & 0x20) != 0){
				// Wait while transmit FIFO is full
		}
		
		UART0_DR_R = c;
}


void UART0_WriteString(const char *str){
		while(*str != '\0'){
			
				UART0_SendChar(*str);
				str++;
		}
}

/******************************************************************************
 * Function: UART0_ReadChar
 *
 * Purpose:
 *   Removes the oldest received character from the software ring buffer.
 ******************************************************************************/
char UART0_ReadChar(void)
{
    uint8_t receivedByte;

    /*
     * Pop returns 0U if the buffer is empty.
     */
    if(RingBuffer_Pop(&uartRxBuffer, &receivedByte) == 0U)
    {
        return '\0';
    }

    return (char)receivedByte;
}

void UART0_ReadLine(char *buffer, unsigned int maxLength){
		unsigned int index = 0;
		char c;
	
		while(1){
		
				c = UART0_ReadChar();
			
				if(c == '\r' || c == '\n'){
				
						buffer[index] = '\0';
						UART0_WriteString("\r\n");
						return;
				}
				
				if(index < maxLength - 1){
				
						buffer[index] = c;
						index++;
						UART0_SendChar(c);
				}
		
		}

}

/******************************************************************************
 * Function: UART0_CharAvailable
 *
 * Purpose:
 *   Checks whether the UART receive ring buffer contains unread data.
 ******************************************************************************/
unsigned char UART0_CharAvailable(void)
{
    /*
     * IsEmpty() returns 1U when no bytes are stored.
     * Reverse that result for our CharAvailable API.
     */
    if(RingBuffer_IsEmpty(&uartRxBuffer) != 0U){
				return 0U;
		}
		
		return 1U;
}

/******************************************************************************
 * Function: UART0_FlushReceive
 *
 * Purpose:
 *   Discards characters from both the hardware FIFO and software buffer.
 ******************************************************************************/
void UART0_FlushReceive(void)
{
    volatile uint32_t discardedData;

    /*
     * Empty the UART hardware receive FIFO.
     */
    while((UART0_FR_R & 0x10U) == 0U)
    {
        discardedData = UART0_DR_R;
    }

    (void)discardedData;

    /*
     * Reset the software ring buffer to its empty state.
     */
    RingBuffer_Init(&uartRxBuffer);
}