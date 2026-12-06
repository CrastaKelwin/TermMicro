#ifndef __TERMMICRO_RINGBUFFER_H__
#define __TERMMICRO_RINGBUFFER_H__

#include <stdint.h>
#include <stdbool.h>

typedef struct _ring_buffer_t
{
    uint8_t *buffer;
    uint32_t head;
    uint32_t tail;
    uint32_t size;
} ring_buffer_t;

bool ring_buffer_pop(ring_buffer_t *rb, uint8_t *byte);

bool ring_buffer_push(ring_buffer_t *rb, uint8_t data);

bool ring_buffer_init(ring_buffer_t *rb, uint8_t *buffer, uint32_t size);

#endif // __TERMMICRO_RINGBUFFER_H__

