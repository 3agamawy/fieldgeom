---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Product Readiness and Identity"
location: "L965"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Product_Readiness_and_Identity
---

# Engine API (section 12): what product-ready from day one means in code

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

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

Open in VS Code: [docs/ARCHITECTURE.md:965](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:965)
<!-- context:end -->

## Connections
- [[Commands, revisions, undo and redo every change is a command that produces a new immutable revision]] - `references` [EXTRACTED]
- [[Importers, exporters and diagnostics (section 12.5) Importer, Diagnostic, ImportResult]] - `references` [EXTRACTED]
- [[Jobs anything longer than a frame runs as a cancellable job with progress; JobContext lives in core]] - `references` [EXTRACTED]
- [[Module api (fgapi) engine facade, job system, importer and exporter registry]] - `references` [INFERRED]
- [[Product-ready from day one the engine and the app are separate]] - `references` [INFERRED]
- [[Project model (section 12.4) Project, Part, Assembly, Resources, Graph now; Stock, Setup, Tool, Operation, Toolpath, Post later]] - `references` [EXTRACTED]
- [[Service interface (section 12.6) versioned HTTP protocol, chunked uploads, server-sent events, binary downloads by hash]] - `references` [EXTRACTED]
- [[The facade Engine and Project; one facade with three faces, no global state, versioned]] - `references` [EXTRACTED]
- [[docsARCHITECTURE]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Product_Readiness_and_Identity