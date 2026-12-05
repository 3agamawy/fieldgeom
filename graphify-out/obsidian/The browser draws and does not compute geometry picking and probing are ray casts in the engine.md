---
source_file: "docs/ARCHITECTURE.md"
type: "rationale"
community: "View Page and Decisions"
location: "L1208"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/View_Page_and_Decisions
---

# The browser draws and does not compute geometry: picking and probing are ray casts in the engine

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

**Why:** What the user reads off is the engine's certified answer, at any zoom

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

Open in VS Code: [docs/ARCHITECTURE.md:1208](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:1208)
<!-- context:end -->

## Connections
- [[Click an edge the nearest piece within 7 pixels; shows its STEP entity, curve, faces and placed part]] - `conceptually_related_to` [INFERRED]
- [[Module rules graph is pure data; step knows nothing about fields; clients contain no geometry code]] - `references` [INFERRED]
- [[Queries (section 10) closest point, ray and sphere cast, slice, deviation, clearance, engagement, mass properties]] - `references` [EXTRACTED]
- [[The web application (section 13)]] - `references` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/View_Page_and_Decisions