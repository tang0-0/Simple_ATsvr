/**
 * @File Name: spatsvr_port.h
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
#ifndef __SIMPLE_ATSVR_PORT_H__
#define __SIMPLE_ATSVR_PORT_H__


#include <stdint.h>
#include <stdio.h>
#include <stdarg.h>


uint32_t spatsvr_send(uint8_t *buf, uint32_t len);
void spatsvr_printf(const char *format, ...);
void spatsvr_printfln(const char *format, ...);


#endif

