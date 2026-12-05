# ADR-0002: Keep business logic in a portable C++11 core

- Status: accepted (2026-12-05)

## Context
The BB10 toolchain (qcc / GCC 4.8, Qt 4.8, Cascades) only exists on developer machines. We want CI, unit tests and contributions
(including from GitHub Copilot) to work without it.

## Decision
- All non-UI logic lives in `core/`, written using C++11 language features compatible with GCC 4.8, without Qt or BB10 headers. Its C++ standard-library use is limited to facilities available in C++03.
- Core C++ is compiled without exceptions or RTTI; do not use `throw`, `try`/`catch`, `dynamic_cast`, or `typeid`.
- Avoid C++11-and-later standard-library facilities, including `<array>`, `<unordered_map>`, `<unordered_set>`, smart pointers other than `std::auto_ptr`, `std::to_string`, `<thread>`, and `<regex>`.
- `core/` is built with CMake for desktop tests and included in the BB10 app through `core/core.pri`.
- Tests use doctest (header-only, supports GCC 4.8).
- CI compiles the core with GCC 4.8 in addition to a modern compiler.

## Consequences
- + Encoders, validation and backup format are unit-tested on every PR.
- − Small amount of glue to convert between `std::string` and `QString`.
- − Must avoid C++14+ features and GCC 4.8 library gaps (e.g. `<regex>`).
