---
source_file: "docs/specs/P2.md"
type: "concept"
community: "Open Questions and Later Items"
location: "L95"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Open_Questions_and_Later_Items
---

# P2 test models: the P1 models with Boolean twins, a cylinder on a slab, a B-spline-face bracket, perturbed copies, plate and bolts

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[specsP2|docs/specs/P2.md]] › P2 specification: B-rep to field, CPU float64 reference
> **5. Test models**
>
> The models of `docs/specs/P1.md` section 4, with their Boolean twins. Added for P2:
>
> - A cylinder lying on a slab, touching it along a line. The contact is a place where two faces
>   fold onto each other, so it exercises the fallback.
> - The bracket with one face replaced by a B-spline surface entity, to exercise bound-only faces.
> - Copies of three models with edge curves moved off their surfaces by a known amount.
> - The plate-and-bolts assembly, where bolt heads touch the plate.
>
> Query points are random in a box twice the size of the model, with extra points concentrated near
> faces, edges, vertices, axes, centres and the apex. Every random set comes from a printed seed.
>

Open in VS Code: [docs/specs/P2.md:95](vscode://file/C:/Users/3agamawy/fieldgeom/docs/specs/P2.md:95)
<!-- context:end -->

## Connections
- [[Test files from our own Python script box, cylinder, sphere, torus, cone, bracket, assembly, unit variants, damaged copies]] - `references` [EXTRACTED]
- [[specsP2]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Open_Questions_and_Later_Items