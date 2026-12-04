#include <assert.h>
#include <stdio.h>
#include "scheduler.h"

static volatile uint32_t g_counter_a = 0U;
static volatile uint32_t g_counter_b = 0U;

static void task_a(void) { g_counter_a = g_counter_a + 1U; }
static void task_b(void) { g_counter_b = g_counter_b + 1U; }

static void test_init(void)
{
    scheduler_t s;
    sched_init(&s);
    assert(sched_deadline_misses(&s) == 0U);
    printf("PASS: sched_init\n");
}

static void test_add_task(void)    /* Verifies REQ-07 */
{
    scheduler_t s;
    sched_init(&s);
    assert(sched_add_task(&s, task_a, 10U, 5U) == 0U);
    assert(sched_add_task(&s, task_b, 20U, 3U) == 0U);
    assert(sched_add_task(&s, NULL, 10U, 1U) == 1U);   /* NULL fn rejected */
    assert(sched_add_task(&s, task_a, 0U, 1U) == 1U);  /* zero period rejected */
    printf("PASS: sched_add_task\n");
}

static void test_periodic_run(void)     /* Verifies REQ-07 */
{
    scheduler_t s;
    uint32_t t;

    g_counter_a = 0U;  /* Reset before test */
    sched_init(&s);
    (void)sched_add_task(&s, task_a, 10U, 5U);

    for (t = 0U; t <= 100U; t = t + 10U)
    {
        sched_tick(&s, t);
    }
    
    /* At t=0, elapsed is 0, so it doesn't run. 
       It runs at 10, 20, 30, 40, 50, 60, 70, 80, 90, 100. 
       That is exactly 10 runs. */
    assert(g_counter_a == 10U);   
    printf("PASS: periodic_run\n");
}

static void test_priority_order(void)      /* Verifies REQ-07 */
{
    scheduler_t s;

    g_counter_a = 0U;
    g_counter_b = 0U;
    sched_init(&s);
    (void)sched_add_task(&s, task_a, 10U, 5U);   /* higher priority */
    (void)sched_add_task(&s, task_b, 10U, 3U);   /* lower priority */

    sched_tick(&s, 10U);   /* both due; A should win */
    assert(g_counter_a == 1U);
    assert(g_counter_b == 0U);
    printf("PASS: priority_order\n");
}

static void test_deadline_miss(void)    /* Verifies REQ-08 */
{
    scheduler_t s;

    sched_init(&s);
    (void)sched_add_task(&s, task_a, 10U, 5U);
    /* Jump straight to 25: elapsed = 25 > 10 → miss */
    sched_tick(&s, 25U);
    assert(sched_deadline_misses(&s) == 1U);
    printf("PASS: deadline_miss\n");
}

int main(void)
{
    test_init();
    test_add_task();
    test_periodic_run();
    test_priority_order();
    test_deadline_miss();
    printf("All scheduler tests passed.\n");
    return 0;
}