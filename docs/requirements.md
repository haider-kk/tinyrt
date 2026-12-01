# TinyRT Requirements

| ID | Requirement | My understanding |
|---|---|---|
| REQ-01 | The system shall use only statically allocated memory (no malloc, calloc, realloc, free). | Global arrays and fixed-size stack vars; deterministic layout matters in safety-critical firmware. |
| REQ-02 | The system shall use fixed-width integer types for all stored data. | uint8_t/uint16_t/uint32_t/int32_t, no bare `int` for stored data. |
| REQ-03 | The ring buffer shall reject a push when full and a pop when empty, returning distinct status codes. | RB_ERR_FULL vs RB_ERR_EMPTY — separate enum values, caller must check. |
| REQ-04 | Every public function shall validate pointer arguments and return a status code. | NULL check → RB_ERR_NULL; never silently ignore. |
| REQ-05 | The sensor simulator shall be deterministic: the same seed shall produce the same sequence. | LCG with fixed multiplier/increment; no rand()/srand(). |
| REQ-06 | The sensor simulator shall support fault modes: NONE, STUCK, SPIKE, DRIFT, TIMEOUT. | One enum, switch in sim_read; each mode changes output in a defined way. |
| REQ-07 | The scheduler shall run tasks periodically and select the highest-priority ready task first. | Fixed-priority, cooperative; task table with period + priority. |
| REQ-08 | The scheduler shall count a deadline miss when a task completes after its deadline. | Track release tick vs completion tick; increment counter if exceeded. |
| REQ-09 | The state machine shall be a pure function of (current state, event). | fsm_next(state, event) returns next state; no side effects. |
| REQ-10 | The state machine shall enter FAILSAFE on any fault event, from any state. | ANY + EV_FAULT → FAILSAFE. Highest priority transition. |
| REQ-11 | The state machine shall enter FAILSAFE on any undefined state or event. | Defensive default in switch → FAILSAFE. |
| REQ-12 | The system shall refuse to arm if payload exceeds the configured maximum. | IDLE + EV_ARM only succeeds if payload_kg <= MAX_PAYLOAD_KG. |
| REQ-13 | The monitor shall raise a fault when battery is below 20% or motor temperature above 95 C. | Two threshold checks; both produce EV_FAULT. |
| REQ-14 | The watchdog shall raise a fault when a registered task misses its heartbeat window. | wd_kick per task; wd_check compares now - last_kick vs window. |
| REQ-15 | The logger shall record every state change and fault with a tick timestamp. | log_event(severity, code, tick). |
| REQ-16 | The code shall build with no warnings under -Wall -Wextra -Wpedantic -Wconversion -Werror. | Makefile CFLAGS already enforce this. |
| REQ-17 | The code shall have no unexplained MISRA C:2012 violations in Cppcheck; deviations shall be documented. | Every violation either fixed or in deviations.md with justification. |
| REQ-18 | Every requirement shall be covered by at least one automated test. | Test files contain `/* Verifies REQ-xx */` comments. |