#ifndef __TERMMICRO_H__
#define __TERMMICRO_H__

#include "termmicro_types.h"

#ifndef STRINGIFY
#define STRINGIFY_IMPL(value) #value
#define STRINGIFY(value) STRINGIFY_IMPL(value)
#endif

#define VERSION_MAJOR 0
#define VERSION_MINOR 0
#define VERSION_PATCH 0

#define VERSION_STR STRINGIFY(VERSION_MAJOR) "." STRINGIFY(VERSION_MINOR) "." STRINGIFY(VERSION_PATCH)

#define DEFAULT_PROMPT "cmd"

#define DEFAULT_CMD_NOT_FOUND "command not found\r\n"
#define MAX_ARG 10U

typedef struct _cmd_list
{
    const char *cmd;
    termmicro_callback_fn callback;
    struct _cmd_list *next;
} cmd_list;

typedef struct
{
    ring_buffer_t rbuffer;
    uint8_t linear_buffer[512];
    uint32_t read_index;
    termmicro_write_fn write;
    term_EOL_t eol_type;
    cmd_list *list;
    const char *prompt;
} termmicro_t;

term_status_t termmicro_init(termmicro_t *tm, uint8_t *buffer, uint32_t buffer_size, termmicro_write_fn write);

term_status_t termmicro_set_cmd_prompt(termmicro_t *tm, const char *buffer);

term_status_t termmicro_received(termmicro_t *tm, uint8_t *buffer, uint32_t buffer_size);

term_status_t termmicro_task(termmicro_t *tm);

term_status_t termmicro_register_cmd(termmicro_t *tm, cmd_list *cmd_arg, const char *cmd, termmicro_callback_fn callback);

term_status_t termmicro_unregister_cmd(termmicro_t *tm, const char *cmd);

void print_string(termmicro_t *tm, const char *string);

#endif // __TERMMICRO_H__