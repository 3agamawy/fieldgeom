---
source_file: "docs/PROJECT_BRIEF.md"
type: "concept"
community: "Product Readiness and Identity"
location: "L21"
tags:
  - graphify/concept
  - graphify/INFERRED
  - community/Product_Readiness_and_Identity
---

# Edits are commands on the field graph (undo, redo, history)

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsPROJECT_BRIEF|docs/PROJECT_BRIEF.md]]
> - Product-ready from day one. The engine and the app are separate: the engine exposes a stable, versioned API (C++, Python and a service interface), and every UI, including the Phase 1 viewer, is a client of it. Long-running work runs as cancellable jobs with progress reporting, and the engine never blocks the UI. Edits are commands on the field graph (undo/redo, history). Picking and selection us …

Open in VS Code: [docs/PROJECT_BRIEF.md:21](vscode://file/C:/Users/3agamawy/fieldgeom/docs/PROJECT_BRIEF.md:21)
<!-- context:end -->

## Connections
- [[Commands, revisions, undo and redo every change is a command that produces a new immutable revision]] - `references` [INFERRED]
- [[Product-ready from day one the engine and the app are separate]] - `references` [EXTRACTED]
- [[S3 the graph is an immutable value; an edit returns a new version]] - `conceptually_related_to` [INFERRED]
- [[S6 every change to a project is a command that produces a new immutable revision]] - `references` [INFERRED]
- [[What stays fixed from Phase 1 to Phase 4 seven properties of the engine]] - `references` [EXTRACTED]

#graphify/concept #graphify/INFERRED #community/Product_Readiness_and_Identity