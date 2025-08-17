/**
 * @File Name: spatsvr_core.c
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


static char *_strpbrk(char *s, const char *delim)
{
    uint8_t flag = 0;
    for (uint16_t i = 0; s[i]; i++)
    {
        for (uint16_t j = 0; delim[j]; j++)
        {
            if (0 == flag)
            {
                if (s[i] == '\"')
                {
                    for (uint16_t k = i; s[k]; k++)
                    {
                        s[k] = s[k + 1];
                    }
                    flag = 1;
                    continue;
                }
            }

            if (flag)
            {
                if (s[i] == '\"')
                {
                    for (uint16_t k = i; s[k]; k++)
                    {
                        s[k] = s[k + 1];
                    }
                    flag = 0;
                }
                else
                {
                    continue;
                }
            }

            if (s[i] == delim[j])
            {
                return &s[i];
            }
        }
    }
    return NULL;
}

static char *_strtok(char *s, const char *delim, char **save_ptr)
{
    char *token;

    if (s == NULL)
    {
        s = *save_ptr;
    }

    s += strspn(s, AT_CMD_PARAM_IGNORE); 
                           
    if (*s == '\0')
    {
        return NULL;
    }
        
    token = s;
    s = _strpbrk(token, delim); 
    if (s == NULL)
    {
        *save_ptr = strchr(token, AT_CMD_CHAR_LF);
        if (*(*save_ptr - 1) == AT_CMD_CHAR_CR)
        {
            *(*save_ptr - 1) = '\0';
        }
        **save_ptr = '\0'; 
    }
    else
    {
        *s = '\0';
        *save_ptr = s + 1;
    }
    return token;
}

static int _prase_args(char *msg, char *get[])
{
    int i, ret;
    char *ptr = NULL, *sp = NULL;

    ptr = _strtok(msg, AT_CMD_PARAM_DELIMITER, &sp);
    for (i = 0; ptr != NULL && i < AT_SERVER_MAX_ARGS_NUM; i++)
    {
        get[i] = ptr;
        ptr = _strtok(NULL, AT_CMD_PARAM_DELIMITER, &sp);
    }

    ret = i;
    return ret;
}

at_result_t spatsvr_get_cmd_name(const char *cmd_buffer, char *cmd_name)
{
    uint32_t cmd_name_len = 0, i = 0;
    uint32_t buffer_len = strlen(cmd_buffer);

    for (i = 0; i < buffer_len && i < AT_CMD_NAME_LEN; i++)
    {
        if (*(cmd_buffer + i) == AT_CMD_CHAR_QUESTION || *(cmd_buffer + i) == AT_CMD_CHAR_EQUAL || *(cmd_buffer + i) == AT_CMD_CHAR_CR || *(cmd_buffer + i) == AT_CMD_CHAR_LF || (*(cmd_buffer + i) >= AT_CMD_CHAR_0 && *(cmd_buffer + i) <= AT_CMD_CHAR_9))
        {
            cmd_name_len = i;
            memcpy(cmd_name, cmd_buffer, cmd_name_len);
            *(cmd_name + cmd_name_len) = '\0';

            return AT_RESULT_OK;
        }
    }

    return AT_RESULT_ERR;
}

at_cmd_t *spatsvr_match_cmd(at_server_t *server, char *cmd)
{
    for (uint32_t i = 0; i < server->cmd_num; i++)
    {
        if (!strncmp(cmd, server->cmd_list[i]->name, AT_CMD_NAME_LEN))
        {
            return server->cmd_list[i];
        }
    }

    return NULL;
}

at_result_t spatsvr_handle_cmd(at_cmd_t *cmd, char *cmd_args)
{
    // AT+CMD=?
    if ((cmd_args[0] == AT_CMD_CHAR_EQUAL) && (cmd_args[1] == AT_CMD_CHAR_QUESTION) && (cmd_args[2] == AT_CMD_CHAR_CR))
    {
        if (cmd->test == NULL)
        {
            return AT_RESULT_CMD_ERR;
        }

        return cmd->test();
    }
    // AT+CMD?
    else if ((cmd_args[0] == AT_CMD_CHAR_QUESTION) && (cmd_args[1] == AT_CMD_CHAR_CR))
    {
        if (cmd->query == NULL)
        {
            return AT_RESULT_CMD_ERR;
        }
        return cmd->query();
    }
    // AT+CMD=1,2
    else if ((cmd_args[0] == AT_CMD_CHAR_EQUAL) || ((cmd_args[0] >= AT_CMD_CHAR_0) && (cmd_args[0] <= AT_CMD_CHAR_9) && (cmd_args[1] == AT_CMD_CHAR_CR)))
    {
        char *argv[AT_SERVER_MAX_ARGS_NUM] = {0};
        int argc = 0;

        if (cmd->setup == NULL)
        {
            return AT_RESULT_CMD_ERR;
        }

        argc = _prase_args(cmd_args, argv);
        if ((cmd->args_num != 0)  && (argc < cmd->args_num))
        {
            return AT_RESULT_PARSE_ERR;
        }

        return cmd->setup(argc, argv);
    }
    // AT+CMD
    else if (cmd_args[0] == AT_CMD_CHAR_CR || cmd_args[0] == AT_CMD_CHAR_LF)
    {
        if (cmd->exec == NULL)
        {
            return AT_RESULT_CMD_ERR;
        }

        return cmd->exec();
    }

    return AT_RESULT_ERR;
}

void spatsvr_print_result(at_result_t result)
{
    switch (result)
    {
    case AT_RESULT_OK:
        spatsvr_printf("\r\n");
        spatsvr_printfln("OK");
        break;

    case AT_RESULT_ERR:
        spatsvr_printf("\r\n");
        spatsvr_printfln("ERROR");
        break;

    case AT_RESULT_NULL:
        break;

    case AT_RESULT_CMD_ERR:
        spatsvr_printfln("ERR CMD MATCH!");
        spatsvr_print_result(AT_RESULT_ERR);
        break;

    case AT_RESULT_PARSE_ERR:
        spatsvr_printfln("ERR CMD PARSE!");
        spatsvr_print_result(AT_RESULT_ERR);
        break;

    case AT_RESULT_EXEC_ERR:
        spatsvr_printfln("ERR CMD EXECUTE!");
        spatsvr_print_result(AT_RESULT_ERR);
        break;

    default:
        break;
    }
}

