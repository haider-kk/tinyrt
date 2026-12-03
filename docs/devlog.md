## MISRA workflow on Day 1

## Environment
- WSL2 Ubuntu
- gcc version: (paste from `gcc --version`)
- cppcheck version: (paste)
- MISRA addon: /usr/share/cppcheck/addons/misra.py

## ring_buffer

### Concept
A ring buffer uses head/tail indices on a fixed array. Full and empty both look like head == tail, so I use "sacrifice one slot": capacity N holds at most N-1 items. Full when count == N-1, empty when count == 0.

### Design decisions
- Option A (sacrifice slot) over Option B (extra count variable): no extra memory, and it's the pattern the skeleton suggested.
- Distinct status codes (RB_ERR_FULL / RB_ERR_EMPTY / RB_ERR_NULL) so callers cannot ignore errors.
- rb_count() returns 0 for NULL pointer — safe query API.

### MISRA violations & fixes
| Rule | Symptom | Fix |
|---|---|---|
| (fill in after 9c) | | |

### Tests
- push_pop, empty_reject, full_reject, null_args, wrap_around
- Verifies REQ-03, REQ-04

### Interview one-liner
"The full/empty ambiguity of a ring buffer is solved by sacrificing one slot; every boundary case has its own status code so callers cannot ignore errors."

First `make misra` run reported three categories:

1. **Cppcheck style (`unusedFunction`, `staticFunction`)** — functions not called anywhere because `main.c` was a stub. Not a code bug; a project-state artifact. Suppressed with D-002, revisit after Day 2.
2. **`misra-c2012-15.5` (single return)** — real rule I chose to comply with, not deviate. Refactored `rb_init`, `rb_count`, `rb_push`, `rb_pop` to single-return pattern with `status` variable and `if/else if/else`.
3. **`misra-c2012-8.7` (internal linkage)** — same temporary artifact as (1). Suppressed scoped to `ring_buffer.c` only (D-003), revisit after Day 2.

Decision I made on 15.5: comply rather than deviate. Reason: early in the project, short functions, easy to refactor to single-return, and demonstrates discipline to an interviewer reading the diff.

Interview angle: "I distinguished between (a) violations that reflect real rule non-compliance and (b) violations that reflect a temporary project state. The first kind I fixed; the second kind I suppressed *with a documented deviation and a revisit plan*. Suppressing without documenting would be the bad pattern — the report would look clean but the reasoning would be invisible."

Day 1 done. CI green. Total time: 2.5 hours.

## Day 2
- Implemented platform, msg_queue, scheduler, fsm, logger, watchdog.
- Integrated into main.c running for 60 simulated seconds.
- Fixed scheduler test (expected 10 runs, not 11).
- CI is green.


## Day 3
- **Modules Built:** `sensor_sim` (LCG + fault injection), `config.h`, updated `main.c` for fault scenario.
- **Sanitizers:** Fixed memory/UB issues; passes ASan and UBSan cleanly.
- **Coverage:** Achieved >80% coverage on all logic modules (Scheduler and FSM are ~100%).
- **MISRA:** Fixed Rule 10.8 (signed/unsigned math) in `sensor_sim.c` by using bitwise masking (`& 0x3FU`). Documented as D-004.
- **Emergent Behavior:** The simulation successfully detects the injected fault, transitions to FAILSAFE, and logs deadline misses caused by `stdout` printing delays.

