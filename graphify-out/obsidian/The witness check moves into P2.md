---
source_file: "docs/specs/P2.md"
type: "rationale"
community: "Assembly Representation Mapping"
location: "L33"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Assembly_Representation_Mapping
---

# The witness check moves into P2

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

**Why:** An assembly is a union, and a union can only report certified through the witness check

> [!quote] [[specsP2|docs/specs/P2.md]] › P2 specification: B-rep to field, CPU float64 reference › 2. What gets built › 2.1 Foundation (the part of the old M1 spec that is not about sweeps)
> Two differences from the old M1 list, both deliberate:
>
> - **The witness check moves into P2.** The old plan had it in M2. An assembly is a union, and a
>   union can only report "certified" through the witness check, so P2 needs it.
> - **The revolved 2D profile moves out.** Only tools need it (C1), or revolution surfaces (P5). It
>   is built with whichever comes first.

Open in VS Code: [docs/specs/P2.md:34](vscode://file/C:/Users/3agamawy/fieldgeom/docs/specs/P2.md:34)
<!-- context:end -->

## Connections
- [[P2 foundation Interval, primitives, graph, compile, the CPU evaluator with the witness check, probe and closest point]] - `references` [EXTRACTED]
- [[The witness check a bound becomes a certified distance when the siblings are tested at the closest point]] - `references` [INFERRED]

#graphify/rationale #graphify/EXTRACTED #community/Assembly_Representation_Mapping