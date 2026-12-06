---
source_file: "docs/specs/P2.md"
type: "rationale"
community: "Assembly Representation Mapping"
location: "L35"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Assembly_Representation_Mapping
---

# The revolved 2D profile moves out of P2 and is built with C1 or P5, whichever comes first

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[specsP2|docs/specs/P2.md]] › P2 specification: B-rep to field, CPU float64 reference › 2. What gets built › 2.1 Foundation (the part of the old M1 spec that is not about sweeps)
> - **The witness check moves into P2.** The old plan had it in M2. An assembly is a union, and a
>   union can only report "certified" through the witness check, so P2 needs it.

Open in VS Code: [docs/specs/P2.md:35](vscode://file/C:/Users/3agamawy/fieldgeom/docs/specs/P2.md:35)
<!-- context:end -->

## Connections
- [[C1 cusp test and sweep tests]] - `references` [EXTRACTED]
- [[P2 foundation Interval, primitives, graph, compile, the CPU evaluator with the witness check, probe and closest point]] - `references` [EXTRACTED]
- [[P5 freeform faces (trimmed B-spline surfaces with certified lower bounds)]] - `references` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Assembly_Representation_Mapping