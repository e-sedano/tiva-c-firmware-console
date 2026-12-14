#include "event_manager.h"
#include "event_queue.h"


/******************************************************************************
 * Private system Event Queue
 *
 * Because this variable is static, only event_manager.c can access it directly.
 * Other modules must use the EventManager functions.
 ******************************************************************************/
static EventQueue systemEventQueue;


/******************************************************************************
 * EventManager_Init
 *
 * Initializes the private system Event Queue.
 ******************************************************************************/
void EventManager_Init(void)
{
    EventQueue_Init(&systemEventQueue);
}


/******************************************************************************
 * EventManager_Post
 *
 * Posts one Event into the private system Event Queue.
 *
 * Returns:
 *   1U = success
 *   0U = failure
 ******************************************************************************/
uint8_t EventManager_Post(const Event *event)
{
    return EventQueue_Post(&systemEventQueue, event);
}


/******************************************************************************
 * EventManager_Get
 *
 * Retrieves the oldest Event from the private system Event Queue.
 *
 * Returns:
 *   1U = success
 *   0U = no Event available
 ******************************************************************************/
uint8_t EventManager_Get(Event *event)
{
    return EventQueue_Get(&systemEventQueue, event);
}


/******************************************************************************
 * EventManager_Count
 *
 * Returns the number of Events currently waiting in the system Event Queue.
 ******************************************************************************/
uint32_t EventManager_Count(void)
{
    return EventQueue_Count(&systemEventQueue);
}