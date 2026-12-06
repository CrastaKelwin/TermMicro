#include "termmicro_parser.h"

term_status_t termmicro_parse(termmicro_t *tm)
{
    uint8_t *argv[MAX_ARG];
    uint8_t argc = 0;
    for(uint32_t index = 0; index < tm->read_index;index++)
    {
        if(tm->linear_buffer[index] != ' ')
        {
            if(index == 0 || (tm->linear_buffer[index - 1]!=' '))
            {
                argv[argc++] = &tm->linear_buffer[index];
            }
        }
        else
        {
            tm->linear_buffer[index] = 0;
        }
    }


}