# TinyRT MISRA Deviations

A deviation is a documented, justified departure from a MISRA rule.
Each deviation has an ID, a reason, a scope, and a review plan.

---

## D-001: `<stdio.h>` used in `src/platform.c`

**Status:** Planned (will be introduced Day 2 when `platform.c` is created)
**Rule:** MISRA C:2012 Rule 21.6 (standard library input/output functions shall not be used)
**Reason:** `platform.c` is the only file in the project allowed to do I/O — simulated clock output and log file writes. It is deliberately isolated from the logic modules (ring buffer, sensor sim, scheduler, FSM) so the logic stays platform-independent. This is the classic "platform abstraction layer" pattern.
**Scope:** `src/platform.c` only
**Review:** Permanent by design; any I/O outside `platform.c` will be a new deviation, not covered by D-001.

---

## D-002: Cppcheck `unusedFunction` and `staticFunction` suppressed

**Status:** Active (Day 1)
**Rule:** Cppcheck generic style checks (not MISRA rules themselves)
**Reason:** `rb_init`, `rb_push`, `rb_pop`, `rb_count` are the public API of the ring buffer module. Cppcheck sees no caller because `src/main.c` is still a stub. Once Day 2's `main.c` integrates the modules, these will be called and the warnings disappear naturally.
**Scope:** `unusedFunction`, `staticFunction` project-wide (for now)
**Review:** Must be re-evaluated Day 2. If still flagged after integration, either (a) real dead code exists and should be removed, or (b) the suppress stays but is re-justified in `misra_report.md`.

---

## D-003: `misra-c2012-8.7` suppressed on `ring_buffer.c` public API

**Status:** Active (Day 1)
**Rule:** MISRA C:2012 Rule 8.7 (functions/objects referenced in only one TU should have internal linkage)
**Reason:** `rb_init`, `rb_push`, `rb_pop` are declared in `inc/ring_buffer.h` and intended for use by other translation units (tests, `main.c`, future monitor task). Cppcheck sees no caller yet because `src/main.c` is a stub. The rule is correctly fired but the conclusion ("make them static") would be wrong — they are deliberately public API.
**Scope:** `misra-c2012-8.7` on `src/ring_buffer.c` only (suppression is scoped to this file so the rule keeps working elsewhere)
**Review:** Remove this suppression line from the Makefile once Day 2 integration calls these functions. Verify `make misra` still passes.