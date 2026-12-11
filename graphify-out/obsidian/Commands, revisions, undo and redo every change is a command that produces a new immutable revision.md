---
source_file: "docs/ARCHITECTURE.md"
type: "rationale"
community: "Community 3"
location: "L1086"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_3
---

# Commands, revisions, undo and redo: every change is a command that produces a new immutable revision

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

**Why:** Undo is moving the head back one revision, so there are no inverse operations to get wrong

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 1. The design in one page
> 12. **One engine facade with three faces (C++, Python, HTTP service).** Every change to a project
>     is a command, and undo is a walk back through immutable revisions (section 12).

Open in VS Code: [docs/ARCHITECTURE.md:80](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:80)

Groups it belongs to:

- Product-ready mechanisms: facade, jobs, commands, project model, importers: with [[The facade Engine and Project; one facade with three faces, no global state, versioned]], [[Jobs anything longer than a frame runs as a cancellable job with progress; JobContext lives in core]], [[Project model (section 12.4) Project, Part, Assembly, Resources, Graph now; Stock, Setup, Tool, Operation, Toolpath, Post later]], [[Importers, exporters and diagnostics (section 12.5) Importer, Diagnostic, ImportResult]]
<!-- context:end -->

## Connections
- [[Commands as built in step 2c eleven typed commands applied all or none, History holds whole shapes, no branches yet; the JSON command record comes with the service (P4)]] - `references` [EXTRACTED]
- [[Edits are commands on the field graph (undo, redo, history)]] - `references` [INFERRED]
- [[Engine API (section 12) what product-ready from day one means in code]] - `references` [EXTRACTED]
- [[Product readiness (section 14) how each part of the Phase 4 product fits the core without redesign]] - `references` [EXTRACTED]
- [[S6 every change to a project is a command that produces a new immutable revision]] - `semantically_similar_to` [INFERRED]
- [[The Graph is a value an edit returns a new version and old versions stay valid]] - `references` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Community_3