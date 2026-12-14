#ifndef GPIO_H
#define GPIO_H

#define GPIO_HIGH 1
#define GPIO_LOW  0

void GPIO_PortF_OutputInit(unsigned char pins);
void GPIO_PortF_InputInit(unsigned char pins);
void GPIO_PortF_Write(unsigned char pins, unsigned char value);
unsigned char GPIO_PortF_Read(unsigned char pins);

#endif