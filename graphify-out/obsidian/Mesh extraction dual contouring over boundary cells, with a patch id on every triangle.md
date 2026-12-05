---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Reference Rules and Papers"
location: "L1306"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Reference_Rules_and_Papers
---

# Mesh extraction: dual contouring over boundary cells, with a patch id on every triangle

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 14. Product readiness (CAD and CAM)
> **Persistent identity and picking.** Every evaluation result carries a `PatchId` (section 9). Mesh
> triangles, slices, mass-property contributions, deviation reports, probe points and toolpath
> targets inherit it. Picking is a ray cast that returns it. Design-side names are node names plus
> face numbers. Manufacturing provenance is the sweep node plus the move index. Both are the same
> mechanism.

Open in VS Code: [docs/ARCHITECTURE.md:1306](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:1306)
<!-- context:end -->

## Connections
- [[For a plain redraw, cached triangles beat re-evaluating the field; fieldgeom plans a brick cache and meshing for this]] - `references` [INFERRED]
- [[Identity and provenance (section 9) PatchId is (node, face, instance), from ids that are never reused]] - `references` [EXTRACTED]
- [[Ju et al. 2002 Dual Contouring of Hermite Data]] - `cites` [EXTRACTED]
- [[Kobbelt et al. 2001 Feature Sensitive Surface Extraction from Volume Data]] - `conceptually_related_to` [EXTRACTED]
- [[M7 CAD modeling layer]] - `references` [EXTRACTED]
- [[P4 upload and viewer, the first client of the engine API]] - `references` [EXTRACTED]
- [[Product readiness (section 14) how each part of the Phase 4 product fits the core without redesign]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Reference_Rules_and_Papers