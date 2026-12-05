---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Product Readiness and Identity"
location: "L1013"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Product_Readiness_and_Identity
---

# Jobs: anything longer than a frame runs as a cancellable job with progress; JobContext lives in core

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

**Why:** The engine never blocks its caller, and a cancelled job publishes nothing

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 12. Engine API, jobs, commands and the project model › 12.1 The facade
> - **No global state.** Two `Engine` objects in one process do not know about each other. The seed
>   for anything random is in `EngineConfig`.
> - **One facade, three faces.** The C++ API is this facade. The Python module wraps it. The service
>   exposes it over HTTP. A feature that exists in one exists in all three, because there is one
>   implementation.
> - **Versioned.** The facade, the service protocol and the file format each carry a version number.
>   A client states the version it was built for and is refused clearly when it is too old or too
>   new.

Open in VS Code: [docs/ARCHITECTURE.md:1013](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:1013)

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

#graphify/concept #graphify/EXTRACTED #community/Product_Readiness_and_Identity