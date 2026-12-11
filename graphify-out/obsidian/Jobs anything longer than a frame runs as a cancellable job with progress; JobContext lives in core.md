---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Community 3"
location: "L1052"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_3
---

# Jobs: anything longer than a frame runs as a cancellable job with progress; JobContext lives in core

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

**Why:** The engine never blocks its caller, and a cancelled job publishes nothing

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 9. Identity and provenance
> - A stable name for a face **across re-imports**. When a customer edits the part in their CAD
>   system and exports again, entity ids change. Matching old faces to new ones needs the names some
>   systems write into the file, or the geometric signature. The table holds both. The matching
>   itself is not planned before P6 shows what your files contain.
> - A name for each separate region when one face is cut into several pieces by other features. That
>   is the persistent-naming problem of history-based CAD (Farjana and Han 2018, still not
>   retrieved). It is derived data and is left to M7. The core does not need to change for it,
>   because the pieces are always subsets of one `(node, face, instance)`.

Open in VS Code: [docs/ARCHITECTURE.md:1052](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:1052)

Groups it belongs to:

- Product-ready mechanisms: facade, jobs, commands, project model, importers: with [[The facade Engine and Project; one facade with three faces, no global state, versioned]], [[Commands, revisions, undo and redo every change is a command that produces a new immutable revision]], [[Project model (section 12.4) Project, Part, Assembly, Resources, Graph now; Stock, Setup, Tool, Operation, Toolpath, Post later]], [[Importers, exporters and diagnostics (section 12.5) Importer, Diagnostic, ImportResult]]
<!-- context:end -->

## Connections
- [[Engine API (section 12) what product-ready from day one means in code]] - `references` [EXTRACTED]
- [[ImportJob]] - `implements` [INFERRED]
- [[JobContext]] - `implements` [EXTRACTED]
- [[JobProgress]] - `implements` [EXTRACTED]
- [[Long-running work runs as cancellable jobs with progress]] - `references` [INFERRED]
- [[R7 an import job runs on its own thread, polls for cancel and publishes its result only on success]] - `semantically_similar_to` [INFERRED]
- [[Results of a job do not depend on scheduling or on the number of threads]] - `references` [EXTRACTED]
- [[Service interface (section 12.6) versioned HTTP protocol, chunked uploads, server-sent events, binary downloads by hash]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_3