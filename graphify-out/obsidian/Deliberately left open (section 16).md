---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Community 9"
location: "L1459"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_9
---

# Deliberately left open (section 16)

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

Open in VS Code: [docs/ARCHITECTURE.md:1459](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:1459)
<!-- context:end -->

## Connections
- [[A2 which CAD systems and STEP exporters do the customers use]] - `references` [EXTRACTED]
- [[A3 should B-spline edge curves be handled before P5 Recommendation yes]] - `references` [EXTRACTED]
- [[C1 where does the GPU run for customers Four options workstation, hosted, on-site server, WebGPU]] - `references` [EXTRACTED]
- [[C3 the NanoVDB licence is Apache 2.0; nothing is built on it]] - `references` [EXTRACTED]
- [[C5 matching faces between two exports of the same part]] - `references` [EXTRACTED]
- [[U11 the three thesis-check definitions are settled before gate G1]] - `references` [INFERRED]
- [[U12 naming of faces that an edit splits or merges is done in M7]] - `references` [INFERRED]
- [[U6 ties on coincident and tangent surfaces are broken by index and reported as bound-only]] - `references` [INFERRED]
- [[docsARCHITECTURE]] - `references` [EXTRACTED]
- [[docsOPEN_QUESTIONS]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_9