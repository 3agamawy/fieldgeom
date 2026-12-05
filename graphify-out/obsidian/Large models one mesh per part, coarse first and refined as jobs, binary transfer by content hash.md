---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Open Questions and Later Items"
location: "L1223"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Open_Questions_and_Later_Items
---

# Large models: one mesh per part, coarse first and refined as jobs, binary transfer by content hash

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

Open in VS Code: [docs/ARCHITECTURE.md:1223](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:1223)
<!-- context:end -->

## Connections
- [[P6 hardening on real files]] - `references` [EXTRACTED]
- [[The web application (section 13)]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Open_Questions_and_Later_Items