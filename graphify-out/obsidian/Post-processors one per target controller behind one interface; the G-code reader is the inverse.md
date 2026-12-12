---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Community 33"
location: "L1382"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_33
---

# Post-processors: one per target controller behind one interface; the G-code reader is the inverse

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 12. Engine API, jobs, commands and the project model › 12.5 Importers, exporters and diagnostics
> - STEP is the first importer (P1). STL is the second (P4, for cross-checking): a triangle mesh is
>   a face set whose faces are all planar, so it uses the same leaf.
> - **Never fail silently** is enforced by construction. An importer has no way to skip an entity
>   without either producing data for it or adding a `Diagnostic`. The census counts every entity
>   type seen, so "what is in my files and what is unsupported" (P6) is a report, not an
>   investigation.
> - Exporters mirror this interface: meshes first (P4 uses one internally to send geometry to the
>   browser), drawings and others in Phase 4. Among the others, since the user's word of 2026-12-10
>   (`DECISIONS.md`, U39): a STEP exporter for faces of exact analytic form (step #22, planned, not
>   built). A post-processor is not an exporter. It has its own
>   interface (section 14).

Open in VS Code: [docs/ARCHITECTURE.md:1382](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:1382)
<!-- context:end -->

## Connections
- [[C3 cut playback, 3-axis and 3+2]] - `references` [EXTRACTED]
- [[First post-processor target Mazak ISO on a VARIAXIS 630-5X with an M640M]] - `references` [EXTRACTED]
- [[Product readiness (section 14) how each part of the Phase 4 product fits the core without redesign]] - `references` [EXTRACTED]
- [[Q3 output, post-processors and G-code for our own controllers]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_33