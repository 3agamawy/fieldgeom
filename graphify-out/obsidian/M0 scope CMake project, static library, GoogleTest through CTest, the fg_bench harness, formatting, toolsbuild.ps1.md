---
source_file: "docs/specs/M0.md"
type: "concept"
community: "Brief, Phases and Plan"
location: "L5"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Brief_Phases_and_Plan
---

# M0 scope: CMake project, static library, GoogleTest through CTest, the fg_bench harness, formatting, tools/build.ps1

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[specsM0|docs/specs/M0.md]] › M0 specification: repository, build, test runner, benchmark harness
> **Scope**
>
> | Item | What exists after M0 |
> |---|---|
> | Build | CMake project, C++20, Ninja, presets for MSVC (`default`) and clang-cl (`clang-cl`) |
> | Library | `fieldgeom` static library with one header and one source file (version only) |
> | Test runner | GoogleTest through CTest, one trivial passing test |
> | Benchmark harness | `fg_bench` executable: registry, runner, JSON output, peak memory. No benchmarks registered yet. The harness has its own unit tests |
> | Formatting | `.clang-format`, applied to every source file |
> | Entry point | `tools/build.ps1` finds the compiler, configures, builds and tests in one command |
>
> Not in M0: any geometry, the CLI, the Python bindings, continuous integration.
>

Open in VS Code: [docs/specs/M0.md:5](vscode://file/C:/Users/3agamawy/fieldgeom/docs/specs/M0.md:5)
<!-- context:end -->

## Connections
- [[GoogleTest 1.18.0 (BSD-3-Clause, tests only)]] - `references` [INFERRED]
- [[Milestones M0 to M7]] - `references` [INFERRED]
- [[build.ps1]] - `references` [EXTRACTED]
- [[specsM0]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Brief_Phases_and_Plan