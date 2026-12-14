#include "command.h"
#include "led_controller.h"
#include "blink.h"
#include "led.h"
#include "uart.h"
#include "configuration.h"

#include <stdint.h>
#include <string.h>

#define COMMAND_MAX_TOKENS    4U

static uint8_t Command_Tokenize(char *commandLine,
                                char *tokens[],
                                uint8_t maxTokens);

static uint8_t Command_ParseColor(const char *colorText,
                                  uint8_t *color);

static uint8_t Command_ParseNumber(const char *numberText,
                                   uint32_t *number);

static void Command_HandleBlink(char *tokens[],
                                uint8_t tokenCount);

static void Command_PrintHelp(void);

static void Command_HandleLED(char *tokens[], uint8_t count)
{
    LEDMode mode;
    if((count == 2U) && (strcmp(tokens[1], "status") == 0))
    {
        mode = LEDController_GetMode();
        if(mode == LED_MODE_GPIO) UART0_WriteString("Mode: GPIO\r\n");
        else if(mode == LED_MODE_PWM_MANUAL) UART0_WriteString("Mode: PWM manual\r\n");
        else UART0_WriteString("Mode: PWM ADC\r\n");
        return;
    }
    if((count != 3U) || (strcmp(tokens[1], "mode") != 0))
    {
        UART0_WriteString("Usage: led mode gpio|pwm|adc\r\n");
        return;
    }
    if(strcmp(tokens[2], "gpio") == 0) mode = LED_MODE_GPIO;
    else if(strcmp(tokens[2], "pwm") == 0) mode = LED_MODE_PWM_MANUAL;
    else if(strcmp(tokens[2], "adc") == 0) mode = LED_MODE_PWM_ADC;
    else
    {
        UART0_WriteString("Invalid mode\r\n");
        return;
    }
    if(LEDController_SetMode(mode) == 0U) UART0_WriteString("Mode selected\r\n");
    else UART0_WriteString("Mode change failed\r\n");
}

static void Command_HandleBrightness(char *tokens[], uint8_t count)
{
    uint32_t value;
    if((count != 2U) || (Command_ParseNumber(tokens[1], &value) == 0U) || (value > 100U))
    {
        UART0_WriteString("Usage: brightness 0-100\r\n");
        return;
    }
    if(LEDController_SetBrightness((uint8_t)value) != 0U)
        UART0_WriteString("Select led mode pwm first\r\n");
    else UART0_WriteString("Brightness updated\r\n");
}

void Command_Process(char *commandLine)
{
    char *tokens[COMMAND_MAX_TOKENS];

    uint8_t tokenCount;

    if(commandLine == 0)
    {
        return;
    }

    tokenCount = Command_Tokenize(commandLine,
                                  tokens,
                                  COMMAND_MAX_TOKENS);

    if(tokenCount == 0U)
    {
        return;
    }

    if(strcmp(tokens[0], "blink") == 0)
    {
        Command_HandleBlink(tokens, tokenCount);
    }
    else if(strcmp(tokens[0], "led") == 0)
    {
        Command_HandleLED(tokens, tokenCount);
    }
    else if(strcmp(tokens[0], "brightness") == 0)
    {
        Command_HandleBrightness(tokens, tokenCount);
    }
    else if(strcmp(tokens[0], "help") == 0)
    {
        Command_PrintHelp();
    }
    else
    {
        UART0_WriteString("Unknown command\r\n");
        UART0_WriteString("Type help for available commands\r\n");
    }
}

static uint8_t Command_Tokenize(char *commandLine,
                                char *tokens[],
                                uint8_t maxTokens)
{
    uint8_t tokenCount = 0U;
    char *currentCharacter = commandLine;

    while(*currentCharacter != '\0')
    {
        
        while((*currentCharacter == ' ') ||
              (*currentCharacter == '\t'))
        {
            currentCharacter++;
        }

        if(*currentCharacter == '\0')
        {
            break;
        }

        if(tokenCount >= maxTokens)
        {
            break;
        }

        tokens[tokenCount] = currentCharacter;
        tokenCount++;

        while((*currentCharacter != ' ') &&
              (*currentCharacter != '\t') &&
              (*currentCharacter != '\0'))
        {
            currentCharacter++;
        }

        if(*currentCharacter != '\0')
        {
            *currentCharacter = '\0';
            currentCharacter++;
        }
    }

    return tokenCount;
}

