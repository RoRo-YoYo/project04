# nuPython Source-Level Debugger (Project 04)

Implementation of a source-level debugger for **nuPython**, a subset of Python.

This project focuses on implementing the `Debugger` class (`debugger.h` and `debugger.cpp`) to control execution of a nuPython program graph using a provided interpreter.

---

## Scope of This Project

This implementation includes:

- Step-by-step execution of nuPython statements
- Run-until-breakpoint execution
- Breakpoint management
- Memory inspection
- Variable inspection
- Debugger state tracking
- Support for `if`, `elif`, and `else` statements
- Memory-safe implementation (Valgrind clean)

Only the following files were implemented:
- `debugger.h`
- `debugger.cpp`

No modifications were made to `main.cpp`.

---

## Supported Debugger Commands

### Execution
- `s` — execute current statement (step)
- `r` — run until breakpoint, error, or program completion
- `w` — show next line to execute
- `ss` — show debugger state (Loaded / Running / Completed)
- `q` — quit debugger

### Breakpoints
- `b n` — set breakpoint at line `n`
- `rb n` — remove breakpoint at line `n`
- `lb` — list all breakpoints (ascending order)
- `cb` — clear all breakpoints

### Inspection
- `p varname` — print variable value and type
- `sm` — show memory contents
- `pg` — print program graph

---

## Execution Model

- Maintains a pointer to the **current statement**
- Uses `execute()` from the provided interpreter
- Temporarily unlinks and relinks the program graph to execute one statement at a time
- Transitions between debugger states:
  - **Loaded**
  - **Running**
  - **Completed**

If a semantic error occurs during execution, the debugger transitions to `Completed` state while allowing further inspection.

---

## Technical Requirements Implemented

- Breakpoints stored and managed via internal data structure
- Proper handling of interpreter return values
- Conditional execution support using `execute_expr()` for `if` statements
- Correct restoration of program graph pointers
- Freed all allocated memory (including RAM values returned by interpreter functions)
- No memory leaks (verified with Valgrind)

---

## Build & Run

