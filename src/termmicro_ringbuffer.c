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

ring_buffer_t ring_buffer_isempty()
{

}

ring_buffer_t ring_buffer_isfull()
{

    
}

ring_buffer_t ring_buffer_push()
{


}

ring_buffer_t ring_buffer_pop()
{
    
}