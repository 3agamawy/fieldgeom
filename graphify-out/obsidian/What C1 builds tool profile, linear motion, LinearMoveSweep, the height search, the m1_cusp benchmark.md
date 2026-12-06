---
source_file: "docs/specs/C1.md"
type: "concept"
community: "Assembly Representation Mapping"
location: "L59"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Assembly_Representation_Mapping
---

# What C1 builds: tool profile, linear motion, LinearMoveSweep, the height search, the m1_cusp benchmark

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[specsC1|docs/specs/C1.md]] › C1 specification (formerly M1): closed-form cusp test and property tests
> **What gets built**
>
> | Module | In M1 |
> |---|---|
> | core | vectors, boxes, rigid transforms, `Interval` with outward rounding, ids, status, seeded RNG |
> | prim | plane, sphere, box, cylinder, capsule, cone, torus, 2D profile of lines and arcs, revolve. Each with value, range, gradient, closest point and face number |
> | graph | nodes, named parameters, distance-class inference, validation |
> | compile | program and tape, without pruning |
> | sweep | tool profile, linear motion, `LinearMoveSweep` |
> | eval | CPU reference evaluator: `eval` and `range`. Status comes from the distance class |
> | query | the certified height search above |
> | bench | `m1_cusp` benchmark: enclosure, half-width, time, number of boxes visited |
>
> **One thing is pulled forward from M2:** interval arithmetic and the range function of each
> primitive. The brief places "interval bounds" in M2, but M1 must report a rigorous bound and that
> needs ranges. M2 keeps what is specific to it: culling, per-region simplification, the spatial
> cache, the per-query witness check and the 500,000-move workload.
>
> **Not in M1:** spatial cache, culling, witness check and exact escalation (M2), GPU (M3), general
> motion (M4), serialization, mesh, mass properties (M7), Python bindings (proposed for M2, see
> `OPEN_QUESTIONS.md`).
>

Open in VS Code: [docs/specs/C1.md:59](vscode://file/C:/Users/3agamawy/fieldgeom/docs/specs/C1.md:59)
<!-- context:end -->

## Connections
- [[Sweep methods LinearMoveSweep (C1), InvertedTrajectorySweep (C3, M4), alternatives in M4]] - `references` [INFERRED]
- [[specsC1]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Assembly_Representation_Mapping