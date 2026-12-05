---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Product Readiness and Identity"
location: "L1099"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Product_Readiness_and_Identity
---

# Importers, exporters and diagnostics (section 12.5): Importer, Diagnostic, ImportResult

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 12. Engine API, jobs, commands and the project model › 12.4 Project model
> - A project is saved as a small text file (the model, in canonical JSON) plus its resources, each
>   in a file named by its hash. The text file can be read, compared and versioned. The original CAD
>   file is kept as a resource, so a part can be re-imported by a newer reader.
> - Toolpaths record the revision they were generated from. A toolpath whose inputs have changed
>   since is known to be stale without recomputing anything.
> - The later blocks are sketched in `docs/PRODUCT_ROADMAP.md`. Nothing of them is built before its
>   phase.
>

Open in VS Code: [docs/ARCHITECTURE.md:1106](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:1106)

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

#graphify/concept #graphify/EXTRACTED #community/Product_Readiness_and_Identity