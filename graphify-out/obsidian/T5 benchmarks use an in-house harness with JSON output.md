---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Benchmark Build and Tests"
location: "L38"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/Benchmark_Build_and_Tests
---

# T5: benchmarks use an in-house harness with JSON output

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

**Why:** A result record needs error, bound and memory fields that general harnesses do not carry

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Tooling
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | T4 | **Property tests: a small in-house seeded generator, no property-testing library** | The properties need domain-specific generators (random field graphs) and domain-specific failure output (the scene). A library would add a dependency for little | Cheap |

Open in VS Code: [docs/DECISIONS.md:41](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:41)
<!-- context:end -->

## Connections
- [[Benchmark harness contract every result records time and accuracy fields, in one JSON document]] - `semantically_similar_to` [INFERRED]
- [[The benchmark harness is a library so that it can be unit tested]] - `semantically_similar_to` [INFERRED]
- [[Tooling decisions (T1 to T12)]] - `references` [EXTRACTED]
- [[run_benchmarks()]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/INFERRED #community/Benchmark_Build_and_Tests