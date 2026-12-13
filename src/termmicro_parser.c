#include "termmicro_parser.h"
#include "termmicro.h"
#include <string.h>
#include <stdio.h>

term_status_t termmicro_parse(termmicro_t *tm)
{
    if (tm == NULL)
    {
        return kTermInvalidParam;
    }

    if (tm->read_index >= sizeof(tm->linear_buffer))
    {
        return kTermBufferOverflow;
    }

    const char *argv[MAX_ARG];
    uint8_t argc = 0;
    bool too_many_args = false;

    tm->linear_buffer[tm->read_index] = '\0';
    for (uint32_t index = 0; index < tm->read_index; index++)
    {
        if ((tm->linear_buffer[index] != ' ') &&
            (tm->linear_buffer[index] != '\r') &&
            (tm->linear_buffer[index] != '\n'))
        {
            if (index == 0 || tm->linear_buffer[index - 1] == '\0')
            {
                if (argc < MAX_ARG)
                {
                    argv[argc++] = (char *)&tm->linear_buffer[index];
                }
                else
                {
                    too_many_args = true;
                    break;
                }
            }
        }
        else
        {
            tm->linear_buffer[index] = '\0';
        }
    }

    if (too_many_args)
    {
        print_string(tm, "too many arguments\r\n");
        return kTermError;
    }

    cmd_list *temp = tm->list;
    bool called = false;
    if (argc)
    {
        while (temp != NULL)
        {
            if (strcmp(temp->cmd, (char *)argv[0]) == 0)
            {
                term_status_t status = temp->callback(argc, (const char **)argv);
                called = true;

                if (status != kTermOk)
                {
                    print_string(tm, "command failed\r\n");
                    return status;
                }
                break;
            }
            temp = temp->next;
        }
    }

    if ((!called) && argc)
    {
        print_string(tm, argv[0]);
        print_string(tm, ": " DEFAULT_CMD_NOT_FOUND);
    }

    return kTermOk;
}