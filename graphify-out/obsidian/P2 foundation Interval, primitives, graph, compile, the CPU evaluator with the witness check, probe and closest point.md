---
source_file: "docs/specs/P2.md"
type: "concept"
community: "Cuts, Culling, User Decisions"
location: "L20"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Cuts_Culling_User_Decisions
---

# P2 foundation: Interval, primitives, graph, compile, the CPU evaluator with the witness check, probe and closest point

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[specsP2|docs/specs/P2.md]] › P2 specification: B-rep to field, CPU float64 reference › 2. What gets built
> **2.1 Foundation (the part of the old M1 spec that is not about sweeps)**
>
> | Module | In P2 |
> |---|---|
> | core | `Interval` with outward rounding, boxes, status enums, seeded random numbers |
> | prim | plane, sphere, box, cylinder, capsule, cone, torus. Each with value, range, gradient, closest point and face number |
> | graph | nodes, named parameters, distance-class inference, validation, uniform scale |
> | compile | program and tape, the two-function leaf interface |
> | eval | CPU reference evaluator: `eval` and `range` on enclosures, the witness check |
> | query | probe and closest point |
>
> Two differences from the old M1 list, both deliberate:
>
> - **The witness check moves into P2.** The old plan had it in M2. An assembly is a union, and a
>   union can only report "certified" through the witness check, so P2 needs it.
> - **The revolved 2D profile moves out.** Only tools need it (C1), or revolution surfaces (P5). It
>   is built with whichever comes first.
>

Open in VS Code: [docs/specs/P2.md:20](vscode://file/C:/Users/3agamawy/fieldgeom/docs/specs/P2.md:20)
<!-- context:end -->

## Connections
- [[The revolved 2D profile moves out of P2 and is built with C1 or P5, whichever comes first]] - `references` [EXTRACTED]
- [[The witness check moves into P2]] - `references` [EXTRACTED]
- [[specsC1]] - `references` [EXTRACTED]
- [[specsP2]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Cuts_Culling_User_Decisions