---
source_file: "docs/specs/P2.md"
type: "concept"
community: "Fixture Generator Geometry"
location: "L95"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Fixture_Generator_Geometry
---

# P2 test models: the P1 models with Boolean twins, a cylinder on a slab, a B-spline-face bracket, perturbed copies, plate and bolts

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[specsP2|docs/specs/P2.md]] › P2 specification: B-rep to field, CPU float64 reference › 4. References the tests compare against
> | Reference | What it gives | Independent because |
> |---|---|---|
> | Ray parity | the sign | it does not use face normals at all, so it also catches a wrong normal convention in the reader, which the normal-based rule alone would not |

Open in VS Code: [docs/specs/P2.md:95](vscode://file/C:/Users/3agamawy/fieldgeom/docs/specs/P2.md:95)
<!-- context:end -->

## Connections
- [[Test files from our own Python script box, cylinder, sphere, torus, cone, bracket, assembly, unit variants, damaged copies]] - `references` [EXTRACTED]
- [[specsP2]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Fixture_Generator_Geometry