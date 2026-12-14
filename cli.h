#ifndef CLI_H
#define CLI_H

/******************************************************************************
 * Function: CLI_Init
 *
 * Purpose:
 *   Initializes the CLI input buffer and prints the startup prompt.
 ******************************************************************************/
void CLI_Init(void);

/******************************************************************************
 * Function: CLI_Update
 *
 * Purpose:
 *   Checks for UART input without blocking.
 *
 *   When Enter is pressed, it sends the completed command to
 *   Command_Process().
 ******************************************************************************/
void CLI_Update(void);

#endif