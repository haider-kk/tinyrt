# TinyRT MISRA Policy

Language: C99. Compiler flags: -std=c99 -Wall -Wextra -Wpedantic -Wconversion -Werror.
Static analysis: Cppcheck with --addon=misra.

## Types
- Fixed-width integers only for stored data: uint8_t, uint16_t, uint32_t, int32_t.
- Unsigned constants end in U.
- No bare `int` for stored data (stack temporaries in tests are OK).

## Control flow
- Braces on every if/else/for/while body, even single-line (Rule 15.6).
- Every if-else-if chain ends with else (Rule 15.7).
- Every switch has default (Rule 16.4) and every case ends with break (Rule 16.3).
- Single return at end of each function (Rule 15.5, advisory, we comply).

## Operators
- Explicit parentheses for precedence (Rule 12.1).
- Never depend on evaluation order (Rule 13.2).

## Prohibited
- Dynamic memory: no malloc, calloc, realloc, free (Rule 21.3).
- No recursion (Rule 17.2).
- No goto (Rule 15.1).
- No rand()/srand() — use own LCG (Rule 21.x family).
- No stdio.h outside platform.c (Rule 21.6, deviation D-001).

## Return values
- Never ignore a return value (Rule 17.7). If intentionally ignored, cast to (void) with a comment.

## Linkage and scope
- static for functions/variables used in one file only (Rules 8.7, 8.9).
- Initialize every variable (Rule 9.1).

## Exclusions
- tests/ directory is excluded from MISRA check (tests use stdio and macros legitimately).
- src/platform.c carries documented deviation D-001 for stdio.h.

## Workflow
1. Write code to MISRA style from the start.
2. Run make misra after each module.
3. Categorize violations: real (fix) vs project-state artifact (suppress + deviation with revisit plan).
4. Every suppression goes into docs/deviations.md with an ID, reason, scope, review.
5. Zero unexplained violations at each Day's end.