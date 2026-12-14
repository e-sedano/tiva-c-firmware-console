#ifndef SOFTWARE_TIMER_H
#define SOFTWARE_TIMER_H

#include <stdint.h>

typedef struct{
		uint8_t running;
	
		uint32_t intervalMs;
	
		uint32_t startTimeMs;
	
}	SoftwareTimer;

void SoftwareTimer_Init(SoftwareTimer *timer);

void SoftwareTimer_Start(SoftwareTimer *timer, uint32_t intervalMs);

void SoftwareTimer_Stop(SoftwareTimer *timer);

uint8_t SoftwareTimer_Expired(SoftwareTimer *timer);


#endif