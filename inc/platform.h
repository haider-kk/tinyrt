#ifndef PLATFORM_H
#define PLATFORM_H

#include <stdint.h>

void plat_init(void);
uint32_t plat_now_ms(void);
void plat_advance(uint32_t ms);
void plat_write(const char *str);

#endif