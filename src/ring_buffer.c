#include <stddef.h>
#include "ring_buffer.h"

rb_status_t rb_init(ring_buffer_t *rb)
{
    rb_status_t status = RB_ERR_NULL;

    if (rb != NULL)
    {
        rb->head = 0U;
        rb->tail = 0U;
        status = RB_OK;
    }
    return status;
}

uint32_t rb_count(const ring_buffer_t *rb)
{
    uint32_t count = 0U;

    if (rb == NULL)
    {
        count = 0U;
    }
    else if (rb->head >= rb->tail)
    {
        count = rb->head - rb->tail;
    }
    else
    {
        count = (RB_CAPACITY - rb->tail) + rb->head;
    }
    return count;
}

rb_status_t rb_push(ring_buffer_t *rb, int32_t value)
{
    rb_status_t status = RB_OK;

    if (rb == NULL)
    {
        status = RB_ERR_NULL;
    }
    else if (rb_count(rb) == (RB_CAPACITY - 1U))
    {
        status = RB_ERR_FULL;
    }
    else
    {
        uint32_t next;

        rb->data[rb->head] = value;
        next = (rb->head + 1U) % RB_CAPACITY;
        rb->head = next;
    }
    return status;
}

rb_status_t rb_pop(ring_buffer_t *rb, int32_t *out)
{
    rb_status_t status = RB_OK;

    if ((rb == NULL) || (out == NULL))
    {
        status = RB_ERR_NULL;
    }
    else if (rb_count(rb) == 0U)
    {
        status = RB_ERR_EMPTY;
    }
    else
    {
        *out = rb->data[rb->tail];
        rb->tail = (rb->tail + 1U) % RB_CAPACITY;
    }
    return status;
}