# TinyRT Design

## Data flow

sensor_task → ring_buffer / msg_queue → monitor_task → FSM → logger
                    ↑                                    ↓
              sensor_sim                          watchdog_task

## State machine

| Current | Event | Next | Condition |
|---|---|---|---|
| IDLE | EV_ARM | ARMED | Self-checks pass AND payload ≤ max |
| ARMED | EV_START | RUNNING | — |
| ARMED | EV_DISARM | IDLE | — |
| RUNNING | EV_STOP | IDLE | — |
| ANY | EV_FAULT | FAILSAFE | Highest priority |
| FAILSAFE | EV_RESET | IDLE | Faults cleared |
| ANY | unknown event | FAILSAFE | Defensive default |

## Task period table

| Task | Period | Priority | Responsibility |
|---|---|---|---|
| sensor_task | 10 ms | Highest | sim_read → ring buffer |
| monitor_task | 20 ms | High | Threshold checks → events |
| fsm_task | 50 ms | Medium | Consume events → state |
| watchdog_task | 100 ms | Low | Heartbeat checks |
| log_task | 500 ms | Lowest | Dump log |

## Module responsibilities

| Module | Responsibility | Key API |
|---|---|---|
| ring_buffer | Fixed-size circular buffer of int32_t, no malloc | rb_init, rb_push, rb_pop, rb_count |
| msg_queue | FIFO of small message structs | mq_init, mq_send, mq_receive |
| sensor_sim | Deterministic fake sensors with fault modes | sim_init, sim_read, sim_inject_fault |
| scheduler | Fixed-priority periodic runner, deadline-miss counter | sched_init, sched_add_task, sched_tick |
| fsm | Pure (state, event) → state | fsm_next |
| watchdog | Per-task heartbeat tracking | wd_register, wd_kick, wd_check |
| logger | Fixed-size in-memory event log | log_event, log_dump |
| platform | Simulated clock + output (only file with stdio.h) | plat_now_ms, plat_advance |
| config.h | All limits/constants (with U suffix) | macros |