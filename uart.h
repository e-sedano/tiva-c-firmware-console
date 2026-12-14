#ifndef UART_H
#define UART_H

#include <stdint.h>


/******************************************************************************
 * Function: UART0_Init
 *
 * Purpose:
 *   Initializes UART0 and its receive ring buffer.
 ******************************************************************************/
void UART0_Init(void);

/******************************************************************************
		Function: UART0_Handler

		Purpose: 
				Transfers waiting UART hardware bytes into the software ring buffer

******************************************************************************/
void UART0_Handler(void);


/******************************************************************************
 * Function: UART0_SendChar
 *
 * Purpose:
 *   Sends one character through UART0.
 ******************************************************************************/
void UART0_SendChar(char c);

/******************************************************************************
 * Function: UART0_WriteString
 *
 * Purpose:
 *   Sends a null-terminated string through UART0.
 ******************************************************************************/
void UART0_WriteString(const char *str);

/******************************************************************************
 * Function: UART0_ReadChar
 *
 * Purpose:
 *   Removes and returns the oldest character from the receive ring buffer.
 *
 * Returns:
 *   The received character.
 *   '\0' if no character is available.
 ******************************************************************************/
char UART0_ReadChar(void);
void UART0_ReadLine(char *buffer, unsigned int maxLength);


/******************************************************************************
 * Function: UART0_CharAvailable
 *
 * Purpose:
 *   Checks whether the software receive ring buffer contains a character.
 *
 * Returns:
 *   1U when a character is available.
 *   0U when the buffer is empty.
 ******************************************************************************/
unsigned char UART0_CharAvailable(void);


/******************************************************************************
 * Function: UART0_FlushReceive
 *
 * Purpose:
 *   Discards all received hardware and buffered characters.
 ******************************************************************************/
void UART0_FlushReceive(void);

#endif