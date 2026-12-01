#ifndef RING_BUFFER_H
#define RING_BUFFER_H

#include <stdint.h>
#include <stddef.h>

#define RB_CAPACITY (16U)

typedef enum
{
    RB_OK = 0,
    RB_ERR_NULL,
    RB_ERR_FULL,
    RB_ERR_EMPTY
} rb_status_t;

typedef struct
{
    int32_t data[RB_CAPACITY];
    uint32_t head; /* next write index */
    uint32_t tail; /* next read index */
} ring_buffer_t;

rb_status_t rb_init(ring_buffer_t *rb);
rb_status_t rb_push(ring_buffer_t *rb, int32_t value);
rb_status_t rb_pop(ring_buffer_t *rb, int32_t *out);
uint32_t rb_count(const ring_buffer_t *rb);

#endif
