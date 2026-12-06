#include "termmicro.h"

static const char startup_msg[] = "TermMicro UART Test\r\n"
                                    "Type something:\r\n";

term_status_t termmicro_init(termmicro_t *tm, uint8_t *buffer, uint32_t buffer_size, termmicro_write_fn write)
{
    if (tm == NULL || buffer == NULL || buffer_size == 0 || write == NULL)
    {
        return kTermError;
    }

    write((uint8_t *)startup_msg, sizeof(startup_msg));

    return kTermOk;
}