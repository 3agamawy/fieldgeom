---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "CAM, CMM and Queries"
location: "L1366"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/CAM_CMM_and_Queries
---

# Drawing generation: views from patch-id changes, sections as 2D fields, dimensions attached by PatchId

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 14. Product readiness (CAD and CAM)
> **Mesh extraction.** Dual contouring (Ju 2002) over the cache's boundary cells. The inputs it needs
> are surface crossings on cell edges and normals there, which `eval` returns with bounds. Because
> each crossing carries a `PatchId`, sharp edges are found exactly as changes of patch across a cell
> and feature vertices can be placed on the intersection of the named faces. The mesh error bound is
> checked with the certified distance tier and not with the raw field value. Every triangle carries
> its patch id into display and STL groups. P4 needs a first version for the viewer. M7 completes it.

Open in VS Code: [docs/ARCHITECTURE.md:1367](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:1367)
<!-- context:end -->

## Connections
- [[Identity and provenance (section 9) PatchId is (node, face, instance), from ids that are never reused]] - `references` [EXTRACTED]
- [[Product readiness (section 14) how each part of the Phase 4 product fits the core without redesign]] - `references` [EXTRACTED]
- [[Q4 drawings and 2D import]] - `references` [INFERRED]

#graphify/concept #graphify/EXTRACTED #community/CAM_CMM_and_Queries