#ifndef TERMMICRO_RINGBUFFER_H
#define TERMMICRO_RINGBUFFER_H

#include <stdint.h>
#include <stdbool.h>

typedef struct termmicro_ring_buffer
{
    uint8_t *buffer;
    uint32_t head;
    uint32_t tail;
    uint32_t size;
} termmicro_ring_buffer_t;

bool termmicro_ring_buffer_pop(termmicro_ring_buffer_t *rb, uint8_t *byte);

bool termmicro_ring_buffer_push(termmicro_ring_buffer_t *rb, uint8_t data);

bool termmicro_ring_buffer_init(termmicro_ring_buffer_t *rb, uint8_t *buffer, uint32_t size);

#endif // TERMMICRO_RINGBUFFER_H
