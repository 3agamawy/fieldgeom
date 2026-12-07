---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Community 83"
location: "L1052"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_83
---

# Jobs: anything longer than a frame runs as a cancellable job with progress; JobContext lives in core

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

**Why:** The engine never blocks its caller, and a cancelled job publishes nothing

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 11. Compute backends
> - The CPU reference backend is the definition of correct. It is float64, interval-based and
>   deterministic at any thread count (reductions use index-ordered tie-breaks and a fixed summation
>   order).
> - The CUDA backend must return results within the stated bound of the reference's. The same test
>   suites run against both backends through this interface.
> - No file outside `fg::gpu` includes a CUDA header. The build works with no toolkit installed.
> - Because everything above this interface is backend-neutral, a different GPU technology is one
>   more backend and not a redesign. That matters for the open question of where the GPU runs
>   (section 13.5).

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

#graphify/concept #graphify/EXTRACTED #community/Community_83