---
source_file: "bench/main.cpp"
type: "code"
community: "Benchmark Build and Tests"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Benchmark_Build_and_Tests
---

# bench/main.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [bench/main.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/bench/main.cpp) · 7 lines

Recent commits:

- 2026-12-03 · `f643d8e` · Build M0: CMake skeleton, test runner and empty benchmark harness

> [!abstract]- Full source (7 lines)
> ```cpp
> #include "harness.h"
>
> int main(int argc, char** argv) {
>   fg::bench::Registry registry;
>   // Benchmarks are added here, one registry.add(...) call each. None exist in M0.
>   return fg::bench::run(registry, argc, argv);
> }
> ```
<!-- context:end -->

## Connections
- [[Test bench.empty_harness with a filter that matches nothing the harness still writes a valid document]] - `references` [INFERRED]
- [[harness.h]] - `imports` [EXTRACTED]
- [[main()_1]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Benchmark_Build_and_Tests