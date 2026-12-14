#include "tm4c123gh6pm.h"
#include "timer.h"
#include "clock.h"


static volatile unsigned long milliseconds = 0;

/*
		Purpose: Configues SysTick to interrupt the CPU every 1 ms
		Clock Assumption: The System clock is running at 80MHz

*/


void Timer_Init(void){
		
		NVIC_ST_CTRL_R = 0;			//Disable SysTick while configuring it
	
		milliseconds = 0;				// Reser our software time counter whenver the timer is initialized

		NVIC_ST_RELOAD_R = (Clock_GetFrequency() / 1000U) - 1U;			// 1 ms at 16 Mhz
	
		/*
			Clear the current SysTick counter 
			Writing any value resets its current count
		*/
	
		NVIC_ST_CURRENT_R = 0;
	
		/*
			Enable SysTick using:
	
			Bit 0 = 1: Enable SysTick
			Bit 1 = 1: Enable SysTick interrupt
			Bit 2 = 1; Use the system clock
			
			Binary: 0000 0111
			Hex: 0x07;
		*/
		
		NVIC_ST_CTRL_R = 0x07;
	
		
}


/******************************************************************************
 * Function: Timer_GetMilliseconds
 *
 * Purpose:
 *   Allows other modules to read the current time without directly accessing
 *   the private milliseconds variable.
 */

unsigned long Timer_GetMilliseconds(void){
		return milliseconds;

}

/******************************************************************************
 * Function: SysTick_Handler
 *
 * Purpose:
 *   Runs automatically every millisecond when SysTick reaches zero.
 *
 * Important:
 *   We never call this function ourselves. The processor calls it because
 *   SysTick generated an interrupt.
 ******************************************************************************/

void SysTick_Handler(void){
		milliseconds++;		//one more millisecond has passed

}