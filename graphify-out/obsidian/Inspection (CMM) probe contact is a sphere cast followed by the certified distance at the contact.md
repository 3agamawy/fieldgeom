---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Assembly Representation Mapping"
location: "L1392"
tags:
  - graphify/concept
  - graphify/INFERRED
  - community/Assembly_Representation_Mapping
---

# Inspection (CMM): probe contact is a sphere cast followed by the certified distance at the contact

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 14. Product readiness (CAD and CAM)
> **Mesh extraction.** Dual contouring (Ju 2002) over the cache's boundary cells. The inputs it needs
> are surface crossings on cell edges and normals there, which `eval` returns with bounds. Because
> each crossing carries a `PatchId`, sharp edges are found exactly as changes of patch across a cell
> and feature vertices can be placed on the intersection of the named faces. The mesh error bound is
> checked with the certified distance tier and not with the raw field value. Every triangle carries
> its patch id into display and STL groups. P4 needs a first version for the viewer. M7 completes it.

Open in VS Code: [docs/ARCHITECTURE.md:1392](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:1392)
<!-- context:end -->

## Connections
- [[A defect traces straight to the design face, its STEP entity and instance, with its own error bound]] - `conceptually_related_to` [INFERRED]
- [[Every scan point is an independent query, the kind of work a GPU is built for]] - `conceptually_related_to` [INFERRED]
- [[Liu et al. 2020 Optimal Path Planning for Automated Dimensional Inspection]] - `conceptually_related_to` [INFERRED]
- [[Product readiness (section 14) how each part of the Phase 4 product fits the core without redesign]] - `references` [EXTRACTED]
- [[Q5 CMM inspection]] - `references` [INFERRED]
- [[Queries (section 10) closest point, ray and sphere cast, slice, deviation, clearance, engagement, mass properties]] - `references` [EXTRACTED]

#graphify/concept #graphify/INFERRED #community/Assembly_Representation_Mapping