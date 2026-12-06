#ifndef __TERMMICRO_TYPES_H__
#define __TERMMICRO_TYPES_H__

#include <stdint.h>

#ifndef NULL
#define NULL ((void *)0)
#endif

typedef enum {
    TERM_OK = 0,
    TERM_ERROR = -1,
    TERM_TIMEOUT = -2
    TERM_INVALID_PARAM = -3,
} term_status_t;


typedef struct _termmicro_t
{
    ring_buffer_t rbuffer;
}termmicro_t;

#endif // __TERMMICRO_TYPES_H__