#ifndef SCHEDULER_H
#define SCHEDULER_H

#include <stdint.h>


/*
 * Maximum number of tasks our scheduler can manage.
 *
 * Fixed-size storage keeps the scheduler predictable and avoids
 * dynamic memory allocation.
 */
#define SCHEDULER_MAX_TASKS 8U


/*
 * Function pointer type for a scheduler task.
 *
 * Every scheduled function must:
 *
 *     return void
 *     accept no parameters
 *
 * Examples:
 *
 *     UART0_Update
 *     CLI_Update
 *     Blink_Update
 */
 
 typedef void (*SchedulerTaskFunction)(void);



 /*		describes one schedule task	*/
 typedef struct
 {
	 
		/*	address of the function that should execute	*/
		SchedulerTaskFunction taskFunction;
	 
		/*	how often the task should execute	*/
		uint32_t periodMs;
	 
		/*	System time when the task last executed	*/
		uint32_t lastRunTimeMs;
	 
		/*	1U = task enabled; 0U = task disable	*/
		uint32_t enabled;
 
 
 } SchedulerTask;
 
 /*
		Function: Scheduler_Init
 
		Purpose:
    Initializes the scheduler into an empty state.
 */
 
void Scheduler_Init(void);
 
 /*	Function: Scheduler_AddTask
		Purpose: registers a function with the scheduler
 
		Parameters:
			*		taskFunction - Function the scheduler should execute
			*		periodMs		 - How often the function should execute
 
		Returns:
			* 1U = task successfully added
			* 0U = task failed to add
 */
uint8_t Scheduler_AddTask(SchedulerTaskFunction taskFunction, uint32_t periodMs);

/*	Function: Scheduler_Run	
		Purpose: checks every registered task and executes tasks whose period has elapsed

		Important:
			*		this function must never block

*/

void Scheduler_Run(void);

#endif