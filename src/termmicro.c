
#include <stdio.h>
#include <string.h>
#include "termmicro.h"
#include "termmicro_parser.h"

static const char *eol[] = {"\n", "\r", "\r\n"};
static const char startup_msg[] = "Welcome to TermMicro version " TERMMICRO_VERSION_STR;

static void termmicro_print_eol(termmicro_t *tm)
{
    for (uint8_t i = 0; eol[tm->eol_type][i] != 0; i++)
    {
        tm->write((uint8_t *)&eol[tm->eol_type][i], 1);
    }
}

term_status_t termmicro_set_cmd_prompt(termmicro_t *tm, const char *buffer)
{
    if (!tm || !buffer)
    {
        return kTermInvalidParam;
    }

    tm->prompt = buffer;
    return kTermOk;
}

void termmicro_write_prompt(termmicro_t *tm)
{
    tm->write((uint8_t *)tm->prompt, strlen(tm->prompt));
    tm->write((uint8_t *)">", 1);
}

term_status_t termmicro_init(termmicro_t *tm, uint8_t *buffer, uint32_t buffer_size, termmicro_write_fn write)
{
    if (tm == NULL || buffer == NULL || buffer_size == 0 || write == NULL)
    {
        return kTermInvalidParam;
    }

    if (!termmicro_ring_buffer_init(&tm->rbuffer, buffer, buffer_size))
    {
        return kTermInvalidParam;
    }

    tm->command_length = 0;
    tm->write = write;
    tm->eol_type = kTermEOLCarriageReturnNewLine;
    tm->list = NULL;
    tm->prompt = TERMMICRO_DEFAULT_PROMPT;

    termmicro_print_eol(tm);
    tm->write((uint8_t *)startup_msg, strlen(startup_msg));
    termmicro_print_eol(tm);
    termmicro_write_prompt(tm);
    return kTermOk;
}

term_status_t termmicro_received(termmicro_t *tm, uint8_t *buffer, uint32_t buffer_size)
{
    if (!tm || !buffer || (buffer_size == 0))
    {
        return kTermInvalidParam;
    }

    for (uint32_t i = 0; i < buffer_size; i++)
    {
        if (!termmicro_ring_buffer_push(&tm->rbuffer, buffer[i]))
        {
            return kTermBufferOverflow;
        }
    }

    return kTermOk;
}

term_status_t termmicro_task(termmicro_t *tm)
{
    if (!tm)
    {
        return kTermInvalidParam;
    }

    while (termmicro_ring_buffer_pop(&tm->rbuffer, (uint8_t *)&tm->command_buffer[tm->command_length]))
    {
        if ((tm->command_length + 1) == sizeof(tm->command_buffer))
        {
            tm->write((uint8_t *)"Error:Input too long", sizeof("Error:Input too long"));
            termmicro_print_eol(tm);
            tm->command_length = 0;
            break;
        }

        char ch = tm->command_buffer[tm->command_length];

        /* a-z, A-Z, 0-9, /r, /n,  ._-=/,:*/
        if (((ch >= 'a') && (ch <= 'z')) ||
            ((ch >= 'A') && (ch <= 'Z')) ||
            ((ch >= '0') && (ch <= '9')) ||
            (ch == '\r') || (ch == '\n') ||
            (ch == ' ') || (ch == '.') || (ch == '_') || (ch == '-') ||
            (ch == '=') || (ch == '/') || (ch == ',') || (ch == ':'))
        {
            tm->command_length++;
            tm->write((uint8_t *)&ch, 1);
            if (tm->command_length)
            {
                if (tm->command_buffer[tm->command_length - 1] == '\n' || tm->command_buffer[tm->command_length - 1] == '\r')
                {
                    termmicro_print_string(tm, "\r\n"); /* force to new line*/
                    termmicro_parse(tm);
                    tm->command_length = 0;
                    termmicro_write_prompt(tm);
                }
            }
        }
        else if (ch == '\b' || ch == 0x7f)
        {
            if (tm->command_length)
            {
                tm->command_length--;
                tm->write((uint8_t *)&ch, 1);
            }
        }
    }

    return kTermOk;
}

term_status_t termmicro_register_cmd(termmicro_t *tm, termmicro_cmd_list_t *cmd_arg, const char *cmd, termmicro_callback_fn callback)
{
    if (!tm || !callback || !cmd || !cmd_arg)
    {
        return kTermInvalidParam;
    }

    cmd_arg->callback = callback;
    cmd_arg->cmd = cmd;
    cmd_arg->next = NULL;

    if (tm->list == NULL)
    {
        tm->list = cmd_arg;
    }
    else
    {
        termmicro_cmd_list_t *temp = tm->list;
        while (temp->next != NULL)
        {
            temp = temp->next;
        }
        temp->next = cmd_arg;
    }

    return kTermOk;
}

term_status_t termmicro_unregister_cmd(termmicro_t *tm, const char *cmd)
{
    termmicro_cmd_list_t *temp = tm->list, *prev = NULL;
    while (temp != NULL)
    {
        if (strcmp(temp->cmd, cmd) == 0)
        {
            if (prev)
            {
                prev->next = temp->next;
            }
            else if (tm->list->next != NULL)
            {
                tm->list = tm->list->next;
            }
            else
            {
                tm->list = NULL;
            }
            break;
        }
        prev = temp;
        temp = temp->next;
    }

    return kTermOk;
}

void termmicro_print_string(termmicro_t *tm, const char *string)
{
    while (*string != '\0')
    {
        tm->write((uint8_t *)string, 1);
        string++;
    }
}