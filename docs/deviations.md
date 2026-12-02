# TinyRT MISRA Deviations

A deviation is a documented, justified departure from a MISRA rule.
Each deviation has an ID, a reason, a scope, and a review plan.

---

## D-001: `<stdio.h>` used in `src/platform.c`

**Status:** Active (Day 2)
**Rule:** MISRA C:2012 Rule 21.6 (standard library input/output functions shall not be used)
**Reason:** `platform.c` is the only file allowed to do I/O — simulated clock output and log file writes. It is deliberately isolated from the logic modules so the logic stays platform-independent. Classic platform abstraction layer pattern.
**Scope:** `src/platform.c` only (suppression is scoped to this file in Makefile)
**Review:** Permanent by design. Any I/O outside `platform.c` will be a new deviation, not covered by D-001.

---

## D-002: Cppcheck `unusedFunction` on planned Day 3 API

**Status:** Active (Day 2)
**Rule:** Cppcheck generic check (not a MISRA rule itself)
**Reason:** `fsm_event_name` (in `fsm.c`) and `wd_recovery` (in `watchdog.c`) are public API declared in their headers but not yet called in `main.c`. They are planned for Day 3 fault-injection tests and recovery-path tests. Removing them now would delete planned functionality.
**Scope:** `unusedFunction` on `src/fsm.c` and `src/watchdog.c` only
**Review:** Day 3 — will be called by fault-injection tests. Remove suppress lines from Makefile once called.

---

## D-003: `misra-c2012-8.7` and `staticFunction` on accessor functions

**Status:** Active (Day 2)
**Rule:** MISRA C:2012 Rule 8.7 (functions referenced in only one TU should have internal linkage); Cppcheck `staticFunction`
**Reason:** `mq_count` (in `msg_queue.c`) and `rb_count` (in `ring_buffer.c`) are accessors declared in their respective public headers. They are part of the module's public API even though the current `main.c` does not call them directly — they are called internally by `mq_send`/`mq_receive` and `rb_push`/`rb_pop`, and will be called externally by Day 3 tests. Making them `static` would break API symmetry with `log_count` and violate the module's contract.
**Scope:** `staticFunction` and `misra-c2012-8.7` on `src/msg_queue.c` and `src/ring_buffer.c` only
**Review:** Day 3 — external callers in tests will naturally satisfy the rule. Remove suppress lines once called externally.