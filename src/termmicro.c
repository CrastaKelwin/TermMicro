#include "termmicro.h"

static const char startup_msg[] = "Welcome to TermMicro version " VERSION_STR "\r\n"
                                  "Type `help` to see the supported commnds\r\n";

term_status_t termmicro_init(termmicro_t *tm, uint8_t *buffer, uint32_t buffer_size, termmicro_write_fn write)
{
    if (tm == NULL || buffer == NULL || buffer_size == 0 || write == NULL)
    {
        return kTermInvalidParam;
    }

    if(!ring_buffer_init(&tm->rbuffer, buffer, buffer_size))
    {
        return kTermInvalidParam;
    }

    write((uint8_t *)startup_msg, sizeof(startup_msg));

    return kTermOk;
}