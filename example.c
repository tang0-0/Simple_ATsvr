#include <stdio.h>
#include <stdlib.h>

#include "spatsvr_handle.h"

at_result_t at_cmd_at_exec(void)
{
    return AT_RESULT_OK;
}
DEFINE_AT_CMD(at_cmd_AT, "AT", 0, NULL, NULL, NULL, at_cmd_at_exec);

at_result_t at_cmd_test_setup(int argc, char *argv[])
{
	spatsvr_printfln("param: %s %s %s", argv[0], argv[1], argv[2]);
	int num = atoi(argv[0]);
	spatsvr_printf("num: %d", num);

    return AT_RESULT_OK;
}
DEFINE_AT_CMD(at_cmd_AT_CMD, "AT+CMD", 3, NULL, NULL, at_cmd_test_setup, NULL);

static const at_cmd_t *at_cmd_list[] =
{
	&at_cmd_AT,
	&at_cmd_AT_CMD,
	NULL,
};

int main(int argc, char *argv[])
{
	int ch;

	spatsvr_init((at_cmd_t **)at_cmd_list);
	spatsvr_set_echo(0x01);
	while((ch = getchar()) != EOF)
	{
		spatsvr_handle(ch);
	}

	return 0;
}
