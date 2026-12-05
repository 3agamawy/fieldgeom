---
source_file: "docs/specs/M0.md"
type: "rationale"
community: "Benchmark Build and Tests"
location: "L37"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/Benchmark_Build_and_Tests
---

# Benchmark harness contract: every result records time and accuracy fields, in one JSON document

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

**Why:** The brief requires comparisons at equal accuracy

> [!quote] [[specsM0|docs/specs/M0.md]] › M0 specification: repository, build, test runner, benchmark harness
> **Benchmark harness contract**
>
> - A benchmark is a named function registered with the harness. It receives a context and reports
>   named numbers.
> - Every result records time **and** accuracy fields (error against a reference, reported bound),
>   because the brief requires comparisons at equal accuracy. A benchmark without an accuracy field
>   must say so explicitly.
> - Output is one JSON document: schema version, build information (compiler, build type), and a
>   list of results. With no benchmarks registered the list is empty. The file goes to
>   `bench-results/`, which git ignores.
>

Open in VS Code: [docs/specs/M0.md:37](vscode://file/C:/Users/3agamawy/fieldgeom/docs/specs/M0.md:37)
<!-- context:end -->

## Connections
- [[Accuracy]] - `implements` [INFERRED]
- [[T5 benchmarks use an in-house harness with JSON output]] - `semantically_similar_to` [INFERRED]
- [[The benchmark harness is a library so that it can be unit tested]] - `references` [INFERRED]
- [[The harness records the compiler and the build type with every run]] - `references` [INFERRED]
- [[run_benchmarks()]] - `implements` [INFERRED]
- [[specsM0]] - `references` [EXTRACTED]

#graphify/rationale #graphify/INFERRED #community/Benchmark_Build_and_Tests