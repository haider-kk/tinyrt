#include <assert.h>
#include <stdio.h>
#include "watchdog.h"

static void test_init(void)
{
    watchdog_t wd;
    wd_init(&wd);
    assert(wd_check(&wd, 0U) == 0U);
    printf("PASS: wd_init\n");
}

static void test_register(void)
{
    watchdog_t wd;
    wd_init(&wd);
    assert(wd_register(&wd, 0U, 100U) == 0U);
    assert(wd_register(&wd, 0U, 100U) == 1U);   /* duplicate rejected */
    assert(wd_register(&wd, WD_MAX_TASKS, 100U) == 1U);   /* out of range */
    assert(wd_register(&wd, 1U, 0U) == 1U);   /* zero timeout */
    printf("PASS: wd_register\n");
}

static void test_no_timeout(void) /* Verifies REQ-14 */
{
    watchdog_t wd;
    wd_init(&wd);
    (void)wd_register(&wd, 0U, 100U);
    wd_kick(&wd, 0U, 50U);
    assert(wd_check(&wd, 100U) == 0U);   /* elapsed 50 < 100 */
    printf("PASS: no_timeout\n");
}

static void test_timeout(void) /* Verifies REQ-14 */
{
    watchdog_t wd;
    wd_init(&wd);
    (void)wd_register(&wd, 0U, 100U);
    wd_kick(&wd, 0U, 0U);
    assert(wd_check(&wd, 150U) == 1U);   /* elapsed 150 > 100 */
    printf("PASS: timeout\n");
}

static void test_recovery(void)
{
    watchdog_t wd;
    wd_init(&wd);
    (void)wd_register(&wd, 0U, 100U);
    wd_kick(&wd, 0U, 0U);
    assert(wd_check(&wd, 200U) == 1U);
    wd_recovery(&wd, 0U, 200U);
    assert(wd_check(&wd, 250U) == 0U);   /* elapsed 50 < 100 */
    printf("PASS: recovery\n");
}

int main(void)
{
    test_init();
    test_register();
    test_no_timeout();
    test_timeout();
    test_recovery();
    printf("All watchdog tests passed.\n");
    return 0;
}