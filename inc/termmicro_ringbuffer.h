#ifndef __TERMMICRO_RINGBUFFER_H__
#define __TERMMICRO_RINGBUFFER_H__

#include <stdint.h>

typedef struct _ring_buffer_t
{
    uint8_t *buffer;
    uint32_t head;
    uint32_t tail;
    uint32_t size;
    uint32_t count;

} ring_buffer_t;

#endif

