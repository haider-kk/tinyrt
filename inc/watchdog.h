#ifndef WATCHDOG_H
#define WATCHDOG_H

#include <stdint.h>

#define WD_MAX_TASKS (8U)

typedef struct
{
    uint32_t last_kick_ms;
    uint32_t timeout_ms;
    uint8_t  in_use;
} wd_slot_t;

typedef struct
{
    wd_slot_t slots[WD_MAX_TASKS];
} watchdog_t;

void     wd_init(watchdog_t *wd);
uint8_t  wd_register(watchdog_t *wd, uint8_t task_id, uint32_t timeout_ms);
void     wd_kick(watchdog_t *wd, uint8_t task_id, uint32_t now_ms);
uint8_t  wd_check(const watchdog_t *wd, uint32_t now_ms);
void     wd_recovery(watchdog_t *wd, uint8_t task_id, uint32_t now_ms);

#endif