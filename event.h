#ifndef EVENT_H
#define EVENT_H


/*
 * EventType
 *
 * Defines the different types of events that can occur in the system.
*/

typedef enum{
		EVENT_NONE = 0,
		EVENT_BUTTON_PRESSED,
		EVENT_BUTTON_RELEASED,
		EVENT_UART_RECEIVED,
		EVENT_TIMEOUT
} EventType;

/*
 * Event
 *
 * Represents one event in the system.
 *
 * type:
 *   Describes what happened.
 *
 * data:
 *   Contains additional information about the event.
 *
 * Examples:
 *
 *   EVENT_BUTTON_PRESSED
 *   data = 1U
 *
 *   EVENT_UART_RECEIVED
 *   data = 'A'	
*/

typedef struct{
			EventType type;
	
			uint32_t data;
}Event;

#endif