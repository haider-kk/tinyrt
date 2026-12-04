#include <assert.h>
#include <stdio.h>
#include "msg_queue.h"

static void test_send_receive(void)
{
    msg_queue_t q;
    message_t m;
    message_t out;

    assert(mq_init(&q) == MQ_OK);
    m.type = 1U;
    m.value = 42;
    m.tick = 100U;
    assert(mq_send(&q, &m) == MQ_OK);
    assert(mq_count(&q) == 1U);

    assert(mq_receive(&q, &out) == MQ_OK);
    assert(out.type == 1U);
    assert(out.value == 42);
    assert(out.tick == 100U);
    printf("PASS: send_receive\n");
}

static void test_empty(void)
{
    msg_queue_t q;
    message_t out;

    assert(mq_init(&q) == MQ_OK);
    assert(mq_receive(&q, &out) == MQ_ERR_EMPTY);
    printf("PASS: empty\n");
}

static void test_full(void)
{
    msg_queue_t q;
    message_t m;
    uint32_t i;

    assert(mq_init(&q) == MQ_OK);
    m.type = 0U;
    m.value = 0;
    m.tick = 0U;
    for (i = 0U; i < (MQ_CAPACITY - 1U); i++)
    {
        m.value = (int32_t)i;
        assert(mq_send(&q, &m) == MQ_OK);
    }
    assert(mq_send(&q, &m) == MQ_ERR_FULL);
    printf("PASS: full\n");
}

static void test_null(void)                  /* Verifies REQ-04 */
{
    msg_queue_t q;
    message_t m;
    message_t out;

    assert(mq_init(NULL) == MQ_ERR_NULL);
    assert(mq_send(NULL, &m) == MQ_ERR_NULL);
    assert(mq_receive(NULL, &out) == MQ_ERR_NULL);
    assert(mq_init(&q) == MQ_OK);
    assert(mq_send(&q, NULL) == MQ_ERR_NULL);
    assert(mq_receive(&q, NULL) == MQ_ERR_NULL);
    printf("PASS: null\n");
}

static void test_fifo_order(void)
{
    msg_queue_t q;
    message_t m;
    message_t out;
    uint32_t i;

    assert(mq_init(&q) == MQ_OK);
    for (i = 0U; i < 5U; i++)
    {
        m.type = 0U;
        m.value = (int32_t)i;
        m.tick = i;
        assert(mq_send(&q, &m) == MQ_OK);
    }
    for (i = 0U; i < 5U; i++)
    {
        assert(mq_receive(&q, &out) == MQ_OK);
        assert(out.value == (int32_t)i);
    }
    printf("PASS: fifo_order\n");
}

int main(void)
{
    test_send_receive();
    test_empty();
    test_full();
    test_null();
    test_fifo_order();
    printf("All msg_queue tests passed.\n");
    return 0;
}