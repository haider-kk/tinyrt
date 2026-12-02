#include <stddef.h>
#include "watchdog.h"

void wd_init(watchdog_t *wd)
{
    if (wd != NULL)
    {
        uint32_t i;

        for (i = 0U; i < WD_MAX_TASKS; i++)
        {
            wd->slots[i].last_kick_ms = 0U;
            wd->slots[i].timeout_ms = 0U;
            wd->slots[i].in_use = 0U;
        }
    }
}

uint8_t wd_register(watchdog_t *wd, uint8_t task_id, uint32_t timeout_ms)
{
    uint8_t result = 0U;

    if ((wd == NULL) || (timeout_ms == 0U) || (task_id >= WD_MAX_TASKS))
    {
        result = 1U;
    }
    else if (wd->slots[task_id].in_use != 0U)
    {
        result = 1U;   /* already registered */
    }
    else
    {
        wd->slots[task_id].last_kick_ms = 0U;
        wd->slots[task_id].timeout_ms = timeout_ms;
        wd->slots[task_id].in_use = 1U;
    }
    return result;
}

void wd_kick(watchdog_t *wd, uint8_t task_id, uint32_t now_ms)
{
    if ((wd != NULL) && (task_id < WD_MAX_TASKS))
    {
        if (wd->slots[task_id].in_use != 0U)
        {
            wd->slots[task_id].last_kick_ms = now_ms;
        }
    }
}

uint8_t wd_check(const watchdog_t *wd, uint32_t now_ms)
{
    uint8_t fault = 0U;

    if (wd != NULL)
    {
        uint32_t i;

        for (i = 0U; (i < WD_MAX_TASKS) && (fault == 0U); i++)
        {
            if (wd->slots[i].in_use != 0U)
            {
                uint32_t elapsed = now_ms - wd->slots[i].last_kick_ms;

                if (elapsed > wd->slots[i].timeout_ms)
                {
                    fault = 1U;
                }
            }
        }
    }
    return fault;
}

void wd_recovery(watchdog_t *wd, uint8_t task_id, uint32_t now_ms)
{
    if ((wd != NULL) && (task_id < WD_MAX_TASKS))
    {
        if (wd->slots[task_id].in_use != 0U)
        {
            wd->slots[task_id].last_kick_ms = now_ms;
        }
    }
}