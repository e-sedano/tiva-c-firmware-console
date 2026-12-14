#include <stddef.h>
#include "event_queue.h"


void EventQueue_Init(EventQueue *eventQueue)
{
    if(eventQueue == NULL)
    {
        return;
    }

    eventQueue->readIndex = 0U;
    eventQueue->writeIndex = 0U;
    eventQueue->count = 0U;
}

uint8_t EventQueue_Post(EventQueue *eventQueue,
                        const Event *event)
{
		/*	check if the eventQUEUE and event are valid	*/
		if((eventQueue == NULL) || (event == NULL))
		{
				return 0U;
		}
		
		/*	check if queue is full	*/
		if(EventQueue_IsFull(eventQueue)){
				return 0U;
		}
		
		/*	move event to current position in writeIndex	*/
		eventQueue->buffer[eventQueue->writeIndex] = *event;
		
		/*	move writeIndex	to next position	*/
		eventQueue->writeIndex++;
		
		/*	Wrap back to index 0 after reaching the end	*/
		if(eventQueue->writeIndex >= EVENT_QUEUE_SIZE)
		{
				eventQueue->writeIndex = 0U;
		}
		
		/*	increment count	*/
		eventQueue->count++;
		
		return 1U;	
}


uint8_t EventQueue_Get(EventQueue *eventQueue,
                       Event *event)
{
		/*	check if the eventQUEUE and event are valid	*/
		if((eventQueue == NULL) || (event == NULL))
		{
				return 0U;
		}
		
		/*	check if queue is empty	*/
		if(EventQueue_IsEmpty(eventQueue)){
				return 0U;
		}
		
		/*	copy oldest event from queue to caller	*/
		*event = eventQueue->buffer[eventQueue->readIndex];
		
			/*	move readIndex forward	*/
		eventQueue->readIndex++;
		
		/*	Wrap back to index 0 after reaching the end	*/
		if(eventQueue->readIndex >= EVENT_QUEUE_SIZE)
		{
				eventQueue->readIndex = 0U;
		}
		
		/*	Decrease count	*/
		eventQueue->count--;
		
		/*	return success	*/
		return 1U;

}

uint8_t EventQueue_IsEmpty(const EventQueue *eventQueue)
{
		/*
				An invalid buffer cannot provide readable data,
				so treat it as empty.
    */
		if(eventQueue == NULL){
				return 1U;
		}
		
		/*	A count of zero means there are no unread bytes	*/
		if(eventQueue->count == 0U){
				return 1U;
		}
		return 0U;
}

uint8_t EventQueue_IsFull(const EventQueue *eventQueue)
{
		/*	an invalid queue cannot safely accept data	*/
		if(eventQueue == NULL){
				return 1U;
		}
		
		/*	queue is full when all positions are occupied	*/
		if(eventQueue->count == EVENT_QUEUE_SIZE){
				return 1U;
		}
		
		return 0U;
	
}

uint32_t EventQueue_Count(const EventQueue *eventQueue)
{
	/*	Protect against an invalid pointer	*/
	if(eventQueue == NULL)
	{
		return 0U;
	}
	
	return eventQueue->count;
}