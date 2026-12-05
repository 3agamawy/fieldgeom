---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Product Readiness and Identity"
location: "L1072"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Product_Readiness_and_Identity
---

# Project model (section 12.4): Project, Part, Assembly, Resources, Graph now; Stock, Setup, Tool, Operation, Toolpath, Post later

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 12. Engine API, jobs, commands and the project model
> **12.4 Project model**
>
> Designed now, implemented only as far as each phase needs. Phase 1 implements the first block.
>
> ```
> Project        id, name, schema version, units (mm), history
>   Part         id, name, body (NodeId: the root of its field graph), import record, face table
>   Assembly     id, name, occurrences: [ id, name, target (part or assembly), transform ]
>   Resources    immutable blobs by content hash: imported B-rep data, the original file, profiles
>   Graph        every field node and named parameter
>   ---------------------------------------------------------------- Phase 2 and later
>   Stock        id, base shape (NodeId), material name
>   Setup        id, part or assembly, stock, work coordinate system (a frame), fixture (NodeId), machine
>   Tool         id, cutting profile (Profile2D), holder profile, flutes, default feeds and speeds
>   Operation    id, setup, tool, strategy and its parameters, target faces (sets of PatchId)
>   Toolpath     id, operation, moves in the controller-neutral format, the revision it was made from
>   Post         id, target controller, options
> ```
>
> - A project is saved as a small text file (the model, in canonical JSON) plus its resources, each
>   in a file named by its hash. The text file can be read, compared and versioned. The original CAD
>   file is kept as a resource, so a part can be re-imported by a newer reader.
> - Toolpaths record the revision they were generated from. A toolpath whose inputs have changed
>   since is known to be stale without recomputing anything.
> - The later blocks are sketched in `docs/PRODUCT_ROADMAP.md`. Nothing of them is built before its
>   phase.
>

Open in VS Code: [docs/ARCHITECTURE.md:1072](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:1072)

Groups it belongs to:

- Product-ready mechanisms: facade, jobs, commands, project model, importers: with [[The facade Engine and Project; one facade with three faces, no global state, versioned]], [[Jobs anything longer than a frame runs as a cancellable job with progress; JobContext lives in core]], [[Commands, revisions, undo and redo every change is a command that produces a new immutable revision]], [[Importers, exporters and diagnostics (section 12.5) Importer, Diagnostic, ImportResult]]
<!-- context:end -->

## Connections
- [[A project is saved as canonical JSON plus resources named by content hash]] - `references` [EXTRACTED]
- [[Data-model sketches of later records Selection, Sketch, Feature, Stock, Setup, Tool, Operation, Toolpath, Post, Machine, Drawing, InspectionPlan]] - `references` [EXTRACTED]
- [[Engine API (section 12) what product-ready from day one means in code]] - `references` [EXTRACTED]
- [[Module project (fgproject) project model, commands, revisions, stored resources]] - `references` [INFERRED]
- [[Product readiness (section 14) how each part of the Phase 4 product fits the core without redesign]] - `references` [EXTRACTED]
- [[Project model Project, Parts and assemblies, Stock, Setups, Tools, Operations, Toolpaths, Post-processors]] - `references` [INFERRED]

#graphify/concept #graphify/EXTRACTED #community/Product_Readiness_and_Identity