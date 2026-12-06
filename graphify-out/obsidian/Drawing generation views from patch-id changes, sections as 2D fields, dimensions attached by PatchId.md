---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Assembly Representation Mapping"
location: "L1385"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Assembly_Representation_Mapping
---

# Drawing generation: views from patch-id changes, sections as 2D fields, dimensions attached by PatchId

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 14. Product readiness (CAD and CAM)
> **Persistent identity and picking.** Every evaluation result carries a `PatchId` (section 9). Mesh
> triangles, slices, mass-property contributions, deviation reports, probe points and toolpath
> targets inherit it. Picking is a ray cast that returns it. Design-side names are node names plus
> face numbers. Manufacturing provenance is the sweep node plus the move index. Both are the same
> mechanism.

Open in VS Code: [docs/ARCHITECTURE.md:1385](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:1385)
<!-- context:end -->

## Connections
- [[Identity and provenance (section 9) PatchId is (node, face, instance), from ids that are never reused]] - `references` [EXTRACTED]
- [[Product readiness (section 14) how each part of the Phase 4 product fits the core without redesign]] - `references` [EXTRACTED]
- [[Q4 drawings and 2D import]] - `references` [INFERRED]

#graphify/concept #graphify/EXTRACTED #community/Assembly_Representation_Mapping