#ifndef EVENT_MANAGER_H
#define EVENT_MANAGER_H

#include <stdint.h>
#include "event.h"

/*	EventManager_Init: Initializes the system event queue	*/
void EventManager_Init(void);

/*	EventManager_Post: Posts one event into the system event queue	*/
uint8_t EventManager_Post(const Event *event);

/*	EventManager_Get: Retrieves the oldest Event from the system event queue	*/
uint8_t EventManager_Get(Event *event);

/*	EventManager_Count: returns the number of events currently waiting	*/
uint32_t EventManager_Count(void);


#endif