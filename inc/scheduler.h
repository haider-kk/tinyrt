#ifndef SCHEDULER_H
#define SCHEDULER_H

#include <stdint.h>

#define SCHED_MAX_TASKS (8U)

typedef void (*task_fn_t)(void);

typedef struct
{
    task_fn_t fn;
    uint32_t  period_ms;
    uint32_t  priority;
    uint32_t  last_release_ms;
    uint8_t   in_use;
} task_t;

typedef struct
{
    task_t   tasks[SCHED_MAX_TASKS];
    uint32_t deadline_misses;
} scheduler_t;

void     sched_init(scheduler_t *s);
uint8_t  sched_add_task(scheduler_t *s, task_fn_t fn, uint32_t period_ms, uint32_t priority);
void     sched_tick(scheduler_t *s, uint32_t now_ms);
uint32_t sched_deadline_misses(const scheduler_t *s);

#endif