/**
 * @File Name: spatsvr_port.c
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
#include "spatsvr_port.h"

static uint8_t g_send_buff[512] = {0};

// 实现发送接口
uint32_t spatsvr_send(uint8_t *buf, uint32_t len)
{
    for(uint32_t i = 0; i < len; i++)
    {
        putchar(buf[i]);
    }
    return len;
}

static uint32_t at_vprintf(const char *format, va_list args)
{
    uint32_t len = vsnprintf((char *)g_send_buff, sizeof(g_send_buff), format, args);

    if (len == 0)
    {
        return 0;
    }

    return spatsvr_send(g_send_buff, len);
}

static uint32_t at_vprintfln(const char *format, va_list args)
{
    uint32_t len = vsnprintf((char *)g_send_buff, sizeof(g_send_buff) - 2, format, args);

    if (len == 0)
    {
        return 0;
    }

    g_send_buff[len++] = '\r';
    g_send_buff[len++] = '\n';

    return spatsvr_send(g_send_buff, len);
}

void spatsvr_printf(const char *format, ...)
{
    va_list args;

    va_start(args, format);

    at_vprintf(format, args);

    va_end(args);
}

void spatsvr_printfln(const char *format, ...)
{
    va_list args;

    va_start(args, format);

    at_vprintfln(format, args);

    va_end(args);
}
