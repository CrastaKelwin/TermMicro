#include "termmicro_parser.h"
#include "termmicro.h"
#include <string.h>
#include <stdio.h>

term_status_t termmicro_parse(termmicro_t *tm)
{
    uint8_t *argv[MAX_ARG];
    char arr[32] = "arg 0:";
    uint8_t argc = 0;

    tm->linear_buffer[tm->read_index] = '\0';
    print_string(tm, (const char *)tm->linear_buffer);
    char buf[64];
    sprintf(buf, "char count: %ld", tm->read_index);
    print_string(tm, buf);
    print_string(tm, "\r\nprocessing arguments\r\n");

    for (uint32_t index = 0; index < tm->read_index; index++)
    {
        if ((tm->linear_buffer[index] != ' ') &&
            (tm->linear_buffer[index] != '\r') &&
            (tm->linear_buffer[index] != '\n'))
        {
            if (index == 0 || (tm->linear_buffer[index - 1] == '\0'))
            {
                argv[argc++] = &tm->linear_buffer[index];
            }
        }
        else
        {
            tm->linear_buffer[index] = '\0';
        }
    }
    print_string(tm, "\r\nprinting arg\r\n");
    print_string(tm, arr);
    print_string(tm, "\r\nabcd\r\n");
    for (uint32_t index = 0; index < argc; index++)
    {
        arr[4] += index;
        print_string(tm, arr);
        print_string(tm, (const char *)argv[index]);

        arr[4] -= index;
    }
    print_string(tm, "\r\nprocessing done\r\n");

    cmd_list *temp = tm->list;
    while (temp != NULL)
    {
        if (strcmp(temp->cmd, (char *)argv[0]) == 0)
        {
            temp->callback(argc, (const char **)argv);
        }
        temp = temp->next;
    }

    return kTermOk;
}