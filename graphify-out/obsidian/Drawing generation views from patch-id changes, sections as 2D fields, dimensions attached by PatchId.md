---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Community 33"
location: "L1414"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_33
---

# Drawing generation: views from patch-id changes, sections as 2D fields, dimensions attached by PatchId

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 13. The web application
> **13.2 Rendering, picking and what the browser computes**
>
> The browser draws. It does not compute geometry.
>
> - **Orbit view.** The engine extracts meshes from the field (on the GPU from P3) and sends them.
>   Each triangle carries its patch id, so colouring by face, highlighting a picked face and hiding a
>   part are done in the shader.
> - **Picking and probing.** A click becomes a ray. The engine casts it against the field itself,
>   not against the mesh, and returns the point, the distance, the error bound and the patch id.
>   What the user reads off is therefore the engine's certified answer, at any zoom.
> - **Cross-sections.** The engine evaluates the field on a grid in the section plane and sends
>   value, error bound and patch id per sample. The browser maps them to colours.
> - **Error-bound heat map and deviation map.** The same samples, coloured by `error_bound`, or by
>   the deviation of an uploaded STL from the STEP-derived field.
>

Open in VS Code: [docs/ARCHITECTURE.md:1415](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:1415)
<!-- context:end -->

## Connections
- [[Identity and provenance (section 9) PatchId is (node, face, instance), from ids that are never reused]] - `references` [EXTRACTED]
- [[Product readiness (section 14) how each part of the Phase 4 product fits the core without redesign]] - `references` [EXTRACTED]
- [[Q4 drawings and 2D import]] - `references` [INFERRED]

#graphify/concept #graphify/EXTRACTED #community/Community_33