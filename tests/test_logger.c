#include <assert.h>
#include <stdio.h>
#include "logger.h"

static void test_init(void)
{
    logger_t log;
    log_init(&log);
    assert(log_count(&log) == 0U);
    assert(log.total == 0U);
    printf("PASS: log_init\n");
}

static void test_single_event(void)
{
    logger_t log;
    log_init(&log);
    log_event(&log, LOG_WARN, 42U, 100U);
    assert(log_count(&log) == 1U);
    assert(log.total == 1U);
    assert(log.entries[0].code == 42U);
    assert(log.entries[0].tick == 100U);
    assert(log.entries[0].severity == LOG_WARN);
    printf("PASS: single_event\n");
}

static void test_wrap_around(void) /* Verifies REQ-15 */
{
    logger_t log;
    uint32_t i;

    log_init(&log);
    for (i = 0U; i < (LOG_CAPACITY + 5U); i++)
    {
        log_event(&log, LOG_INFO, (uint16_t)i, i);
    }
    assert(log_count(&log) == LOG_CAPACITY);
    assert(log.total == LOG_CAPACITY + 5U);

    /* The head has wrapped: oldest entry is the 5th one written (code=5) */
    assert(log.entries[log.head].code == 5U);
    printf("PASS: wrap_around\n");
}

static void test_null(void)
{
    logger_t log;
    log_init(NULL);
    log_event(NULL, LOG_INFO, 1U, 0U);
    assert(log_count(NULL) == 0U);
    log_dump(NULL);

    log_init(&log);
    log_dump(&log);
    printf("PASS: null\n");
}

int main(void)
{
    test_init();
    test_single_event();
    test_wrap_around();
    test_null();
    printf("All logger tests passed.\n");
    return 0;
}