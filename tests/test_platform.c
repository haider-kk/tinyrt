#include <assert.h>
#include <stdio.h>
#include "platform.h"

static void test_init_zero(void)
{
    plat_init();
    assert(plat_now_ms() == 0U);
    printf("PASS: platform init zero\n");
}

static void test_advance(void)
{
    plat_init();
    plat_advance(100U);
    assert(plat_now_ms() == 100U);
    plat_advance(50U);
    assert(plat_now_ms() == 150U);
    printf("PASS: platform advance\n");
}

static void test_write_null_safe(void)
{
    plat_init();
    plat_write(NULL);
    plat_write("hello\n");
    printf("PASS: platform write\n");
}

int main(void)
{
    test_init_zero();
    test_advance();
    test_write_null_safe();
    printf("All platform tests passed.\n");
    return 0;
}