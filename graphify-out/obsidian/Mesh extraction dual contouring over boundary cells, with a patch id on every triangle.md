---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Assembly Representation Mapping"
location: "L1325"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Assembly_Representation_Mapping
---

# Mesh extraction: dual contouring over boundary cells, with a patch id on every triangle

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 14. Product readiness (CAD and CAM)
> **Mass properties.** `query::mass_properties` uses only `range`, which every leaf must provide
> anyway for culling. Results are enclosures, so the error bound is the half-width. Closed forms for
> sphere, box and torus give the pass criteria in M7. Saye 2015, retrieved on 2026-12-04 and not read
> yet, is the candidate for faster convergence.
>
> **Mesh extraction.** Dual contouring (Ju 2002) over the cache's boundary cells. The inputs it needs
> are surface crossings on cell edges and normals there, which `eval` returns with bounds. Because
> each crossing carries a `PatchId`, sharp edges are found exactly as changes of patch across a cell
> and feature vertices can be placed on the intersection of the named faces. The mesh error bound is
> checked with the certified distance tier and not with the raw field value. Every triangle carries
> its patch id into display and STL groups. P4 needs a first version for the viewer. M7 completes it.

Open in VS Code: [docs/ARCHITECTURE.md:1391](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:1391)
<!-- context:end -->

## Connections
- [[For a plain redraw, cached triangles beat re-evaluating the field; fieldgeom plans a brick cache and meshing for this]] - `references` [INFERRED]
- [[Identity and provenance (section 9) PatchId is (node, face, instance), from ids that are never reused]] - `references` [EXTRACTED]
- [[Ju et al. 2002 Dual Contouring of Hermite Data]] - `cites` [EXTRACTED]
- [[Kobbelt et al. 2001 Feature Sensitive Surface Extraction from Volume Data]] - `conceptually_related_to` [EXTRACTED]
- [[M7 CAD modeling layer]] - `references` [EXTRACTED]
- [[P4 upload and viewer, the first client of the engine API]] - `references` [EXTRACTED]
- [[Product readiness (section 14) how each part of the Phase 4 product fits the core without redesign]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Assembly_Representation_Mapping