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
> | T5 | **Benchmarks: in-house harness, JSON output** | The brief requires accuracy to be reported with speed and comparisons at equal accuracy. A result record therefore needs error and bound fields, and memory, which general harnesses do not carry | Cheap |

Open in VS Code: [docs/DECISIONS.md:38](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:38)
<!-- context:end -->

## Connections
- [[Benchmark harness contract every result records time and accuracy fields, in one JSON document]] - `semantically_similar_to` [INFERRED]
- [[The benchmark harness is a library so that it can be unit tested]] - `semantically_similar_to` [INFERRED]
- [[Tooling decisions (T1 to T12)]] - `references` [EXTRACTED]
- [[run_benchmarks()]] - `rationale_for` [INFERRED]

#graphify/rationale #graphify/INFERRED #community/Benchmark_Build_and_Tests