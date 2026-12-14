#ifndef CONFIGURATION_H
#define CONFIGURATION_H

#include <stdint.h>


#define CONFIG_MAGIC    0x43464731U


typedef struct
{
    uint32_t magic;
    uint8_t blinkColor;
    uint32_t blinkIntervalMs;

} Configuration;


/*
 * Initialize configuration and load saved settings.
 */
void Configuration_Init(void);


/*
 * Restore default settings.
 */
void Configuration_SetDefaults(void);


/*
 * Save current configuration to EEPROM.
 */
uint8_t Configuration_Save(void);


/*
 * Change blink settings in RAM.
 */
void Configuration_SetBlink(uint8_t color,
                            uint32_t intervalMs);


/*
 * Read current settings.
 */
uint8_t Configuration_GetBlinkColor(void);

uint32_t Configuration_GetBlinkInterval(void);


#endif