---
source_file: "docs/PRODUCT_ROADMAP.md"
type: "concept"
community: "Community 73"
location: "L42"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_73
---

# A design made in Q1 cannot be exported as STEP

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsPRODUCT_ROADMAP|docs/PRODUCT_ROADMAP.md]] › Product roadmap (Phase 4) › 2. Proposed breakdown of Phase 4 › Q1. CAD application
> | Step | Delivers | Needs |
> |---|---|---|
> | Q1.1 Feature tree | the graph shown as an ordered, named list of features: rename, suppress, reorder where valid, roll back | M7 history view |
> | Q1.2 Sketcher | 2D sketches of lines, arcs and circles with constraints and dimensions, producing closed profiles | `Profile2D` (already needed for tools in C1). **A 2D constraint solver, which is the largest new component in Q1** |
> | Q1.3 Features | extrude, revolve, hole, pattern, shell, blends between selected faces | M7 node kinds. Face selection by `PatchId` |
> | Q1.4 Assemblies | parts placed by transforms, then by mates between selected faces | the assembly model of P1. A 3D mate solver later |
> | Q1.5 Imported parts as a base | an imported STEP solid used as the first feature, with field features added to it (cuts, bosses, global offsets) | the face-set leaf of P2 |

Open in VS Code: [docs/PRODUCT_ROADMAP.md:42](vscode://file/C:/Users/3agamawy/fieldgeom/docs/PRODUCT_ROADMAP.md:42)
<!-- context:end -->

## Connections
- [[C2 no STEP export in the product; a design leaves only as a mesh, a drawing or a toolpath]] - `semantically_similar_to` [INFERRED]
- [[Not decided and not needed before Phase 4 constraint solver, order of Q1 to Q5, STEP export, controller formats, multi-user editing]] - `references` [EXTRACTED]
- [[Not planned at all STEP export, B-rep operations, a B-rep kernel, force and wear physics, compensation, firmware]] - `references` [EXTRACTED]
- [[Q1 CAD application]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_73