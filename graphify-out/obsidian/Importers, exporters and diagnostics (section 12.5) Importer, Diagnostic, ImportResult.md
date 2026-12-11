---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Community 3"
location: "L1138"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_3
---

# Importers, exporters and diagnostics (section 12.5): Importer, Diagnostic, ImportResult

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 12. Engine API, jobs, commands and the project model
> This section is what "product-ready from day one" means in code. It is introduced in P1 and P2 in
> its smallest useful form, so that the command-line tool and the tests are already clients of it,
> and grows as each phase needs.

Open in VS Code: [docs/ARCHITECTURE.md:1138](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:1138)

Groups it belongs to:

- Product-ready mechanisms: facade, jobs, commands, project model, importers: with [[The facade Engine and Project; one facade with three faces, no global state, versioned]], [[Jobs anything longer than a frame runs as a cancellable job with progress; JobContext lives in core]], [[Commands, revisions, undo and redo every change is a command that produces a new immutable revision]], [[Project model (section 12.4) Project, Part, Assembly, Resources, Graph now; Stock, Setup, Tool, Operation, Toolpath, Post later]]
<!-- context:end -->

## Connections
- [[Diagnostic]] - `implements` [EXTRACTED]
- [[Engine API (section 12) what product-ready from day one means in code]] - `references` [EXTRACTED]
- [[ImportResult]] - `implements` [EXTRACTED]
- [[Importer]] - `implements` [EXTRACTED]
- [[Importers and exporters are plugins behind interfaces]] - `references` [INFERRED]
- [[Module io (fgio, P1) importer and exporter interfaces, byte sources, import results, entity census]] - `references` [INFERRED]
- [[Never fail silently is enforced by construction an importer produces data or a Diagnostic for every entity]] - `references` [EXTRACTED]
- [[STL is the second importer (P4) a triangle mesh is a face set of planar faces]] - `references` [EXTRACTED]
- [[StepImporter]] - `implements` [INFERRED]

#graphify/concept #graphify/EXTRACTED #community/Community_3