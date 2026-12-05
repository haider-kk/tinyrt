# TinyRT: A MISRA-Aware Embedded Simulator

## Overview
TinyRT is a simulated embedded system written in C99 that demonstrates scheduling, state machines, fault injection, and safety-critical coding discipline. It requires no hardware to run. 

It simulates a drone controller that reads sensors (battery, temperature), runs a fixed-priority scheduler, monitors for faults (like impossible sensor spikes), and transitions a fail-safe state machine when things go wrong.

## Features
- **Fixed-Priority Cooperative Scheduler:** Runs tasks with deterministic periods and priorities while tracking deadline misses.
- **Platform Abstraction Layer:** Simulated clock and isolated output, making the code portable to real hardware.
- **Deterministic Sensor Simulator:** Injects faults (STUCK, SPIKE, DRIFT) using a custom Linear Congruential Generator (LCG) — no `rand()`.
- **Fail-Safe State Machine:** Defensive default state with guaranteed transitions to `FAILSAFE` on any fault.
- **Watchdog:** Monitors task heartbeats and triggers a fault if a task hangs.
- **Event Logger:** Fixed-size wrap-around log to record state changes and faults without dynamic memory.

## Engineering Standards
- **Language:** C99
- **Memory:** No dynamic allocation (`malloc`, `free`, etc. are banned).
- **Safety:** No recursion, no `goto`, all functions use single-return.
- **Static Analysis:** Cppcheck with MISRA C:2012 addon. Zero unexplained violations.
- **Testing:** Unit tests for all modules, plus fault-injection integration tests.
- **Sanitizers:** Passes AddressSanitizer and UBSan with zero errors.

## How to Build and Run

1. **Build the simulator:**
   ```bash
   make all
   ./build/tinyrt


## Traceability
Every requirement (REQ-01 to REQ-18) is mapped to an automated test. See [docs/traceability.md](docs/traceability.md) for the full matrix.