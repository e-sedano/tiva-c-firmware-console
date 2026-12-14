#ifndef EVENT_QUEUE_H
#define EVENT_QUEUE_H

#include <stdint.h>
#include "event.h"

/*
 * Maximum number of Events that can wait in the queue.
 */
#define EVENT_QUEUE_SIZE 8U


/******************************************************************************
 * EventQueue
 *
 * Stores multiple Event objects in FIFO order.
 ******************************************************************************/
typedef struct
{
    /*
     * Actual event storage.
     */
    Event buffer[EVENT_QUEUE_SIZE];

    /*
     * Points to the oldest unread event.
     */
    uint32_t readIndex;

    /*
     * Points to the next free location.
     */
    uint32_t writeIndex;

    /*
     * Number of Events currently waiting.
     */
    uint32_t count;

} EventQueue;


/******************************************************************************
 * Function: EventQueue_Init
 ******************************************************************************/
void EventQueue_Init(EventQueue *eventQueue);


/******************************************************************************
 * Function: EventQueue_Post
 *
 * Adds one Event to the queue.
 *
 * Returns:
 *   1U = success
 *   0U = failure
 ******************************************************************************/
uint8_t EventQueue_Post(EventQueue *eventQueue,
                        const Event *event);


/******************************************************************************
 * Function: EventQueue_Get
 *
 * Removes the oldest Event from the queue.
 *
 * Returns:
 *   1U = success
 *   0U = queue empty / invalid pointer
 ******************************************************************************/
uint8_t EventQueue_Get(EventQueue *eventQueue,
                       Event *event);


/******************************************************************************
 * Function: EventQueue_IsEmpty
 ******************************************************************************/
uint8_t EventQueue_IsEmpty(const EventQueue *eventQueue);


/******************************************************************************
 * Function: EventQueue_IsFull
 ******************************************************************************/
uint8_t EventQueue_IsFull(const EventQueue *eventQueue);


/******************************************************************************
 * Function: EventQueue_Count
 ******************************************************************************/
uint32_t EventQueue_Count(const EventQueue *eventQueue);

#endif