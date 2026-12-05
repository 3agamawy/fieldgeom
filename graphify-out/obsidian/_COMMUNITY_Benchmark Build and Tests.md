---
type: community
members: 19
---

# Benchmark Build and Tests

**Members:** 19 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:

- names from outside the repository: 6
- [[benchCMakeLists.txt|bench/CMakeLists.txt]]: 4
- [[CMakeLists.txt|CMakeLists.txt]]: 2
- [[benchmain.cpp|bench/main.cpp]]: 2
- [[specsM0|docs/specs/M0.md]]: 2
- [[bench_harness_test.cpp|tests/bench_harness_test.cpp]]: 2
- [[docsDECISIONS|docs/DECISIONS.md]]: 1
<!-- context:end -->

## Members
- [[AcceptsAStatedReasonForHavingNoAccuracy]] - code
- [[BenchHarness]] - code
- [[Benchmark harness contract every result records time and accuracy fields, in one JSON document]] - rationale - docs/specs/M0.md
- [[CMakeLists.txt]] - document - CMakeLists.txt
- [[DocumentIsDeterministicAndEscapesText]] - code
- [[M0 pass criteria a clean build and passing tests on both presets, an empty benchmark document, the format check]] - concept - docs/specs/M0.md
- [[RejectsABenchmarkThatSaysNothingAboutAccuracy]] - code
- [[RunsSelectedBenchmarksAndKeepsTheirReports]] - code
- [[T5 benchmarks use an in-house harness with JSON output]] - rationale - docs/DECISIONS.md
- [[TEST()_5]] - code - tests/bench_harness_test.cpp
- [[Test bench.empty_harness with a filter that matches nothing the harness still writes a valid document]] - concept - bench/CMakeLists.txt
- [[The bench folder comes before the tests, because the harness has unit tests of its own]] - concept - CMakeLists.txt
- [[The benchmark harness is a library so that it can be unit tested]] - rationale - bench/CMakeLists.txt
- [[The harness records the compiler and the build type with every run]] - concept - bench/CMakeLists.txt
- [[benchCMakeLists.txt]] - document - bench/CMakeLists.txt
- [[benchmain.cpp]] - code - bench/main.cpp
- [[bench_harness_test.cpp]] - code - tests/bench_harness_test.cpp
- [[main()]] - code - bench/main.cpp
- [[stdexcept]] - concept

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Benchmark_Build_and_Tests
SORT file.name ASC
```

## Connections to other communities
- 5 edges to [[_COMMUNITY_Benchmark Harness API]]
- 3 edges to [[_COMMUNITY_Reader and CLI Tests]]
- 2 edges to [[_COMMUNITY_Harness JSON Output]]
- 2 edges to [[_COMMUNITY_Core Headers and Tests]]
- 2 edges to [[_COMMUNITY_Tooling Decisions]]
- 2 edges to [[_COMMUNITY_Build Script and M0]]
- 2 edges to [[_COMMUNITY_Library Sources and Version]]
- 1 edge to [[_COMMUNITY_fg Tool Build]]
- 1 edge to [[_COMMUNITY_GoogleTest and Dependencies]]

## Top bridge nodes
- [[CMakeLists.txt]] - degree 7, connects to 4 communities
- [[bench_harness_test.cpp]] - degree 8, connects to 3 communities
- [[Benchmark harness contract every result records time and accuracy fields, in one JSON document]] - degree 6, connects to 2 communities
- [[M0 pass criteria a clean build and passing tests on both presets, an empty benchmark document, the format check]] - degree 4, connects to 2 communities
- [[T5 benchmarks use an in-house harness with JSON output]] - degree 4, connects to 2 communities