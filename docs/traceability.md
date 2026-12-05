# Requirements Traceability Matrix

| Requirement | Description | Automated Test |
|---|---|---|
| REQ-01 | Static memory only | All tests (ASan clean) |
| REQ-02 | Fixed-width types | `ring_buffer.h`, `config.h` |
| REQ-03 | Ring buffer reject full/empty | `test_ring_buffer.c` (`test_full_reject`, `test_empty_reject`) |
| REQ-04 | Pointer validation | `test_ring_buffer.c` (`test_null_args`) |
| REQ-05 | Deterministic sim | `test_sensor_sim.c` (`test_determinism`) |
| REQ-06 | Fault injection | `test_sensor_sim.c` (`test_stuck`, `test_spike`) |
| REQ-07 | Priority scheduling | `test_scheduler.c` (`test_priority_order`) |
| REQ-08 | Deadline miss | `test_scheduler.c` (`test_deadline_miss`) |
| REQ-09 | Pure FSM | `test_fsm.c` (`test_all_transitions`) |
| REQ-10 | Fail-safe on fault | `test_fsm.c` (`test_all_transitions`) |
| REQ-11 | Fail-safe on invalid | `test_fsm.c` (`test_invalid_inputs`) |
| REQ-14 | Watchdog timeout | `test_watchdog.c` (`test_timeout`) |
| REQ-15 | Logger events | `test_logger.c` (`test_wrap_around`) |