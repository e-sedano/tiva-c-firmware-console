#ifndef BLINK_H
#define BLINK_H

#include <stdint.h>

void Blink_Init(void);

void Blink_Start(uint8_t color, uint32_t intervalMs);

void Blink_Stop(void);

void Blink_Update(void);

uint8_t Blink_IsEnabled(void);

#endif
