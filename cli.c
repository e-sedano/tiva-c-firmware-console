/******************************************************************************
 * File: cli.c
 *
 * Description:
 * Receives UART characters without blocking, builds one complete command,
 * and sends the command to the command parser.
 ******************************************************************************/

#include "cli.h"
#include "command.h"
#include "uart.h"
#include "timer.h"

#define CLI_BUFFER_SIZE 64U

/*
 * Stores the command currently being typed.
 */
static char cliBuffer[CLI_BUFFER_SIZE];

/*
 * Index of the next empty position in cliBuffer.
 */
static unsigned int cliBufferIndex;

/******************************************************************************
 * Function: CLI_Init
 *
 * Purpose:
 *   Clears the input buffer and displays the startup prompt.
 ******************************************************************************/
void CLI_Init(void)
{
    unsigned long startupTime;

    cliBufferIndex = 0U;
    cliBuffer[0] = '\0';

    /*
     * Wait briefly so the USB/UART connection settles after reset.
     * This prevents the startup gibberish we fixed earlier.
     */
    startupTime = Timer_GetMilliseconds();

    while((Timer_GetMilliseconds() - startupTime) < 200U)
    {
    }

    /*
     * Remove any junk characters received during reset.
     */
    UART0_FlushReceive();

    /*
     * Clear the terminal screen and move the cursor home.
     */
    UART0_WriteString("\x1B[2J");
    UART0_WriteString("\x1B[H");

    UART0_WriteString("FirmwareFoundation CLI\r\n");
    UART0_WriteString("Type help\r\n");
    UART0_WriteString("> ");
}

/******************************************************************************
 * Function: CLI_Update
 *
 * Purpose:
 *   Processes at most one received character each time it is called.
 *
 *   It returns immediately when no character is waiting, allowing
 *   Blink_Update() and other modules to continue running.
 ******************************************************************************/
void CLI_Update(void)
{
    char receivedCharacter;

    /*
     * Nothing has arrived, so return without waiting.
     */
    if(UART0_CharAvailable() == 0U)
    {
        return;
    }

    receivedCharacter = UART0_ReadChar();

    /*
     * Enter marks the end of the command.
     */
    if(receivedCharacter == '\r')
    {
        UART0_WriteString("\r\n");

        /*
         * End the character array as a valid C string.
         */
        cliBuffer[cliBufferIndex] = '\0';

        /*
         * Process only non-empty commands.
         */
        if(cliBufferIndex > 0U)
        {
            Command_Process(cliBuffer);
        }

        /*
         * Prepare for the next command.
         */
        cliBufferIndex = 0U;
        cliBuffer[0] = '\0';

        UART0_WriteString("> ");

        return;
    }

    /*
     * Ignore line feed in case the terminal sends CR + LF.
     */
    if(receivedCharacter == '\n')
    {
        return;
    }

    /*
     * Support Backspace and Delete.
     */
    if((receivedCharacter == '\b') ||
       ((unsigned char)receivedCharacter == 127U))
    {
        if(cliBufferIndex > 0U)
        {
            cliBufferIndex--;

            /*
             * Remove the character visually from the terminal.
             */
            UART0_WriteString("\b \b");
        }

        return;
    }

    /*
     * Store the character if space remains.
     * Reserve one position for the ending '\0'.
     */
    if(cliBufferIndex < (CLI_BUFFER_SIZE - 1U))
    {
        cliBuffer[cliBufferIndex] = receivedCharacter;
        cliBufferIndex++;

        /*
         * Echo the character so the user sees what they typed.
         */
        UART0_SendChar(receivedCharacter);
    }
}