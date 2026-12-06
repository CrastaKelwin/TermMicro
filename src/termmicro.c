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

    tm->read_index = 0;
    tm->write = write;

    tm->write((uint8_t *)startup_msg, sizeof(startup_msg));

    return kTermOk;
}

term_status_t termmicro_received(termmicro_t *tm, uint8_t *buffer, uint32_t buffer_size)
{
    if(!tm || !buffer || (buffer_size == 0))
    {
        return kTermInvalidParam;
    }

    for (uint32_t i = 0; i < buffer_size; i++)
    {
        if(!ring_buffer_push(&tm->rbuffer, buffer[i]))
        {
            return kTermBufferOverflow;
        }
    }

    return kTermOk;
}

term_status_t termmicro_process(termmicro_t *tm)
{
    if(!tm)
    {
        return kTermInvalidParam;
    }

    while(ring_buffer_pop(&tm->rbuffer,&tm->linear_buffer[tm->read_index]))
    {
        tm->write(&tm->linear_buffer[tm->read_index],1);

        if(tm->linear_buffer[tm->read_index] == '\n' || tm->linear_buffer[tm->read_index] == '\r')
        {
            tm->write((uint8_t *)"\ncmd received\n",14);
        }

        tm->read_index++;
    }

    return kTermOk;
}