/**
 * @File Name: spatsvr_core.h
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
#ifndef __SIMPLE_ATSVR_CORE_H__
#define __SIMPLE_ATSVR_CORE_H__

#include <stdlib.h>
#include <string.h>
#include "spatsvr_port.h"


#define AT_CMD_NAME_LEN             15
#define AT_SERVER_RECV_BUFF_LEN     127
#define AT_SERVER_MAX_ARGS_NUM      8

#define AT_CMD_CHAR_0               '0'
#define AT_CMD_CHAR_9               '9'
#define AT_CMD_CHAR_QUESTION        '?'
#define AT_CMD_CHAR_EQUAL           '='
#define AT_CMD_CHAR_CR              '\r'
#define AT_CMD_CHAR_LF              '\n'
#define AT_CMD_PARAM_DELIMITER      ","
#define AT_CMD_PARAM_IGNORE         " =,"


typedef enum
{
    AT_RESULT_OK = 0,                 
    AT_RESULT_ERR = 1,              
    AT_RESULT_NULL ,               
    AT_RESULT_CMD_ERR ,       
    AT_RESULT_PARSE_ERR ,       
    AT_RESULT_EXEC_ERR,
} at_result_t;

typedef struct
{
    char name[AT_CMD_NAME_LEN + 1];
    int args_num;
    at_result_t (*test)(void);
    at_result_t (*query)(void);
    at_result_t (*setup)(int argc, char *argv[]);
    at_result_t (*exec)(void);
} at_cmd_t;

typedef struct
{
    uint16_t echo_mode;
    uint32_t recv_len;
    uint32_t cmd_num;
    at_cmd_t **cmd_list;
    char buffer[AT_SERVER_RECV_BUFF_LEN + 1];
} at_server_t;

#define DEFINE_AT_CMD(_name_, _cmd_, _args_num_, _test_, _query_, _setup_, _exec_) \
    const at_cmd_t _name_ =                                                        \
        {                                                                          \
            .name = _cmd_,                                                         \
            .args_num = _args_num_,                                                \
            .test = _test_,                                                        \
            .query = _query_,                                                      \
            .setup = _setup_,                                                      \
            .exec = _exec_,                                                        \
    };


at_result_t spatsvr_get_cmd_name(const char *cmd_buffer, char *cmd_name);
at_cmd_t *spatsvr_match_cmd(at_server_t *server, char *cmd);
at_result_t spatsvr_handle_cmd(at_cmd_t *cmd, char *cmd_args);
void spatsvr_print_result(at_result_t result);


#endif

