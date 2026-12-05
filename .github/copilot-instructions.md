# Instructions for GitHub Copilot

BB Loyalty is an open-source loyalty card app for **BlackBerry 10** (Cascades, Qt 4.8, GCC 4.8). Read `docs/ARCHITECTURE.md` before starting.

## Hard constraints

- `core/` must compile with **GCC 4.8 in C++11 mode** and must not include Qt, BB10 or platform headers.
  - Do not use: C++14 or later, `std::make_unique`, `std::optional`, `std::string_view`, `<regex>`, generic lambdas, `auto` return type deduction, digit separators.
  - Prefer `<stdint.h>` types, `std::string` (UTF-8), `std::vector`. No exceptions across public APIs: return a result struct / bool + error code.
  - Every public header has an include guard `LOYALTY_<NAME>_H` and `// SPDX-License-Identifier: MIT` on the first line.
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
- Code style: 4 spaces, `camelCase` functions, `PascalCase` types, members without prefixes, namespace `loyalty`.
