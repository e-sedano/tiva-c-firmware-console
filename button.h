#ifndef BUTTON_H
#define BUTTON_H

#define BUTTON_SW1 0x10   // PF4
#define BUTTON_SW2 0x01		// PF0

void Button_Init(void);
unsigned char Button_IsPressed(unsigned char button);

void Button_Update(void);

#endif