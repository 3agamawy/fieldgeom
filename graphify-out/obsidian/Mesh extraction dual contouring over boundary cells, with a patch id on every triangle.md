---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Community 2"
location: "L1354"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_2
---

# Mesh extraction: dual contouring over boundary cells, with a patch id on every triangle

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 12. Engine API, jobs, commands and the project model › 12.6 Service interface
> **As built in P4** (`apps/service/service.h` lists every request): models, jobs, probes and clicks as
> planned. Different from the plan below: uploads stay in memory and are never written to disk, progress
> is asked for (`GET /api/v1/state`) instead of streamed, and meshes, cuts and maps travel in one small
> container of plain arrays (`apps/service/pack.h`) instead of glTF. The service listens on 127.0.0.1
> only, makes a new key at each start, and refuses a request without the key, from another origin or
> under another host name. Projects, commands and undo come with the phases that need them.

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

#graphify/concept #graphify/EXTRACTED #community/Community_2