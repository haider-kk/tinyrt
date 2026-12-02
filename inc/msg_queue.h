#ifndef MSG_QUEUE_H
#define MSG_QUEUE_H

#include <stdint.h>

#define MQ_CAPACITY (16U)

typedef struct
{
    uint8_t  type;
    int32_t  value;
    uint32_t tick;
} message_t;

typedef enum
{
    MQ_OK = 0,
    MQ_ERR_NULL,
    MQ_ERR_FULL,
    MQ_ERR_EMPTY
} mq_status_t;

typedef struct
{
    message_t data[MQ_CAPACITY];
    uint32_t  head;
    uint32_t  tail;
} msg_queue_t;

mq_status_t mq_init(msg_queue_t *q);
mq_status_t mq_send(msg_queue_t *q, const message_t *msg);
mq_status_t mq_receive(msg_queue_t *q, message_t *out);
uint32_t    mq_count(const msg_queue_t *q);

#endif