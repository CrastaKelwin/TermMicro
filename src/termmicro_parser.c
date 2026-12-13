#include "termmicro_parser.h"
#include "termmicro.h"
#include <string.h>
#include <stdio.h>

term_status_t termmicro_parse(termmicro_t *tm)
{
    uint8_t *argv[MAX_ARG];
    uint8_t argc = 0;

    tm->linear_buffer[tm->read_index] = '\0';
    for (uint32_t index = 0; index < tm->read_index; index++)
    {
        if ((tm->linear_buffer[index] != ' ') &&
            (tm->linear_buffer[index] != '\r') &&
            (tm->linear_buffer[index] != '\n'))
        {
            if (((index == 0 && (tm->linear_buffer[index] != '\n') || (tm->linear_buffer[index - 1] == '\0'))))
            {
                argv[argc++] = &tm->linear_buffer[index];
            }
        }
        else
        {
            tm->linear_buffer[index] = '\0';
        }
    }
    cmd_list *temp = tm->list;
    bool called = false;
    while (temp != NULL)
    {
        if (strcmp(temp->cmd, (char *)argv[0]) == 0)
        {
            temp->callback(argc, (const char **)argv);
            called = true;
            break;
        }
        temp = temp->next;
    }
    if ((!called) && argc)
    {
        tm->write(argv[0], strlen(argv[0]));
        tm->write(": " DEFAULT_CMD_NOT_FOUND, strlen(DEFAULT_CMD_NOT_FOUND) + 2);
    }

    return kTermOk;
}