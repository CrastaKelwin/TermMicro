#ifndef __TERMMICRO_H__
#define __TERMMICRO_H__

#include "termmicro_types.h"

#ifndef STRINGIFY
#define STRINGIFY_IMPL(value) #value
#define STRINGIFY(value) STRINGIFY_IMPL(value)
#endif

#define VERSION_MAJOR 0
#define VERSION_MINOR 0
#define VERSION_PATCH 0

#define VERSION_STR STRINGIFY(VERSION_MAJOR) "." STRINGIFY(VERSION_MINOR) "." STRINGIFY(VERSION_PATCH)

typedef term_status_t (*termmicro_write_fn)(
    uint8_t *data,
    uint32_t length
);

term_status_t termmicro_init(termmicro_t *tm, uint8_t *buffer, uint32_t buffer_size, termmicro_write_fn write);

#endif // __TERMMICRO_H__