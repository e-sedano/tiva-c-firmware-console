#ifndef EEPROM_H
#define EEPROM_H

#include <stdint.h>


/******************************************************************************
 * EEPROM_Init
 *
 * Initializes the TM4C123 EEPROM peripheral.
 *
 * Returns:
 *   1U = success
 *   0U = initialization error
 ******************************************************************************/
uint8_t EEPROM_Init(void);


/******************************************************************************
 * EEPROM_WriteWord
 *
 * Writes one 32-bit value to EEPROM.
 ******************************************************************************/
uint8_t EEPROM_WriteWord(uint32_t block,
                         uint32_t offset,
                         uint32_t data);


/******************************************************************************
 * EEPROM_ReadWord
 *
 * Reads one 32-bit value from EEPROM.
 ******************************************************************************/
uint32_t EEPROM_ReadWord(uint32_t block,
                         uint32_t offset);


#endif