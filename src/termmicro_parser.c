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

    if (tm->command_length >= sizeof(tm->command_buffer))
    {
        return kTermBufferOverflow;
    }

    const char *argv[TERMMICRO_MAX_ARG];
    uint8_t argc = 0;
    bool too_many_args = false;

    tm->command_buffer[tm->command_length] = '\0';
    for (uint32_t index = 0; index < tm->command_length; index++)
    {
        if ((tm->command_buffer[index] != ' ') &&
            (tm->command_buffer[index] != '\r') &&
            (tm->command_buffer[index] != '\n'))
        {
            if (index == 0 || tm->command_buffer[index - 1] == '\0')
            {
                if (argc < TERMMICRO_MAX_ARG)
                {
                    argv[argc++] = &tm->command_buffer[index];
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
            tm->command_buffer[index] = '\0';
        }
    }

    if (too_many_args)
    {
        termmicro_print_string(tm, "too many arguments\r\n");
        return kTermError;
    }

    termmicro_cmd_list_t *temp = tm->list;
    bool called = false;
    if (argc)
    {
        while (temp != NULL)
        {
            if (strcmp(temp->cmd, (char *)argv[0]) == 0)
            {
                term_status_t status = temp->callback(argc, argv);
                called = true;

                if (status != kTermOk)
                {
                    termmicro_print_string(tm, "command failed\r\n");
                    return status;
                }
                break;
            }
            temp = temp->next;
        }
    }

    if ((!called) && argc)
    {
        termmicro_print_string(tm, argv[0]);
        termmicro_print_string(tm, ": " TERMMICRO_DEFAULT_CMD_NOT_FOUND);
    }

    return kTermOk;
}