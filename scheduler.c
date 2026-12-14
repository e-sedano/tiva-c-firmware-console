/*
 * File: scheduler.c
 
  Description:
  Implements a simple cooperative task scheduler.
 
  The scheduler decides WHEN registered functions should run.
 
  Individual task functions are responsible for doing their work quickly
  and returning without blocking.
*/

#include "scheduler.h"
#include "timer.h"

static SchedulerTask tasks[SCHEDULER_MAX_TASKS];

static uint8_t taskCount;

void Scheduler_Init(void)
{
		uint8_t index;
	
		/*	no tasks have been registered yet	*/
		taskCount = 0U;
	
		/*	clear every task slot	*/
		for(index = 0U; index < SCHEDULER_MAX_TASKS; index++)
		{
				/*	0 means there is currently no function assigned	*/
				tasks[index].taskFunction = 0;
			
			/*	No period has been configured	*/
				tasks[index].periodMs = 0U;
			
			/*	the task has never run	*/
				tasks[index].lastRunTimeMs = 0U;
			
			/*	prevent this slot from executing	*/
				tasks[index].enabled = 0U;
		}

}

/*	
		Function: Scheduler_AddTask	
		Purpose: Register a new task with the scheduler 

		Parameters: 
		taskFunction - function that should be executed
		periodMs 		 - how often the function should run, in milliseconds

		Returns:
		1U = task added successfully
		0U = task could not be added
*/

uint8_t Scheduler_AddTask(	
				SchedulerTaskFunction taskFunction, 
				uint32_t periodMs)
{
			if (taskFunction == 0){
					return 0U;
			}
			
			if (taskCount >= SCHEDULER_MAX_TASKS){
					return 0U;
			}
			
		/*
			 taskCount points to the next available slot.
			
			 Example:
			 taskCount = 2
			
			 tasks[0] and tasks[1] are already used,
			 so tasks[2] is the next free slot.
     */
			tasks[taskCount].taskFunction = taskFunction;
			
			/*	store how often this task should execute	*/
			tasks[taskCount].periodMs = periodMs;
			
			/*	start measuring the task period from right now	*/
			tasks[taskCount].lastRunTimeMs = Timer_GetMilliseconds();
			
			/*	the task is immediately active after registriation	*/
			tasks[taskCount].enabled = 1U;
			
			/*	one more task slot is now occupied	*/
			taskCount++;
			
			return 1U;		
}

void Scheduler_Run(void)
{	
		uint8_t index;
    uint32_t currentTime;
    uint32_t elapsedTime;
		
	 /*
     * Read the current system time once.
    */
    currentTime = Timer_GetMilliseconds();
		
	/*
     * Check every registered task.
   */
		for(index = 0U; index < taskCount; index++)
		{
				/*	skip disabled tasks	*/
				if(tasks[index].enabled == 0U){
						continue;
				}
				
				/* Calculate how long it has been since this task last executed	*/
        elapsedTime = currentTime - tasks[index].lastRunTimeMs;

				/*	is it time to run again?	*/
				
				if(elapsedTime >= tasks[index].periodMs){
						/*	save the execution time first	*/
						tasks[index].lastRunTimeMs = currentTime;
					
						/*	execute the task	*/
						tasks[index].taskFunction();
					
				}
		}
	
}