static void Command_HandleBlink(char *tokens[],
                                uint8_t tokenCount)
{
    uint8_t color;
    uint32_t intervalMs;

    if(LEDController_GetMode() != LED_MODE_GPIO)
    {
        UART0_WriteString("Select led mode gpio first\r\n");
        return;
    }

    if((tokenCount == 2U) &&
       (strcmp(tokens[1], "stop") == 0))
    {
        Blink_Stop();

        UART0_WriteString("Blink stopped\r\n");

        return;
    }

    if(tokenCount != 3U)
    {
        UART0_WriteString("Usage: blink <color> <milliseconds>\r\n");
        UART0_WriteString("Example: blink red 500\r\n");

        return;
    }

    if(Command_ParseColor(tokens[1], &color) == 0U)
    {
        UART0_WriteString("Invalid color\r\n");
        UART0_WriteString(
            "Colors: red blue green yellow purple cyan white\r\n"
        );

        return;
    }

    if(Command_ParseNumber(tokens[2], &intervalMs) == 0U)
    {
        UART0_WriteString("Invalid interval\r\n");
        UART0_WriteString("Use numbers only\r\n");

        return;
    }

    if(intervalMs == 0U)
    {
        UART0_WriteString("Interval must be greater than 0\r\n");

        return;
    }

    Blink_Start(color, intervalMs);
		
		Configuration_SetBlink(color, intervalMs);
		(void)Configuration_Save();

    UART0_WriteString("Blink started\r\n");
}

static uint8_t Command_ParseColor(const char *colorText,
                                  uint8_t *color)
{
    if((colorText == 0) || (color == 0))
    {
        return 0U;
    }

    if(strcmp(colorText, "red") == 0)
    {
        *color = LED_RED;
    }
    else if(strcmp(colorText, "blue") == 0)
    {
        *color = LED_BLUE;
    }
    else if(strcmp(colorText, "green") == 0)
    {
        *color = LED_GREEN;
    }
    else if(strcmp(colorText, "yellow") == 0)
    {
        *color = LED_YELLOW;
    }
    else if(strcmp(colorText, "purple") == 0)
    {
        *color = LED_PURPLE;
    }
    else if(strcmp(colorText, "cyan") == 0)
    {
        *color = LED_CYAN;
    }
    else if(strcmp(colorText, "white") == 0)
    {
        *color = LED_WHITE;
    }
    else
    {
        return 0U;
    }

    return 1U;
}

static uint8_t Command_ParseNumber(const char *numberText,
                                   uint32_t *number)
{
    uint32_t result = 0U;
    uint32_t digit;

    if((numberText == 0) || (number == 0))
    {
        return 0U;
    }

    if(*numberText == '\0')
    {
        return 0U;
    }

    while(*numberText != '\0')
    {
        
        if((*numberText < '0') || (*numberText > '9'))
        {
            return 0U;
        }

        digit = (uint32_t)(*numberText - '0');

        if(result > (UINT32_MAX - digit) / 10U)
        {
            return 0U;
        }
        result = (result * 10U) + digit;

        numberText++;
    }

    *number = result;

    return 1U;
}

static void Command_PrintHelp(void)
{
    UART0_WriteString("\r\nAvailable commands:\r\n");
    UART0_WriteString("  help\r\n");
    UART0_WriteString("  led mode gpio|pwm|adc\r\n");
    UART0_WriteString("  led status\r\n");
    UART0_WriteString("  brightness 0-100\r\n");
    UART0_WriteString("  blink <color> <milliseconds>\r\n");
    UART0_WriteString("  blink stop\r\n");
    UART0_WriteString("\r\nExamples:\r\n");
    UART0_WriteString("  blink red 500\r\n");
    UART0_WriteString("  blink blue 250\r\n");
    UART0_WriteString("  blink white 1000\r\n");
}
