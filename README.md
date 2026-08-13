
# Device Control FSM (C++)
## Overview

This project implements a **deterministic, safety-oriented Finite State Machine (FSM)** that models the **control logic of a medical device subsystem**.

The focus is on **correctness, fault containment, and testability**, rather than hardware drivers, UI, or networking.
The architecture enforces strict separation between **pure control logic**, **system orchestration**, and **infrastructure**, ensuring predictable behavior and auditability.

---

## Project Scope

### In Scope

* Deterministic modeling of a device lifecycle using an FSM
* Explicit definition of **states** and **events**
* Table-driven enforcement of **legal state transitions**
* Safe rejection of illegal events
* Fault handling and controlled recovery
* Explicit shutdown semantics
* Dependency-free unit verification
* Clear separation of:

  * control logic
  * infrastructure
  * orchestration

### Out of Scope (By Design)

* Hardware drivers or sensor integration
* RTOS or interrupt handling
* UI / GUI
* Networking or IPC
* Persistence or databases
* Hard real-time guarantees

These are intentionally excluded to keep the control logic **deterministic, auditable, and testable**.

---

## Core Safety Property

> **Illegal states are unrepresentable by construction.**

This is enforced by:

* A closed set of states
* A canonical set of events
* A single transition table defining all legal behavior
* Deterministic rejection of invalid events

---

## Directory Structure & Responsibilities

```
device-control-fsm/
├── include/     # Contracts (WHAT the system guarantees)
├── src/         # Implementation (HOW the system works)
├── tests/       # Verification (PROOF of correctness)
├── CMakeLists.txt
└── README.md
```

---

## `include/` — Contracts

Defines **interfaces and invariants only**.
No behavior, no OS interaction, no side effects.

### `include/common/`

Shared low-level types.

* `Types.h` – standardized system types (e.g., timestamps)

---

### `include/fsm/`

Pure control logic contracts.

* `State.h` – canonical list of device states
* `Event.h` – canonical list of external stimuli
* `Transition.h` – definition of legal transitions
* `StateMachine.h` – FSM interface

**Key rule:**
FSM headers have **no dependencies on logging, timing, or OS APIs**.

---

### `include/controller/`

System orchestration contracts.

* `DeviceController.h` – owns the FSM and defines lifecycle entry point

---

### `include/infra/`

Infrastructure contracts.

* `Logger.h` – logging abstraction
* `Timer.h` – time abstraction

The FSM never depends on infrastructure.

---

## `src/` — Implementation

Contains all executable behavior.

### `src/fsm/`

**Deterministic control engine**

* `Transition.cpp` – the single source of truth (transition table)
* `StateMachine.cpp` – applies transitions, ignores illegal events

No logging, no timing, no OS calls.

---

### `src/controller/`

**System orchestration**

* `DeviceController.cpp`

  * Owns the FSM instance
  * Converts real-world stimuli into FSM events
  * Observes state changes
  * Logs transitions
  * Demonstrates runtime scenarios

All side effects live here.

---

### `src/infra/`

**Platform interaction**

* `Logger.cpp` – thread-safe logging
* `Timer.cpp` – wraps `std::chrono`

---

### `src/main.cpp`

Process entry point.

* Instantiates the controller
* Transfers control
* Contains no business logic

---

## `tests/` — Verification

**Purpose:** Validate behavior contracts, not implementation details.

* `test_main.cpp`

  * Dependency-free test harness (`<cassert>`)
  * Tests FSM directly
  * Excludes controller and infrastructure

This proves the FSM can be **built and verified in isolation**.

---

## End-to-End Workflow

### 1. System Boot

```
main()
 → DeviceController::run()
 → FSM initialized in Init state
```

---

### 2. External Stimulus

Example:

```
User presses Start
```

Controller converts this into:

```cpp
fsm.handleEvent({ EventType::Start });
```

---

### 3. FSM Evaluation

Inside the FSM:

1. Current state is read
2. Transition table is queried
3. If a rule exists → transition applied
4. If no rule exists → event ignored

FSM remains silent and deterministic.

---

### 4. Observation & Logging

The controller compares:

```
previous_state vs current_state
```

* State changed → transition logged
* No change → illegal/ignored event logged

FSM does not know logging exists.

---

### 5. Fault Handling

* `Timeout` or `FaultDetected` transitions to `Fault`
* Recovery requires explicit `Reset`
* No implicit recovery paths

---

### 6. Shutdown or Recovery

* `Reset` → reboot to `Init`
* `Stop` → controlled shutdown (where permitted)

All behavior is explicit.

---

### 7. Offline Verification

Tests:

* Instantiate FSM directly
* Inject events
* Assert resulting state

This validates determinism and safety without system dependencies.

---

## Build Instructions

### Requirements

* CMake ≥ 3.16
* C++17 compiler
* Windows (MSVC) or Linux/macOS (GCC/Clang)

### Build

```bash
mkdir build
cd build
cmake ..
cmake --build .
```

### Run Application

```bash
./device_fsm          # Linux/macOS
Debug\device_fsm.exe  # Windows
```

### Run Unit Tests

```bash
./unit_tests          # Linux/macOS
Debug\unit_tests.exe  # Windows
```

---

## Why This Architecture

* Deterministic behavior
* Explicit fault containment
* Clear ownership boundaries
* Testability by construction
* Suitable for safety-critical and regulated environments
