---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Community 293"
location: "L1337"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_293
---

# Serialization: one canonical JSON document that always produces the same bytes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 13. The web application › 13.2 Rendering, picking and what the browser computes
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

Open in VS Code: [docs/ARCHITECTURE.md:1337](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:1337)
<!-- context:end -->

## Connections
- [[As built in step 2b the canonical JSON document is the shape file; diff and the store for imported data are not built yet]] - `references` [EXTRACTED]
- [[H1 a shape file is the graph's own JSON in one fixed form; the same shape always gives the same bytes]] - `references` [EXTRACTED]
- [[Large imported data is named by content hash (ResourceId), not stored in the graph]] - `references` [EXTRACTED]
- [[Part 2b, fields without STEP a shape file that fg probe and fg view accept; it is the graph's own canonical JSON]] - `references` [EXTRACTED]
- [[Product readiness (section 14) how each part of the Phase 4 product fits the core without redesign]] - `references` [EXTRACTED]
- [[The field graph is the design model parametric, editable, serializable, diffable]] - `references` [INFERRED]

#graphify/concept #graphify/EXTRACTED #community/Community_293