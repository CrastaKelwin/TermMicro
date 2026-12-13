#ifndef TERMMICRO_H
#define TERMMICRO_H

#include "termmicro_types.h"

#ifndef STRINGIFY
#define STRINGIFY_IMPL(value) #value
#define STRINGIFY(value) STRINGIFY_IMPL(value)
#endif

#define TERMMICRO_VERSION_MAJOR 0
#define TERMMICRO_VERSION_MINOR 0
#define TERMMICRO_VERSION_PATCH 0

#define TERMMICRO_VERSION_STR STRINGIFY(TERMMICRO_VERSION_MAJOR) "." STRINGIFY(TERMMICRO_VERSION_MINOR) "." STRINGIFY(TERMMICRO_VERSION_PATCH)

#define TERMMICRO_DEFAULT_PROMPT "cmd"

#define TERMMICRO_DEFAULT_CMD_NOT_FOUND "command not found\r\n"
#define TERMMICRO_MAX_ARG 10U

typedef struct termmicro_cmd_list
{
    const char *cmd;
    termmicro_callback_fn callback;
    struct termmicro_cmd_list *next;
} termmicro_cmd_list_t;

typedef struct
{
    termmicro_ring_buffer_t rbuffer;
    char command_buffer[512];
    uint32_t command_length;
    termmicro_write_fn write;
    term_eol_t eol_type;
    termmicro_cmd_list_t *list;
    const char *prompt;
} termmicro_t;

term_status_t termmicro_init(termmicro_t *tm, uint8_t *buffer, uint32_t buffer_size, termmicro_write_fn write);

term_status_t termmicro_set_cmd_prompt(termmicro_t *tm, const char *buffer);

term_status_t termmicro_received(termmicro_t *tm, uint8_t *buffer, uint32_t buffer_size);

term_status_t termmicro_task(termmicro_t *tm);

term_status_t termmicro_register_cmd(termmicro_t *tm, termmicro_cmd_list_t *cmd_arg, const char *cmd, termmicro_callback_fn callback);

term_status_t termmicro_unregister_cmd(termmicro_t *tm, const char *cmd);

void termmicro_print_string(termmicro_t *tm, const char *string);

#endif // TERMMICRO_H