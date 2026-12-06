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
    kTermBufferOverflow = -4
} term_status_t;

typedef enum {
    kTermEOLNewLine = 0,
    kTermEOLCarriageReturn = 1,
    kTermEOLCarriageReturnNewLine = 2,
} term_EOL_t;

typedef term_status_t (*termmicro_write_fn)(
    uint8_t *data,
    uint32_t length
);

typedef term_status_t (*termmicro_callback_fn)(
    int argc,
    const char **argv
);

#endif // __TERMMICRO_TYPES_H__