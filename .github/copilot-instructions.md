# Instructions for GitHub Copilot

Wallet10 is an open-source loyalty card app for **BlackBerry 10** (Cascades, Qt 4.8, GCC 4.8). Read `docs/ARCHITECTURE.md` before starting.

## Hard constraints

- `core/` must compile with **GCC 4.8 in C++11 mode** and must not include Qt, BB10 or platform headers. Use C++11 language features only, but limit the standard library to what C++03 provides.
  - Do not use C++14 or later, `std::array`, `<unordered_map>`/`<unordered_set>`, smart pointers other than `std::auto_ptr`, `std::to_string`, `<thread>`, `<regex>`, generic lambdas, `auto` return type deduction, digit separators, or other C++11+ library facilities.
  - Compile core C++ with `-fno-exceptions -fno-rtti`. Do not use `throw`, `try`/`catch`, `dynamic_cast`, or `typeid`; return a result struct or bool + error code instead.
  - Prefer `<stdint.h>` types, `std::string` (UTF-8), and `std::vector`.
  - Every public header has an include guard `WALLET_<NAME>_H` and `// SPDX-License-Identifier: MIT` on the first line.
- New `core/src/*.cpp` files must also be added to `core/CMakeLists.txt` (`core.pri` picks them up by wildcard). New test files go in `tests/` and into `tests/CMakeLists.txt`.
- `app/` is BB10-only (Cascades QML + C++, qmake). It cannot be built in CI. When changing it, keep to BB10 Native SDK 10.3 APIs, list the manual test steps in the PR, and do not invent APIs – link the BB10 API reference you relied on.
- Do not add dependencies without discussing in the issue first. Vendored code goes into `third_party/<name>/` with its license file.

## Workflow

- Start bug fixes and features in `core/` with failing doctest tests. Encoder tests must assert complete module patterns.
- Run before pushing:
  ```sh
  cmake -S . -B build && cmake --build build && ctest --test-dir build --output-on-failure
  ```
- Keep PRs small and focused on the issue. Fill in the PR template. Do not touch unrelated files.
- Code style: 4 spaces, `camelCase` functions, `PascalCase` types, members without prefixes, namespace `wallet`.
