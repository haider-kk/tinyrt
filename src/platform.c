#include <stddef.h>
#include <stdio.h>
#include "platform.h"

static uint32_t s_now_ms = 0U;

void plat_init(void)
{
    s_now_ms = 0U;
}

uint32_t plat_now_ms(void)
{
    return s_now_ms;
}

void plat_advance(uint32_t ms)
{
    s_now_ms = s_now_ms + ms;
}

void plat_write(const char *str)
{
    if (str != NULL)
    {
        (void)fputs(str, stdout);
    }
}