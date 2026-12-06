---
source_file: "docs/specs/TEST_PLAN.md"
type: "concept"
community: "Assembly Representation Mapping"
location: "L28"
tags:
  - graphify/concept
  - graphify/INFERRED
  - community/Assembly_Representation_Mapping
---

# Test tiers: unit, property quick, property full, samples, Python, benchmark

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[specsTEST_PLAN|docs/specs/TEST_PLAN.md]] › Test plan
> **Tiers**
>
> | Tier | CTest label | Runs | Budget | Contents |
> |---|---|---|---|---|
> | Unit | `unit` | every build | seconds | parser, kernels, intervals, graph rules, validation |
> | Property, quick | `property` | every build | under a minute | each property on a small number of scenes and points |
> | Property, full | `property-full` | before an item's report, and on request | minutes | the sizes named in the pass criteria |
> | Samples | `samples` | when `samples/` has files | minutes | every external file: load, inspect, and from P2 evaluate |
> | Python | `python` | from P2, when the bindings are built | under a minute | bindings against the C++ results |
> | Benchmark | not a test | `./tools/build.ps1 -Bench` | as needed | timing, memory and accuracy to JSON |
>
> Budgets are intentions. Actual times are recorded when the tests exist.
>

Open in VS Code: [docs/specs/TEST_PLAN.md:28](vscode://file/C:/Users/3agamawy/fieldgeom/docs/specs/TEST_PLAN.md:28)
<!-- context:end -->

## Connections
- [[GoogleTest cases are discovered by CTest and labelled unit]] - `references` [INFERRED]
- [[T4 property tests use a small in-house seeded generator]] - `references` [INFERRED]
- [[specsTEST_PLAN]] - `references` [EXTRACTED]

#graphify/concept #graphify/INFERRED #community/Assembly_Representation_Mapping