#include "termmicro.h"

term_status_t termmicro_init(termmicro_t *tm, uint8_t *buffer, uint32_t buffer_size)
{
    if (tm == NULL || buffer == NULL || buffer_size == 0)
    {
        return TERM_ERROR;
    }

    
    return TERM_OK;
}