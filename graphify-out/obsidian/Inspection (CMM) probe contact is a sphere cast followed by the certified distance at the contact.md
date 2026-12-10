---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Community 33"
location: "L1421"
tags:
  - graphify/concept
  - graphify/INFERRED
  - community/Community_33
---

# Inspection (CMM): probe contact is a sphere cast followed by the certified distance at the contact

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

Open in VS Code: [docs/ARCHITECTURE.md:1421](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:1421)
<!-- context:end -->

## Connections
- [[A defect traces straight to the design face, its STEP entity and instance, with its own error bound]] - `conceptually_related_to` [INFERRED]
- [[Every scan point is an independent query, the kind of work a GPU is built for]] - `conceptually_related_to` [INFERRED]
- [[Liu et al. 2020 Optimal Path Planning for Automated Dimensional Inspection]] - `conceptually_related_to` [INFERRED]
- [[Product readiness (section 14) how each part of the Phase 4 product fits the core without redesign]] - `references` [EXTRACTED]
- [[Q5 CMM inspection]] - `references` [INFERRED]
- [[Queries (section 10) closest point, ray and sphere cast, slice, deviation, clearance, engagement, mass properties]] - `references` [EXTRACTED]

#graphify/concept #graphify/INFERRED #community/Community_33