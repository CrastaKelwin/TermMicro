#ifndef __TERMMICRO_TYPES_H__
#define __TERMMICRO_TYPES_H__

#include <stdint.h>

#include "termmicro_ringbuffer.h"

#ifndef NULL
#define NULL ((void *)0)
#endif

typedef enum {
    kTermOk = 0,
    kTermError = -1,
    kTermTimeout = -2,
    kTermInvalidParam = -3,
} term_status_t;


typedef struct _termmicro_t
{
    ring_buffer_t rbuffer;
}termmicro_t;

#endif // __TERMMICRO_TYPES_H__