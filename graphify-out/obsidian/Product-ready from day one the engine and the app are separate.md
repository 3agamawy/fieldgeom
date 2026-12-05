---
source_file: "docs/PROJECT_BRIEF.md"
type: "rationale"
community: "Product Readiness and Identity"
location: "L21"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Product_Readiness_and_Identity
---

# Product-ready from day one: the engine and the app are separate

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsPROJECT_BRIEF|docs/PROJECT_BRIEF.md]]
> - Product-ready from day one. The engine and the app are separate: the engine exposes a stable, versioned API (C++, Python and a service interface), and every UI, including the Phase 1 viewer, is a client of it. Long-running work runs as cancellable jobs with progress reporting, and the engine never blocks the UI. Edits are commands on the field graph (undo/redo, history). Picking and selection us …

Open in VS Code: [docs/PROJECT_BRIEF.md:21](vscode://file/C:/Users/3agamawy/fieldgeom/docs/PROJECT_BRIEF.md:21)
<!-- context:end -->

## Connections
- [[Decisions already made (brief section 2)]] - `references` [EXTRACTED]
- [[Design principles]] - `references` [INFERRED]
- [[Edits are commands on the field graph (undo, redo, history)]] - `references` [EXTRACTED]
- [[Engine API (section 12) what product-ready from day one means in code]] - `references` [INFERRED]
- [[Importers and exporters are plugins behind interfaces]] - `references` [EXTRACTED]
- [[Long-running work runs as cancellable jobs with progress]] - `references` [EXTRACTED]
- [[Persistent identity (patch_id) each surface patch maps back to its face and assembly instance]] - `references` [EXTRACTED]
- [[Project model Project, Parts and assemblies, Stock, Setups, Tools, Operations, Toolpaths, Post-processors]] - `references` [EXTRACTED]
- [[S5 one facade fgapi with three faces (C++, Python, HTTP service); clients contain no geometry code]] - `references` [INFERRED]
- [[Stable, versioned engine API (C++, Python, service interface)]] - `references` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Product_Readiness_and_Identity