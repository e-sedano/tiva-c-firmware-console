
#ifndef I2C_H
#define I2C_H

#include <stdint.h>

void I2C_Init(void);
void I2C_Recover(void);

uint8_t I2C_Write(uint8_t address, uint8_t data);
uint8_t I2C_Read(uint8_t address, uint8_t *data);

uint8_t I2C_ReadRegister(uint8_t address,
                         uint8_t reg,
                         uint8_t *data);
												 

uint8_t I2C_WriteRegister(uint8_t address,
                          uint8_t reg,
                          uint8_t data);
													
uint8_t I2C_ReadRegisters(uint8_t address,
                         uint8_t startReg,
                         uint8_t *buffer,
												 uint8_t length);
#endif
