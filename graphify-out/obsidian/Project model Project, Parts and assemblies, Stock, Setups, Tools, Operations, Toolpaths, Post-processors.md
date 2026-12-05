---
source_file: "docs/PROJECT_BRIEF.md"
type: "concept"
community: "Product Readiness and Identity"
location: "L21"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Product_Readiness_and_Identity
---

# Project model: Project, Parts and assemblies, Stock, Setups, Tools, Operations, Toolpaths, Post-processors

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsPROJECT_BRIEF|docs/PROJECT_BRIEF.md]]
> - Product-ready from day one. The engine and the app are separate: the engine exposes a stable, versioned API (C++, Python and a service interface), and every UI, including the Phase 1 viewer, is a client of it. Long-running work runs as cancellable jobs with progress reporting, and the engine never blocks the UI. Edits are commands on the field graph (undo/redo, history). Picking and selection us …

Open in VS Code: [docs/PROJECT_BRIEF.md:21](vscode://file/C:/Users/3agamawy/fieldgeom/docs/PROJECT_BRIEF.md:21)
<!-- context:end -->

## Connections
- [[Data-model sketches of later records Selection, Sketch, Feature, Stock, Setup, Tool, Operation, Toolpath, Post, Machine, Drawing, InspectionPlan]] - `references` [INFERRED]
- [[P4 upload and viewer, the first client of the engine API]] - `references` [EXTRACTED]
- [[Product-ready from day one the engine and the app are separate]] - `references` [EXTRACTED]
- [[Project model (section 12.4) Project, Part, Assembly, Resources, Graph now; Stock, Setup, Tool, Operation, Toolpath, Post later]] - `references` [INFERRED]
- [[Q2.1 Setups (the stock may be the result of the previous setup)]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Product_Readiness_and_Identity