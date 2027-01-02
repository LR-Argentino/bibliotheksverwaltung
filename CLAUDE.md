# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## Project

Desktop application for the staff of a small library: manage books and members, book loans and returns, show a daily report. C++20, Qt 6 Widgets, data in binary files. Targets are macOS and Windows; both run in CI.

## Learning mode (important)

This is a learning project: **the user writes the code**. The full rules are in `openspec/config.yaml` (`operations.apply.guidance`). In short:

- Explain the concepts a task needs first (what, why here, alternatives) with 1–3 verified links to official docs, ask 2–3 comprehension questions, and wait for the answers before giving implementation steps or test cases.
- Then explain the task, suggest test cases, and review the user's code. Write production code only when explicitly asked, and then explain it line by line.
- One task at a time, then stop and wait.
- Test first. A bug gets a failing test that proves it before the fix.

## Mandatory standards (very important)

Follow both in every explanation, design, review and piece of code. In reviews, name the rule that is violated (e.g. "C.2", "PFL 3.3") and link to it.

- **[C++ Core Guidelines](https://isocpp.github.io/CppCoreGuidelines/CppCoreGuidelines)** for all C++ code. For naming and formatting, the conventions below take precedence.
- **[The Pitchfork Layout (PFL)](https://joholl.github.io/pitchfork-website/#intro)** for where files and folders go. Do not add new top-level folders outside PFL. Public headers go in `include/`, sources and private headers in `src/`; subfolders mirror the namespace in both.

Layout decisions, with reasons in the `adopt-pitchfork-layout` OpenSpec change:

- `libs/core/` and `libs/app/` are submodules; do not create a top-level `src/` or `include/`.
- No source files directly in `src/` or `include/`: the path follows the namespace (`bib::Book` → `src/bib/Book.cpp`, `bib::app::MainWindow` → `src/bib/app/MainWindow.cpp`).
- Tests stay in the top-level `tests/`, scripts in `tools/`, build results only in `build/<configuration>/`.

## Commands

Requires CMake ≥ 4.0, Ninja, Clang and Qt 6 (`brew install qtbase`). Configuring downloads utf8proc and GoogleTest; `-DBIB_BUILD_TESTS=OFF` skips GoogleTest.

```bash
# Configure as in CI (Debug, ASan + UBSan, coverage)
cmake -S . -B build/debug -G Ninja -DCMAKE_BUILD_TYPE=Debug -DCMAKE_CXX_COMPILER=clang++ \
  -DBIB_ENABLE_SANITIZERS=ON -DBIB_ENABLE_COVERAGE=ON
cmake --build build/debug

# Tests by level (unit, integration, e2e)
ctest --test-dir build/debug -L '^unit$' --output-on-failure

# Single test (Suite.Name)
ctest --test-dir build/debug -R '^BookTest\.IsLentAfterLendTo$' --output-on-failure

# Line coverage of libs/core/, fails below 80 % (needs BIB_ENABLE_COVERAGE=ON; runs the tests itself)
bash tools/coverage.sh build/debug 80

# Run the app (macOS)
open build/debug/libs/app/bibliotheksverwaltung.app
```

There is no linter or formatter configured.

## Architecture

Three layers, each using only the one directly below: presentation (Qt, `libs/app/`) → application logic → persistence. The lower two form the static library `bib_core` (`libs/core/`), which **must stay free of Qt**; app and tests link it.

Both are implemented and specified in `openspec/specs/`: `libs/core/` holds domain types, validation, binary storage, repositories and `LibraryService`; `libs/app/` holds `MainWindow`, the views, dialogs and table models (spec `desktop-ui`). Further tests are planned in `openspec/changes/add-application-tests/`. Rules for both:

- `LibraryService` is the UI's only entry point to the logic, with one function per use case. The UI contains no logic, validation or error wording of its own; messages come from `Result` and `FieldError`.
- Every operation returns `Result<T>`; `value()` is set only when `code()` is `Ok`. Unexpected exceptions are converted to `InternalError` in one central place.
- `std::string` (UTF-8) ↔ `QString` conversion happens only in `libs/app/`.
- `LibraryService` receives `IStorage` and a clock from outside, so tests can use `MemoryStorage`, `FailingStorage` and fixed times. `BinaryStorage` is the real implementation.
- Repositories use `std::vector` sorted by ID with binary search; `std::map` and `std::unordered_map` were deliberately rejected.
- Field rules (non-empty title, ISBN check digit, ...) belong only in `Validator`, not in constructors. `BookInput` and `MemberInput` hold raw, unchecked text.
- `Book` status is derived from `borrowerId` (0 = available), never stored separately.
- Third-party libraries are allowed. Prefer a suitable existing library over hand-written code and record the choice in the relevant `design.md`. `bib_core` still must not depend on Qt.

## OpenSpec workflow

Work is planned in `openspec/`: `specs/` holds the specs of completed changes, `changes/<name>/` the proposal, design, spec deltas and `tasks.md` of open ones. Order: `add-domain-validation-storage` → `add-library-services` → `add-desktop-ui` → `add-application-tests`.

- `tasks.md` checkboxes show the current progress.
- Read the "Offene Entscheidungen" table (OE-x.y) in the relevant `design.md` before proposing a design; most questions are already decided there.
- Artifacts are written in German; structural headings and SHALL/MUST stay English. UI message texts are fixed in the specs and must be used verbatim.

## Conventions

- Identifiers are English; comments and script output are German.
- Headers live in `libs/core/include/bib/`, sources in `libs/core/src/bib/`, one PascalCase file per type, namespace `bib`, 4-space indentation. Include as `"bib/Book.hpp"`.
- `class` when there is an invariant (private fields ending in `_`, getters named after the field: `title()`), otherwise `struct`.
- New files must be added by hand to `libs/core/CMakeLists.txt`, `libs/app/CMakeLists.txt` or `tests/CMakeLists.txt`.
- Tests are named `<Name>Test.cpp`: GoogleTest for unit and integration, Qt Test for e2e (runs with `QT_QPA_PLATFORM=offscreen`).
- Every test needs a CTest label (`unit`, `integration`, `e2e`), otherwise CI skips it. The planned load test intentionally gets none of these. With the first integration test, change that CI step to `--no-tests=error`.
- Each change gets its own feature branch and reaches `master` only by pull request with green CI. CI runs on push only.
