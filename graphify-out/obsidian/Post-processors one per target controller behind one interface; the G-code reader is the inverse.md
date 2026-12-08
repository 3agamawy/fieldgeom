---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Community 193"
location: "L1382"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_193
---

# Post-processors: one per target controller behind one interface; the G-code reader is the inverse

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 13. The web application
> **13.3 Large models**
>
> - One mesh per part, drawn once per occurrence with its transform. A thousand identical bolts cost
>   one mesh.
> - Meshes are extracted to a tolerance, coarse first and refined in the background as jobs, so a
>   large assembly is on screen early.
> - Binary transfer, optional compression, downloads by content hash so the browser's own cache
>   works across sessions.
> - Uploads are streamed to disk in chunks. The HTTP library's default limit on the size of a
>   request is raised deliberately, for uploads.
>
> How large a model the browser and this GPU hold comfortably is not known. P6 measures it on your
> assemblies.
>

Open in VS Code: [docs/ARCHITECTURE.md:1382](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:1382)
<!-- context:end -->

## Connections
- [[C3 cut playback, 3-axis and 3+2]] - `references` [EXTRACTED]
- [[First post-processor target Mazak ISO on a VARIAXIS 630-5X with an M640M]] - `references` [EXTRACTED]
- [[Product readiness (section 14) how each part of the Phase 4 product fits the core without redesign]] - `references` [EXTRACTED]
- [[Q3 output, post-processors and G-code for our own controllers]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_193