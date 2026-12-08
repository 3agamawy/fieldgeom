---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Community 16"
location: "L1354"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_16
---

# Mesh extraction: dual contouring over boundary cells, with a patch id on every triangle

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 13. The web application › 13.3 Large models
> - One mesh per part, drawn once per occurrence with its transform. A thousand identical bolts cost
>   one mesh.
> - Meshes are extracted to a tolerance, coarse first and refined in the background as jobs, so a
>   large assembly is on screen early.
> - Binary transfer, optional compression, downloads by content hash so the browser's own cache
>   works across sessions.
> - Uploads are streamed to disk in chunks. The HTTP library's default limit on the size of a
>   request is raised deliberately, for uploads.

Open in VS Code: [docs/ARCHITECTURE.md:1354](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:1354)
<!-- context:end -->

## Connections
- [[For a plain redraw, cached triangles beat re-evaluating the field; fieldgeom plans a brick cache and meshing for this]] - `references` [INFERRED]
- [[Identity and provenance (section 9) PatchId is (node, face, instance), from ids that are never reused]] - `references` [EXTRACTED]
- [[Ju et al. 2002 Dual Contouring of Hermite Data]] - `cites` [EXTRACTED]
- [[Kobbelt et al. 2001 Feature Sensitive Surface Extraction from Volume Data]] - `conceptually_related_to` [EXTRACTED]
- [[M7 CAD modeling layer]] - `references` [EXTRACTED]
- [[P4 upload and viewer, the first client of the engine API]] - `references` [EXTRACTED]
- [[Product readiness (section 14) how each part of the Phase 4 product fits the core without redesign]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_16