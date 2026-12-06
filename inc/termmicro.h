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

typedef struct _termmicro_t
{
    ring_buffer_t rbuffer;
    uint8_t linear_buffer[512];
    uint32_t read_index;
    termmicro_write_fn write;
}termmicro_t;

term_status_t termmicro_init(termmicro_t *tm, uint8_t *buffer, uint32_t buffer_size, termmicro_write_fn write);

term_status_t termmicro_received(termmicro_t *tm, uint8_t *buffer, uint32_t buffer_size);

term_status_t termmicro_process(termmicro_t *tm);

#endif // __TERMMICRO_H__