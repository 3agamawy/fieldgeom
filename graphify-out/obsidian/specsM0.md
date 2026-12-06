---
source_file: "docs/specs/M0.md"
type: "document"
community: "Brief, Phases and Plan"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Brief_Phases_and_Plan
---

# specs/M0.md

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [docs/specs/M0.md](vscode://file/C:/Users/3agamawy/fieldgeom/docs/specs/M0.md) · 68 lines

Recent commits:

- 2026-12-03 · `453721d` · Record M0 outcome and update the task list
- 2026-12-03 · `2f62ad7` · Add M0 and M1 specifications and the test plan

### Full text

#### M0 specification: repository, build, test runner, benchmark harness

**Status: built.** M0 is the only milestone the brief authorizes before the approval gate.

##### Scope

| Item | What exists after M0 |
|---|---|
| Build | CMake project, C++20, Ninja, presets for MSVC (`default`) and clang-cl (`clang-cl`) |
| Library | `fieldgeom` static library with one header and one source file (version only) |
| Test runner | GoogleTest through CTest, one trivial passing test |
| Benchmark harness | `fg_bench` executable: registry, runner, JSON output, peak memory. No benchmarks registered yet. The harness has its own unit tests |
| Formatting | `.clang-format`, applied to every source file |
| Entry point | `tools/build.ps1` finds the compiler, configures, builds and tests in one command |

Not in M0: any geometry, the CLI, the Python bindings, continuous integration.

##### Layout

```
CMakeLists.txt  CMakePresets.json  .clang-format
cmake/            compiler flags
include/fieldgeom/  public headers       src/      library sources
tests/            unit and property tests
bench/            benchmark harness and, later, benchmarks
tools/            build script, reference helpers
docs/             brief, architecture, specs, decisions, open questions, refs
```

##### Compiler settings

- C++20, no compiler extensions.
- Warnings are errors: `/W4 /WX /permissive-` on MSVC and clang-cl.
- Floating point: `/fp:precise`, and on clang-cl also `-ffp-contract=off`. No fast-math anywhere.
  Interval arithmetic in M1 depends on this, and an M1 test will detect a violation.

##### Benchmark harness contract

- A benchmark is a named function registered with the harness. It receives a context and reports
  named numbers.
- Every result records time **and** accuracy fields (error against a reference, reported bound),
  because the brief requires comparisons at equal accuracy. A benchmark without an accuracy field
  must say so explicitly.
- Output is one JSON document: schema version, build information (compiler, build type), and a
  list of results. With no benchmarks registered the list is empty. The file goes to
  `bench-results/`, which git ignores.

##### Pass criteria

1. From a clean checkout, `./tools/build.ps1` configures, builds and runs the tests with exit
   code 0, with no warnings.
2. `ctest` reports every test passed.
3. `./tools/build.ps1 -Bench` writes a JSON file that parses and contains an empty result list.
4. The same holds for the `clang-cl` preset.
5. `clang-format --dry-run --Werror` reports no changes on the source files.

##### Measured outcome (2026-12-03, commit `4cb9d66`)

Run on the machine described in `ENVIRONMENT.md`, from a clean build directory each time:

| Command | Compiler | Tests | Warnings | Format check | Benchmark document |
|---|---|---|---|---|---|
| `./tools/build.ps1 -Clean -Format -Bench` | MSVC 19.37.32825 | 6 of 6 passed | none (`/W4 /WX`) | clean, 7 files | written, empty result list |
| `./tools/build.ps1 -Preset clang-cl -Clean -Format -Bench` | clang-cl 16.0.5 | 6 of 6 passed | none (`/W4 /WX`) | clean, 7 files | written, empty result list |

The six tests are the version smoke test, the empty-harness check and four unit tests of the
harness. All five pass criteria are met. The first configure downloads the GoogleTest archive
(about 0.9 MB), so it needs network access once.
<!-- context:end -->

## Connections
- [[Benchmark harness contract every result records time and accuracy fields, in one JSON document]] - `references` [EXTRACTED]
- [[Compiler settings C++20, warnings as errors (W4 WX permissive-), fpprecise, no fast-math]] - `references` [EXTRACTED]
- [[M0 measured outcome (2026-12-03, commit 4cb9d66) 6 of 6 tests on MSVC and on clang-cl, no warnings]] - `references` [EXTRACTED]
- [[M0 pass criteria a clean build and passing tests on both presets, an empty benchmark document, the format check]] - `references` [EXTRACTED]
- [[M0 scope CMake project, static library, GoogleTest through CTest, the fg_bench harness, formatting, toolsbuild.ps1]] - `references` [EXTRACTED]
- [[P0 repo, build, test runner, benchmark harness (was M0)]] - `references` [INFERRED]

#graphify/document #graphify/EXTRACTED #community/Brief_Phases_and_Plan