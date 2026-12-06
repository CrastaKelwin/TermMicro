#ifndef __TERMMICRO_H__
#define __TERMMICRO_H__

#include "termmicro_types.h"

typedef term_status_t (*termmicro_write_fn)(
    uint8_t *data,
    uint32_t length
);

term_status_t termmicro_init(termmicro_t *tm, uint8_t *buffer, uint32_t buffer_size, termmicro_write_fn write);

#endif // __TERMMICRO_H__