---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Assembly Representation Mapping"
location: "L17"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/Assembly_Representation_Mapping
---

# U6: ties on coincident and tangent surfaces are broken by index and reported as bound-only

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Decided by you
> | # | Decision |
> |---|---|
> | U6 | Coincident and tangent surfaces: ties are broken by index and reported as bound-only. This stands through Phase 2. Touching faces between assembly instances are listed in the P6 report |

Open in VS Code: [docs/DECISIONS.md:17](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:17)
<!-- context:end -->

## Connections
- [[Assemblies a union of Transform nodes over shared FaceSet nodes; touching parts report bound-only]] - `semantically_similar_to` [INFERRED]
- [[Decisions inside the P2 spec that the user may change sign method, B-spline edge curves, inside-out shells, contacts]] - `references` [INFERRED]
- [[Decisions made by the user (U1 to U17)]] - `references` [EXTRACTED]
- [[Deliberately left open (section 16)]] - `references` [INFERRED]
- [[P6 hardening on real files]] - `references` [EXTRACTED]
- [[Ties are broken by the lower leaf index, and inside a face set by the lower face index]] - `semantically_similar_to` [INFERRED]

#graphify/rationale #graphify/INFERRED #community/Assembly_Representation_Mapping