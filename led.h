#ifndef LED_H
#define LED_H

#include <stdint.h>

#define LED_OFF        0x00U
#define LED_RED        0x02U
#define LED_BLUE       0x04U
#define LED_GREEN      0x08U

#define LED_YELLOW     (LED_RED | LED_GREEN)
#define LED_PURPLE     (LED_RED | LED_BLUE)
#define LED_CYAN       (LED_GREEN | LED_BLUE)
#define LED_WHITE      (LED_RED | LED_GREEN | LED_BLUE)

void LED_Init(void);

void LED_SetColor(uint8_t color);

void LED_OffAll(void);

#endif
