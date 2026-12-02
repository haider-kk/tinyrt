#include <stddef.h>
#include "scheduler.h"

/* Reset all task slots and the miss counter. Called once at startup. */
void sched_init(scheduler_t *s)
{
    if (s != NULL)
    {
        uint32_t i;

        for (i = 0U; i < SCHED_MAX_TASKS; i++)
        {
            s->tasks[i].fn = NULL;                /* no function assigned */
            s->tasks[i].period_ms = 0U;           /* not yet configured */
            s->tasks[i].priority = 0U;
            s->tasks[i].last_release_ms = 0U;     /* never released */
            s->tasks[i].in_use = 0U;              /* slot is free */
        }
        s->deadline_misses = 0U;
    }
}

/* Register a task. Returns 0 on success, 1 on failure.
   Rejects NULL scheduler, NULL function, or zero period. */
uint8_t sched_add_task(scheduler_t *s, task_fn_t fn, uint32_t period_ms, uint32_t priority)
{
    uint8_t result = 0U;  /* 0 = success, 1 = failure */

    if ((s == NULL) || (fn == NULL) || (period_ms == 0U))
    {
        result = 1U;
    }
    else
    {
        uint32_t i;
        uint8_t placed = 0U;

        /* Scan for first empty slot */
        for (i = 0U; (i < SCHED_MAX_TASKS) && (placed == 0U); i++)
        {
            if (s->tasks[i].in_use == 0U)
            {
                s->tasks[i].fn = fn;
                s->tasks[i].period_ms = period_ms;
                s->tasks[i].priority = priority;
                s->tasks[i].last_release_ms = 0U;  /* not yet released */
                s->tasks[i].in_use = 1U;
                placed = 1U;
            }
        }
        if (placed == 0U)   /* no empty slot → table full */
        {
            result = 1U;
        }
    }
    return result;
}

/* The heart of the scheduler: called once per tick.
   1. Find highest-priority task that is due (now - last_release >= period).
   2. Run it once.
   3. Update its last_release_ms to now.
   4. If (now - release) > period, increment deadline_misses. */
void sched_tick(scheduler_t *s, uint32_t now_ms)
{
    if (s != NULL)
    {
        uint8_t  found = 0U;
        uint32_t best_idx = 0U;
        uint32_t best_prio = 0U;
        uint32_t i;

        /* --- Phase 1: find the highest-priority due task --- */
        for (i = 0U; i < SCHED_MAX_TASKS; i++)
        {
            if (s->tasks[i].in_use != 0U)          /* skip empty slots */
            {
                uint32_t elapsed = now_ms - s->tasks[i].last_release_ms;

                if (elapsed >= s->tasks[i].period_ms)   /* task is due */
                {
                    if ((found == 0U) || (s->tasks[i].priority > best_prio))
                    {
                        found = 1U;
                        best_idx = i;
                        best_prio = s->tasks[i].priority;
                    }
                }
            }
        }

        /* --- Phase 2: run the chosen task, update bookkeeping --- */
        if (found != 0U)
        {
            uint32_t release = s->tasks[best_idx].last_release_ms;  /* remember for miss check */

            s->tasks[best_idx].last_release_ms = now_ms;  /* new release time = now */
            s->tasks[best_idx].fn();                      /* call the task via function pointer */

            /* Deadline miss check: this run should have completed within one period
               from its OLD release time. If (now - old_release) > period, it's late. */
            if ((now_ms - release) > s->tasks[best_idx].period_ms)
            {
                s->deadline_misses = s->deadline_misses + 1U;
            }
        }
    }
}

/* Read-only accessor for the miss counter. */
uint32_t sched_deadline_misses(const scheduler_t *s)
{
    uint32_t count = 0U;

    if (s != NULL)
    {
        count = s->deadline_misses;
    }
    return count;
}