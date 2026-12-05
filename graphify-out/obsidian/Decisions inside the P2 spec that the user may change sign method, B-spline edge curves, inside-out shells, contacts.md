---
source_file: "docs/specs/P2.md"
type: "concept"
community: "Face-Set Leaf and Numerics"
location: "L114"
tags:
  - graphify/concept
  - graphify/INFERRED
  - community/Face-Set_Leaf_and_Numerics
---

# Decisions inside the P2 spec that the user may change: sign method, B-spline edge curves, inside-out shells, contacts

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[specsP2|docs/specs/P2.md]] › P2 specification: B-rep to field, CPU float64 reference
> **7. Decisions inside this spec that you may want to change**
>
> | Decision | Alternative | What changes |
> |---|---|---|
> | Sign from the nearest feature, ray parity as fallback and check | generalized winding number as the primary method | winding numbers tolerate gaps but are slow and approximate. Revisit in P6 if real files need it |
> | A face with any unsupported curve or surface is bound-only until P5 | handle B-spline **edge curves** already in P2 or P3 | real parts with cross-holes would become fully exact before P5. I recommend deciding this after P1 reports how common such edges are in your files |
> | An inside-out outer shell is read as the bounded solid, with a warning | refuse the solid | see P1, section 6 |
> | Touching assembly parts report bound-only at the contact | treat coincident faces specially | the brief decides this stands through Phase 2 |
>

Open in VS Code: [docs/specs/P2.md:114](vscode://file/C:/Users/3agamawy/fieldgeom/docs/specs/P2.md:114)
<!-- context:end -->

## Connections
- [[A3 should B-spline edge curves be handled before P5 Recommendation yes]] - `references` [INFERRED]
- [[N10 the sign of an imported solid comes from the nearest face, edge or vertex; ray parity is the fallback]] - `references` [INFERRED]
- [[U6 ties on coincident and tangent surfaces are broken by index and reported as bound-only]] - `references` [INFERRED]
- [[specsP2]] - `references` [EXTRACTED]

#graphify/concept #graphify/INFERRED #community/Face-Set_Leaf_and_Numerics