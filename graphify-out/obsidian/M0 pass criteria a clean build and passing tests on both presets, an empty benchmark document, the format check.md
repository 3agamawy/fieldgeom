---
source_file: "docs/specs/M0.md"
type: "concept"
community: "Benchmark Build and Tests"
location: "L48"
tags:
  - graphify/concept
  - graphify/INFERRED
  - community/Benchmark_Build_and_Tests
---

# M0 pass criteria: a clean build and passing tests on both presets, an empty benchmark document, the format check

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[specsM0|docs/specs/M0.md]] › M0 specification: repository, build, test runner, benchmark harness
> **Pass criteria**
>
> 1. From a clean checkout, `./tools/build.ps1` configures, builds and runs the tests with exit
>    code 0, with no warnings.
> 2. `ctest` reports every test passed.
> 3. `./tools/build.ps1 -Bench` writes a JSON file that parses and contains an empty result list.
> 4. The same holds for the `clang-cl` preset.
> 5. `clang-format --dry-run --Werror` reports no changes on the source files.
>

Open in VS Code: [docs/specs/M0.md:48](vscode://file/C:/Users/3agamawy/fieldgeom/docs/specs/M0.md:48)
<!-- context:end -->

## Connections
- [[Test bench.empty_harness with a filter that matches nothing the harness still writes a valid document]] - `references` [INFERRED]
- [[bench_harness_test.cpp]] - `implements` [INFERRED]
- [[smoke_test.cpp]] - `implements` [INFERRED]
- [[specsM0]] - `references` [EXTRACTED]

#graphify/concept #graphify/INFERRED #community/Benchmark_Build_and_Tests