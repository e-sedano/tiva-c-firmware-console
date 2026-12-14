#ifndef	RING_BUFFER_H
#define RING_BUFFER_H

#include <stdint.h>


/*	MAX NUMBER OF BYTES ONE RING BUFFER CAN STORE	*/
#define RING_BUFFER_SIZE 64U


/*
 * One complete ring-buffer object.
 *
 * buffer:
 *   Stores the actual bytes.
 *
 * readIndex:
 *   Points to the oldest unread byte.
 *
 * writeIndex:
 *   Points to the next empty position.
 *
 * count:
 *   Tracks how many valid unread bytes are currently stored.
 */
 
 typedef struct
 {
		uint8_t buffer[RING_BUFFER_SIZE];
	 
		uint32_t readIndex;
		uint32_t writeIndex;
		uint32_t count;
 
 } RingBuffer;
 
 
/******************************************************************************
 * Function: RingBuffer_Init
 *
 * Purpose:
 *   Places a ring buffer into a known empty state.
 ******************************************************************************/
void RingBuffer_Init(RingBuffer *ringBuffer);
 
/******************************************************************************
 * Function: RingBuffer_Push
 *
 * Purpose:
 *   Adds one byte to the back of the ring buffer.
 *
 * Returns:
 *   1U if the byte was stored.
 *   0U if the buffer was full or the pointer was invalid.
 ******************************************************************************/ 
uint8_t RingBuffer_Push(RingBuffer *ringBuffer,uint8_t data);

/******************************************************************************
 * Function: RingBuffer_Pop
 *
 * Purpose:
 *   Removes the oldest byte and stores it at the address provided by data.
 *
 * Returns:
 *   1U if a byte was returned.
 *   0U if the buffer was empty or a pointer was invalid.
 ******************************************************************************/
 
uint8_t RingBuffer_Pop(RingBuffer *ringBuffer, uint8_t *data);

/******************************************************************************
 * Function: RingBuffer_IsEmpty
 *
 * Returns:
 *   1U if the buffer is empty.
 *   0U otherwise.
 ******************************************************************************/
 
uint8_t RingBuffer_IsEmpty(const RingBuffer *ringBuffer);

/******************************************************************************
 * Function: RingBuffer_IsFull
 *
 * Returns:
 *   1U if the buffer is full.
 *   0U otherwise.
 ******************************************************************************/
 
 uint8_t RingBuffer_IsFull(const RingBuffer *ringBuffer);
 
 /******************************************************************************
 * Function: RingBuffer_Count
 *
 * Returns:
 *   The number of unread bytes currently stored.
 ******************************************************************************/
uint32_t RingBuffer_Count(const RingBuffer *ringBuffer);

#endif