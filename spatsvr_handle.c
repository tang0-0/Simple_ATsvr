/**
 * @File Name: spatsvr_handle.c
 *
 * @brief :
 *
 * @Author : tang
 * @CreateTime : 2025-08-16
 *
 * @Change Logs:
 * Date       Author        Notes
 *
 */

#include "spatsvr_core.h"

static at_server_t g_at_server = {0};

int spatsvr_init(at_cmd_t *cmd_list[])
{
    g_at_server.cmd_num = 0;
    g_at_server.cmd_list = cmd_list;
    while (cmd_list[g_at_server.cmd_num] != NULL)
    {
        g_at_server.cmd_num++;
    }

    if (0 == g_at_server.cmd_num)
    {
        return -1;
    }

    spatsvr_printf("\r\nRDY\r\n");
    return 0;
}

void spatsvr_handle(char ch)
{
    int result;
    at_cmd_t *cur_cmd = NULL;
    char *cur_cmd_args = NULL;
    char cur_cmd_name[AT_CMD_NAME_LEN] = {0};

    if (g_at_server.recv_len < (sizeof(g_at_server.buffer) - 1))
    {
        g_at_server.buffer[g_at_server.recv_len++] = ch;
        if (AT_CMD_CHAR_LF == ch)
        {
            if (g_at_server.echo_mode)
            {
                spatsvr_printf("%c%c", AT_CMD_CHAR_CR, AT_CMD_CHAR_LF);
            }

            g_at_server.buffer[g_at_server.recv_len] = '\0';
            result = AT_RESULT_ERR;

            if (AT_RESULT_OK == spatsvr_get_cmd_name(g_at_server.buffer, cur_cmd_name))
            {
                cur_cmd = spatsvr_match_cmd(&g_at_server, cur_cmd_name);
                if (cur_cmd)
                {
                    cur_cmd_args = g_at_server.buffer + strlen(cur_cmd_name);
                    result = spatsvr_handle_cmd(cur_cmd, cur_cmd_args);
                }
            }

            spatsvr_print_result(result);
            g_at_server.recv_len = 0;
        }
        else
        {
            if (g_at_server.echo_mode)
            {
                spatsvr_printf("%c", ch);
            }
        }
    }
    else
    {
        g_at_server.recv_len = 0;
    }
}

void spatsvr_set_echo(uint32_t echo)
{
    g_at_server.echo_mode = echo;
}

uint32_t spatsvr_get_echo(void)
{
    return g_at_server.echo_mode;
}
