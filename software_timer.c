/* software_timer.c */

/* 	Description: Implements reusable, non-blocking software timers */

/*	
		Each SoftwareTimer object stores its own:
		- Running state
		- Time interval
		- Start time
		
		This module uses Timer_GetMilliseconds() to read the system time
*/


#include "software_timer.h"
#include "timer.h"

/* SoftwareTimer_Init 

		Initializes a SoftwareTimer object to a safe stopped state										*/

void SoftwareTimer_Init(SoftwareTimer *timer){
	
	/* 	Psuedocode:
			-	Set running to false
			-	Set interval to 0 
			-	Set start time to 0 
	*/
		if (timer == 0)
		{
				return;
		}
	
		timer->running = 0U;
		timer->intervalMs = 0U;
		timer->startTimeMs = 0U;
	
}

void SoftwareTimer_Start(SoftwareTimer *timer, uint32_t intervalMs){

	/* Psuedocode:
		- Timer is now running 
		- Save interval 
		- Read current system time */
	
		if (timer == 0){
				return;
		}
		/* Save the requested amount of time */
		timer->intervalMs = intervalMs;
		
		/* Remember the system time at which this timer started */
		timer->startTimeMs = Timer_GetMilliseconds();
		
		/* Mark the timer as active */
		timer->running = 1U;
	}


/* SoftwareTimer_Stop
		stops the software time

	*/
void SoftwareTimer_Stop(SoftwareTimer *timer){
	
	if (timer == 0){
			return;
	}
	
	
	/* Timer is no longer running */
	timer->running = 0U;
}


/*	SoftwareTimer_Expired
 
 * Checks whether a running timer has reached its interval.
 
 * Returns:
 * 1 - Timer expired
 * 0 - Timer has not expired or is not running
 
 * This is a one-shot timer. When it expires, it automatically stops.		*/
uint8_t SoftwareTimer_Expired(SoftwareTimer *timer){
		/* If timer isn't running
					return false			  
	
				Read current time
	
				Compute elapsed time
	
				If elapsed >= interval
				
						stop timer
						
						return true
	
				Otherwise
						return false
	
		*/
	uint32_t currentTimeMs;
	uint32_t elapsedTimeMs;
	
	if (timer == 0){
			return 0U;
	}
	
	/* A stopped timer cannot expire */
	if(timer->running == 0U){
			return 0U;
	}
	
	currentTimeMs = Timer_GetMilliseconds();
	
	/*
     * Unsigned subtraction also handles the system timer eventually
     * wrapping around from its maximum value back to zero.
   */
	
	elapsedTimeMs = currentTimeMs - timer->startTimeMs;
	
	if(elapsedTimeMs >= timer->intervalMs){
			/*This is one shot timer, so stop it after expiration*/
			timer->running = 0U;
		
			return 1U;
	
	}
	
	return 0U;
}