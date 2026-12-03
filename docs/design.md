# TinyRT Design

## Data flow

sensor_task → ring_buffer / msg_queue → monitor_task → FSM → logger
                    ↑                                    ↓
              sensor_sim                          watchdog_task




[sensor_task] --> (ring_buffer) --> [monitor_task] --> (msg_queue) --> [fsm_task]
| |
| |
(sensor_sim) (logger) --> (platform.c)
| |
[watchdog_task] <------------------------------------------------------------+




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
| sensor_task | 10 ms | 5 (Highest) | `sim_read` → ring buffer |
| monitor_task | 20 ms | 4 (High) | Threshold checks → events |
| fsm_task | 50 ms | 3 (Medium) | Consume events → state |
| watchdog_task | 100 ms | 2 (Low) | Heartbeat checks |
| log_task | 500 ms | 1 (Lowest) | Dump log |

## Module responsibilities

| Module | Responsibility | Key API |
|---|---|---|
| ring_buffer | Fixed-size circular buffer of int32_t | `rb_init`, `rb_push`, `rb_pop`, `rb_count` |
| msg_queue | FIFO of `message_t` structs | `mq_init`, `mq_send`, `mq_receive` |
| sensor_sim | Deterministic fake sensors with fault modes | `sim_init`, `sim_read`, `sim_inject_fault` |
| scheduler | Fixed-priority periodic runner, deadline-miss counter | `sched_init`, `sched_add_task`, `sched_tick` |
| fsm | Pure (state, event) → state | `fsm_next` |
| watchdog | Per-task heartbeat tracking | `wd_register`, `wd_kick`, `wd_check` |
| logger | Fixed-size in-memory event log | `log_event`, `log_dump` |
| platform | Simulated clock + output (only file with `stdio.h`) | `plat_now_ms`, `plat_advance`, `plat_write` |


1. High-Level System Architecture
This diagram shows how the modules are layered. The core logic (Scheduler, FSM, Logger) never talks to the hardware or OS directly; it all goes through the Platform layer.

+-------------------------------------------------------------+
|                        Application                          |
|                                                             |
|  [ sensor_task ]  [ monitor_task ]  [ fsm_task ]  [ wd_task]|
|        |                |                |            |     |
+--------|----------------|----------------|------------|-----+
         |                |                |            |
         v                v                v            v
+-------------------------------------------------------------+
|                      Core Modules                           |
|                                                             |
|  [ ring_buffer ]  [ msg_queue ]  [ fsm ]  [ logger ]        |
|  [ scheduler  ]  [ watchdog  ]                              |
|                                                             |
+-------------------------------------------------------------+
         |                                           |
         v                                           v
+-------------------------------------------------------------+
|                  Platform Abstraction Layer                 |
|                         (platform.c)                        |
|                                                             |
|   [ plat_now_ms ]  [ plat_advance ]  [ plat_write ]         |
|   (Simulated Clock)                  (Isolated stdio.h)     |
+-------------------------------------------------------------+



2. Data Flow & Task Communication
This shows how data moves through the system during a single tick. Notice how tasks do not call each other directly; they communicate through the ring buffer and the message queue.

                  (10 ms)                     (20 ms)
             [ sensor_task ]             [ monitor_task ]
                    |                           |
                    | rb_push()                 | rb_pop()
                    v                           v
            +---------------------------------------+
            |            ring_buffer                | <-- Rejects if full
            +---------------------------------------+
                                                |
                                                | Threshold check
                                                | (Battery < 20, Temp > 95)
                                                v
            +---------------------------------------+
            |             msg_queue                 | <-- Rejects if full
            +---------------------------------------+
                    ^                           |
                    | mq_send()                 | mq_receive()
                    |                           v
             [ watchdog_task ]             [ fsm_task ]
                  (100 ms)                     (50 ms)
                                                |
                                                | fsm_next(state, EV_FAULT)
                                                v
            +---------------------------------------+
            |                  fsm                  | <-- Returns FAILSAFE
            +---------------------------------------+
                                                |
                                                | log_event()
                                                v
            +---------------------------------------+
            |                logger                 | <-- Overwrites oldest if full
            +---------------------------------------+
                                                |
                                                | log_dump()
                                                v
                                  [ plat_write ] (stdout)


3. The Scheduler Execution Loop
This is what happens inside main.c during the 60-second simulation.

[Start]
  |
  v
plat_init() -> sched_init() -> Register 5 Tasks
  |
  v
+-----------------------------------+
| While plat_now_ms() < 60000       | <-----------------------+
|                                   |                         |
|   sched_tick(&sched, now_ms)      |                         |
|     |                             |                         |
|     |-- 1. Find highest priority  |                         |
|     |      task that is due       |                         |
|     |                             |                         |
|     |-- 2. Run task.fn()          |                         |
|     |                             |                         |
|     |-- 3. Check for deadline miss|                         |
|     |                             |                         |
|   plat_advance(1)                 |                         |
|     |                             |                         |
|     |-- Advance time by 1 ms      |                         |
+-----|-----------------------------+                         |
      |                                                       |
      +-------------------------------------------------------+
  |
  v
[End Simulation] -> Print final FSM state and deadline misses


4. State Machine Transition Table
This is the core logic of the drone controller. If you are asked to draw the FSM on a whiteboard in an interview, draw this.

       +---------------------------------------------+
       |                                             |
       |  +--------+    EV_ARM    +---------+        |
       +->|  IDLE  |------------->| ARMED   |        |
          +--------+              +---------+        |
            ^   ^                      |            |
            |   |                      | EV_START   |
            |   | EV_DISARM            v            |
            |   +----------------+ +---------+       |
            |                    | RUNNING |       |
            |                    +---------+       |
            |                      |               |
            |                      | EV_STOP       |
            +----------------------+               |
            |                                      |
            | EV_RESET                             |
            |                                      |
          +----------+       EV_FAULT (ANY STATE)  |
          | FAILSAFE |<-----------------------------+
          +----------+


5. Fault Detection Mechanisms
Interviewers love asking "how do you know something went wrong?" This diagram shows the three independent ways a fault is caught.

 Fault Type                 Detector                      Action Taken
 -------------------------------------------------------------------------
 Value out of bounds  ---> [ monitor_task ]    ---> Creates EV_FAULT
 (Battery < 20%)           (Checks thresholds)       pushes to msg_queue

 Task took too long   ---> [ scheduler ]       ---> Increments
 (Exceeded deadline)       (Compares elapsed)        deadline_misses

 Task froze / died    ---> [ watchdog_task ]   ---> Creates EV_FAULT
 (Missed heartbeat)        (Checks last_kick)        pushes to msg_queue


6. Build & CI Pipeline
This is how your code goes from VS Code to GitHub.

[ Local: WSL2 Ubuntu ]
   |
   |-- Edit Code in VS Code
   |
   |-- make all      --> Compiles all .c files into build/tinyrt
   |
   |-- make test     --> Compiles & runs tests/ (Aborts on first failure)
   |
   |-- make misra    --> Runs cppcheck with MISRA addon
   |
   v
[ Git Push ]
   |
   v
[ GitHub Actions (Fresh Ubuntu VM) ]
   |
   |-- 1. Install gcc, make, cppcheck
   |
   |-- 2. Run `make all`   --> (Must pass)
   |
   |-- 3. Run `make test`  --> (Must pass all)
   |
   |-- 4. Run `make misra` --> (Must have 0 unexplained violations)
   |
   v
[ Green Checkmark ✅ ]


