#include <stddef.h>
#include "platform.h"
#include "ring_buffer.h"
#include "msg_queue.h"
#include "scheduler.h"
#include "fsm.h"
#include "logger.h"
#include "watchdog.h"

/* ---- Shared state (static — no dynamic memory) ---- */
static ring_buffer_t g_rb;
static msg_queue_t   g_events;
static scheduler_t   g_sched;
static logger_t      g_log;
static watchdog_t    g_wd;
static fsm_state_t   g_fsm_state;

/* Task IDs for the watchdog */
#define TASK_ID_SENSOR    (0U)
#define TASK_ID_MONITOR   (1U)
#define TASK_ID_FSM       (2U)
#define TASK_ID_WATCHDOG  (3U)

/* Thresholds (from config — inline for now, will move to config.h on Day 3) */
#define BATTERY_LOW_PCT   (20)
#define MOTOR_TEMP_MAX_C  (95)

/* ---- Simulated sensor reading (simple deterministic pattern for now;
        Day 3 will replace with the full sensor_sim module) ---- */
static int32_t simulated_battery_pct(uint32_t now_ms)
{
    /* Battery starts at 100, drops 1% every 2 seconds.
       After 160 s it would be 20% — but we run 60 s, so it stays above 70.
       To force a fault during the demo, Day 3 will add sensor_sim with
       fault injection. */
    int32_t pct = 100 - (int32_t)(now_ms / 2000U);
    if (pct < 0) { pct = 0; }
    return pct;
}

static int32_t simulated_motor_temp(uint32_t now_ms)
{
    /* Temperature oscillates 30..80 C — below the 95 threshold, no fault by default */
    int32_t base = 55;
    int32_t swing = (int32_t)((now_ms / 100U) % 30U);
    return base + swing;   /* 55..84 */
}

/* ---- Task: sensor ---- */
static void sensor_task(void)
{
    uint32_t now = plat_now_ms();
    int32_t battery = simulated_battery_pct(now);
    int32_t temp = simulated_motor_temp(now);

    (void)rb_push(&g_rb, battery);       /* ignore full for now — monitor will see stale data */
    (void)rb_push(&g_rb, temp);

    wd_kick(&g_wd, TASK_ID_SENSOR, now);
}

/* ---- Task: monitor ---- */
static void monitor_task(void)
{
    uint32_t now = plat_now_ms();
    int32_t value = 0;
    message_t ev;
    uint8_t event_needed = 0U;

    /* Drain ring buffer, check thresholds */
    while (rb_pop(&g_rb, &value) == RB_OK)
    {
        if ((value >= 0) && (value < BATTERY_LOW_PCT))
        {
            event_needed = 1U;
            log_event(&g_log, LOG_WARN, 100U, now);
        }
        else if (value > MOTOR_TEMP_MAX_C)
        {
            event_needed = 1U;
            log_event(&g_log, LOG_WARN, 101U, now);
        }
        else
        {
            /* not a threshold crossing — no event */
        }
    }

    if (event_needed != 0U)
    {
        ev.type = 1U;            /* 1 = fault */
        ev.value = 0;
        ev.tick = now;
        (void)mq_send(&g_events, &ev);
    }

    wd_kick(&g_wd, TASK_ID_MONITOR, now);
}

/* ---- Task: FSM ---- */
static void fsm_task(void)
{
    uint32_t now = plat_now_ms();
    message_t ev;

    while (mq_receive(&g_events, &ev) == MQ_OK)
    {
        fsm_event_t fsm_ev;

        if (ev.type == 1U)
        {
            fsm_ev = EV_FAULT;
        }
        else
        {
            fsm_ev = EV_INVALID;
        }

        {
            fsm_state_t prev = g_fsm_state;
            g_fsm_state = fsm_next(prev, fsm_ev);
            if (g_fsm_state != prev)
            {
                log_event(&g_log, LOG_ERROR, 200U, now);
            }
        }
    }

    wd_kick(&g_wd, TASK_ID_FSM, now);
}

/* ---- Task: watchdog ---- */
static void watchdog_task(void)
{
    uint32_t now = plat_now_ms();

    if (wd_check(&g_wd, now) != 0U)
    {
        message_t ev;
        ev.type = 1U;
        ev.value = 0;
        ev.tick = now;
        (void)mq_send(&g_events, &ev);
        log_event(&g_log, LOG_ERROR, 300U, now);
    }

    wd_kick(&g_wd, TASK_ID_WATCHDOG, now);
}

/* ---- Task: log dump ---- */
static void log_task(void)
{
    /* Only dump when there's something worth seeing — reduces noise */
    if (log_count(&g_log) > 0U)
    {
        log_dump(&g_log);
    }
}

/* ---- Main ---- */
int main(void)
{
    plat_init();
    sched_init(&g_sched);
    (void)rb_init(&g_rb);
    (void)mq_init(&g_events);
    log_init(&g_log);
    wd_init(&g_wd);
    g_fsm_state = STATE_IDLE;

    /* Register watchdog slots with appropriate timeouts */
    (void)wd_register(&g_wd, TASK_ID_SENSOR,   30U);
    (void)wd_register(&g_wd, TASK_ID_MONITOR,  60U);
    (void)wd_register(&g_wd, TASK_ID_FSM,     150U);
    (void)wd_register(&g_wd, TASK_ID_WATCHDOG, 300U);

    /* Register tasks with the scheduler */
    (void)sched_add_task(&g_sched, sensor_task,   10U, 5U);
    (void)sched_add_task(&g_sched, monitor_task,  20U, 4U);
    (void)sched_add_task(&g_sched, fsm_task,      50U, 3U);
    (void)sched_add_task(&g_sched, watchdog_task, 100U, 2U);
    (void)sched_add_task(&g_sched, log_task,      500U, 1U);

    plat_write("[TinyRT] starting simulation (60000 ms)\n");

    while (plat_now_ms() < 60000U)
    {
        sched_tick(&g_sched, plat_now_ms());
        plat_advance(1U);
    }

    plat_write("[TinyRT] simulation complete\n");
    plat_write("[TinyRT] final FSM state: ");
    plat_write(fsm_state_name(g_fsm_state));
    plat_write("\n");

    return 0;
}