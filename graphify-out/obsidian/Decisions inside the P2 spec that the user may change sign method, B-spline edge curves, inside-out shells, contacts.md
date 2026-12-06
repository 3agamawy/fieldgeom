---
source_file: "docs/specs/P2.md"
type: "concept"
community: "Assembly Representation Mapping"
location: "L114"
tags:
  - graphify/concept
  - graphify/INFERRED
  - community/Assembly_Representation_Mapping
---

# Decisions inside the P2 spec that the user may change: sign method, B-spline edge curves, inside-out shells, contacts

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[specsP2|docs/specs/P2.md]] › P2 specification: B-rep to field, CPU float64 reference › 6. Not in P2
> Spatial cache, bricks, GPU (P3). Display (P4). B-spline evaluation (P5). Sweeps, tools and the cusp
> test (C1). The exact-distance escalation for failed witness checks (when a query needs it).
> Serialization of projects beyond what the tests need (grows in P4).

Open in VS Code: [docs/specs/P2.md:114](vscode://file/C:/Users/3agamawy/fieldgeom/docs/specs/P2.md:114)
<!-- context:end -->

## Connections
- [[A3 should B-spline edge curves be handled before P5 Recommendation yes]] - `references` [INFERRED]
- [[N10 the sign of an imported solid comes from the nearest face, edge or vertex; ray parity is the fallback]] - `references` [INFERRED]
- [[U6 ties on coincident and tangent surfaces are broken by index and reported as bound-only]] - `references` [INFERRED]
- [[specsP2]] - `references` [EXTRACTED]

#graphify/concept #graphify/INFERRED #community/Assembly_Representation_Mapping