#ifndef SPI_H
#define SPI_H

#include <stdint.h>

/*
 * Initialize the TM4C123 SSI peripheral
 * for SPI communication.
 */
void SPI_Init(void);

/*
 * Transmit one byte and return
 * the byte received simultaneously.
 */
uint8_t SPI_Transfer(uint8_t data);

/*
 * Check whether the SPI peripheral
 * is currently busy.
 */
uint8_t SPI_IsBusy(void);

#endif