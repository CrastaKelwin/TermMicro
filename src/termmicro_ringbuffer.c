#include "termmicro_ringbuffer.h"
#include "termmicro_types.h"

bool ring_buffer_init(ring_buffer_t *rb, uint8_t *buffer, uint32_t size)
{
    if(rb == NULL || buffer == NULL || size < 2 || ((size & (size - 1)) != 0))
    {
        return false;
    }

    rb->buffer = buffer;
    rb->head = 0;
    rb->tail = 0;
    rb->size = size;
    return true;
}

static bool ring_buffer_isempty(ring_buffer_t *rb)
{
    if(!rb)
    {
        return false;
    }

    return (rb->head == rb->tail);
}

static bool ring_buffer_isfull(ring_buffer_t *rb)
{
    if(!rb)
    {
        return true;
    }

    return (((rb->head + 1) & (rb->size - 1)) == rb->tail);
}

bool ring_buffer_push(ring_buffer_t *rb, uint8_t data)
{
    if(!rb || ring_buffer_isfull(rb))
        return false;

    rb->buffer[rb->head] = data;
    
    rb->head = (rb->head + 1) & (rb->size - 1);

    return true;
}

bool ring_buffer_pop(ring_buffer_t *rb, uint8_t *byte)
{
    if(!rb || !byte)
    {
        return false;
    }

    if(ring_buffer_isempty(rb))
        return false;

    *byte = rb->buffer[rb->tail];
    rb->tail = ((rb->tail + 1) & (rb->size - 1));
    
    return true;
}