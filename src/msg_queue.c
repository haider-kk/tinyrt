#include <stddef.h>
#include "msg_queue.h"

mq_status_t mq_init(msg_queue_t *q)
{
    mq_status_t status = MQ_ERR_NULL;

    if (q != NULL)
    {
        q->head = 0U;
        q->tail = 0U;
        status = MQ_OK;
    }
    return status;
}

uint32_t mq_count(const msg_queue_t *q)
{
    uint32_t count = 0U;

    if (q == NULL)
    {
        count = 0U;
    }
    else if (q->head >= q->tail)
    {
        count = q->head - q->tail;
    }
    else
    {
        count = (MQ_CAPACITY - q->tail) + q->head;
    }
    return count;
}

mq_status_t mq_send(msg_queue_t *q, const message_t *msg)
{
    mq_status_t status = MQ_OK;

    if ((q == NULL) || (msg == NULL))
    {
        status = MQ_ERR_NULL;
    }
    else if (mq_count(q) == (MQ_CAPACITY - 1U))
    {
        status = MQ_ERR_FULL;
    }
    else
    {
        uint32_t next;

        q->data[q->head] = *msg;
        next = (q->head + 1U) % MQ_CAPACITY;
        q->head = next;
    }
    return status;
}

mq_status_t mq_receive(msg_queue_t *q, message_t *out)
{
    mq_status_t status = MQ_OK;

    if ((q == NULL) || (out == NULL))
    {
        status = MQ_ERR_NULL;
    }
    else if (mq_count(q) == 0U)
    {
        status = MQ_ERR_EMPTY;
    }
    else
    {
        *out = q->data[q->tail];
        q->tail = (q->tail + 1U) % MQ_CAPACITY;
    }
    return status;
}