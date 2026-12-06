#include "termmicro_ringbuffer.h"
#include "termmicro_types.h"

term_status_t ring_buffer_init(ring_buffer_t *rb, uint8_t *buffer, uint32_t size)
{
    if(rb == NULL || buffer == NULL || size < 2)
        return kTermInvalidParam;
    
    rb->buffer = buffer;
    rb->head = 0;
    rb->tail = 0;
    rb->size = size;
    return kTermOk;
}

term_status_t ring_buffer_isempty(ring_buffer_t *rb)
{
    if(rb == NULL)
    {}
}

term_status_t ring_buffer_isfull(ring_buffer_t *rb)
{

    
}

term_status_t ring_buffer_push(ring_buffer_t *rb, uint8_t data)
{

    if(ring_buffer_isfull(rb))
        return kTermError;

    rb->buffer[rb->head++] = data;
    
    if(rb->head >= rb->size)
        rb->head = 0U;

    rb->count++;
}

term_status_t ring_buffer_pop(ring_buffer_t *rb, uint8_t *byte)
{
    if(ring_buffer_isempty(rb))
        return kTermError;

    *byte = rb->buffer[rb->tail++];

    if(rb->tail >= rb->size)
        rb->tail = 0U;
    
    rb->count--;

    
}