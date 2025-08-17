/**
 * @File Name: spatsvr_handle.h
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
#ifndef __SIMPLE_ATSVR_HANDLE_H__
#define __SIMPLE_ATSVR_HANDLE_H__


#include "spatsvr_core.h"


int spatsvr_init(at_cmd_t *cmd_list[]);
void spatsvr_handle(char ch);
void spatsvr_set_echo(uint32_t echo);
uint32_t spatsvr_get_echo(void);


#endif
