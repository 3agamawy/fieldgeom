---
source_file: "docs/ARCHITECTURE.md"
type: "rationale"
community: "Community 133"
location: "L1256"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_133
---

# The browser draws and does not compute geometry: picking and probing are ray casts in the engine

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

**Why:** What the user reads off is the engine's certified answer, at any zoom

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 12. Engine API, jobs, commands and the project model › 12.5 Importers, exporters and diagnostics
> - STEP is the first importer (P1). STL is the second (P4, for cross-checking): a triangle mesh is
>   a face set whose faces are all planar, so it uses the same leaf.
> - **Never fail silently** is enforced by construction. An importer has no way to skip an entity
>   without either producing data for it or adding a `Diagnostic`. The census counts every entity
>   type seen, so "what is in my files and what is unsupported" (P6) is a report, not an
>   investigation.
> - Exporters mirror this interface: meshes first (P4 uses one internally to send geometry to the
>   browser), drawings and others in Phase 4. A post-processor is not an exporter. It has its own
>   interface (section 14).

Open in VS Code: [docs/ARCHITECTURE.md:1256](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:1256)
<!-- context:end -->

## Connections
- [[Click an edge the nearest piece within 7 pixels; shows its STEP entity, curve, faces and placed part]] - `conceptually_related_to` [INFERRED]
- [[Module rules graph is pure data; step knows nothing about fields; clients contain no geometry code]] - `references` [INFERRED]
- [[Queries (section 10) closest point, ray and sphere cast, slice, deviation, clearance, engagement, mass properties]] - `references` [EXTRACTED]
- [[The web application (section 13)]] - `references` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Community_133