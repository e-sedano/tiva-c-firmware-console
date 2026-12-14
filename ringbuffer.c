/******************************************************************************
 * File: ring_buffer.c
 *
 * Description:
 * Implements a reusable ring buffer for storing bytes.
 ******************************************************************************/
 
 #include "ringbuffer.h"
 
 /******************************************************************************
 * Function: RingBuffer_Init
 *
 * Purpose:
 * places a ring buffer into a known empty state.
 ******************************************************************************/
 
 void RingBuffer_Init(RingBuffer *ringBuffer)
{
	/*	protect against an invalid pointer	*/
	if(ringBuffer == 0){
	
			return;
	}
	
	/*
   * No data has been written yet.
   */
  ringBuffer->readIndex = 0U;
	
	/*	the next write will occur at the beginning	*/
	ringBuffer->writeIndex = 0U;
	
	/*	The buffer currently contains zero bytes	*/
	ringBuffer->count = 0U;
}

/******************************************************************************
 * Function: RingBuffer_IsEmpty
 *
 * Purpose:
 *   Checks whether the ring buffer contains any unread bytes.
 *
 * Returns:
 *   1U if the buffer is empty or the pointer is invalid.
 *   0U if at least one byte is stored.
 ******************************************************************************/

uint8_t RingBuffer_IsEmpty(const RingBuffer *ringBuffer)
{
	/*
     * An invalid buffer cannot provide readable data,
     * so treat it as empty.
     */
	if(ringBuffer == 0){
			return 1U;
	}
	
	/*	A count of zero means there are no unread bytes	*/
	if(ringBuffer->count == 0U){
			return 1U;
	}
	
	return 0U;
}

uint8_t RingBuffer_IsFull(const RingBuffer *ringBuffer)
{
		/*	an invalid buffer cannot safely accept data	*/
		if(ringBuffer == 0){
			return 1U;
		}
		
		
		/*	the buffer is full when every array position contains	*/
		if(ringBuffer->count == RING_BUFFER_SIZE){
			return 1U;
		}
		
		return 0U;
		
}

uint8_t RingBuffer_Push(RingBuffer *ringBuffer,uint8_t data)
{
		
		/*	check if the pointer is valid	*/
		if(ringBuffer == 0){
			return 0U;
		}
		
		/*	check if the buffer is full	*/
		if(RingBuffer_IsFull(ringBuffer) != 0U){
			return 0U;
		}
		
		/*	Store the new byte at the current position	*/
		ringBuffer->buffer[ringBuffer->writeIndex] = data;
		
		/*	Move to the next position	*/
		ringBuffer->writeIndex++;
		
		/*	Wrap back to index 0 after reaching the end	*/
		if(ringBuffer->writeIndex >= RING_BUFFER_SIZE)
		{
				ringBuffer->writeIndex = 0U;
		}
		
		/*	one more unread byte is now stored	*/
		ringBuffer->count++;
		
		/*	byte was stored successfully	*/
		return 1U;
}

uint8_t RingBuffer_Pop(RingBuffer *ringBuffer, uint8_t *data)
{
		/*	check if pointer is valid	*/
		if((ringBuffer == 0) || (data == 0))
		{
			return 0U;
		}
		/*	check if buffer is empty	*/
		if(RingBuffer_IsEmpty(ringBuffer) != 0U){
			return 0U;
		}
				
		/*	Return the oldest unread byte	*/
		*data = ringBuffer->buffer[ringBuffer->readIndex];
		
		/*	advanced the read pointer	*/
		ringBuffer->readIndex++;
		
		/*	wrap around after the last element	*/
		if(ringBuffer->readIndex >= RING_BUFFER_SIZE){
			ringBuffer->readIndex = 0U;
		}
		
		/*	one fewer unread byte remains	*/
		ringBuffer->count--;
		
		return 1U;
}


uint32_t RingBuffer_Count(const RingBuffer *ringBuffer)
{
		
		/*	Protect against an invalid pointer	*/
    if(ringBuffer == 0)
    {
        return 0U;
    }

    return ringBuffer->count;

}