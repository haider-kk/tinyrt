# TinyRT MISRA Deviations

A deviation is a documented, justified departure from a MISRA rule.
Each deviation has an ID, a reason, a scope, and a review plan.

---

## D-001: `<stdio.h>` used in `src/platform.c`

**Status:** Active (Day 2)
**Rule:** MISRA C:2012 Rule 21.6 (standard library I/O functions shall not be used)
**Reason:** `platform.c` is the only file allowed to do I/O — simulated clock output and log file writes. It is deliberately isolated from the logic modules so the logic stays platform-independent. Classic platform abstraction layer pattern.
**Scope:** `src/platform.c` only (suppression is scoped to this file in Makefile)
**Review:** Permanent by design. Any I/O outside `platform.c` will be a new deviation.

---

## D-002: Cppcheck `unusedFunction` on planned API

**Status:** Active (Day 2)
**Rule:** Cppcheck generic check (not a MISRA rule itself)
**Reason:** `fsm_event_name` (in `fsm.c`) and `wd_recovery` (in `watchdog.c`) are public API declared in their headers but not yet called in `main.c`. They are planned for future debug commands. Removing them now would delete planned functionality.
**Scope:** `unusedFunction` on `src/fsm.c` and `src/watchdog.c` only
**Review:** Day 5 — if still unused, we may remove them.

---

## D-003: `misra-c2012-8.7` and `staticFunction` on accessors

**Status:** Active (Day 2)
**Rule:** MISRA C:2012 Rule 8.7 (functions referenced in only one TU should have internal linkage); Cppcheck `staticFunction`
**Reason:** `mq_count` (in `msg_queue.c`) and `rb_count` (in `ring_buffer.c`) are accessors declared in their public headers. Making them `static` would break API symmetry with `log_count` and violate the module's contract.
**Scope:** `staticFunction` and `misra-c2012-8.7` on `src/msg_queue.c` and `src/ring_buffer.c` only
**Review:** Day 5 — will be called by future integration tests.

---

## D-004: Rule 10.8 (Signed/Unsigned cast) in `sensor_sim.c`

**Status:** Closed (Day 3)
**Rule:** MISRA C:2012 Rule 10.8 (casting between signed and unsigned types)
**Reason:** The LCG generator returns a `uint32_t`. We needed to cast it to `int32_t` to generate a baseline sensor value. 
**Resolution:** Fixed by bitwise-ANDing the unsigned value with `0x3FU` to prove to Cppcheck that the value fits safely within an `int32_t` before casting.