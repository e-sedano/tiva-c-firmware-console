#ifndef TIMER_H
#define TIMER_H


void Timer_Init(void);		//Configure the hardware timer to generate a 1ms interrupt
unsigned long Timer_GetMilliseconds(void);		// Returns the number of milliseconds since the board started


#endif