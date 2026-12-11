---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Community 3"
location: "L1111"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_3
---

# Project model (section 12.4): Project, Part, Assembly, Resources, Graph now; Stock, Setup, Tool, Operation, Toolpath, Post later

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture
> **11. Compute backends**
>
> ```cpp
> namespace fg {
> class Backend {                       // CPU reference now, CUDA in P3
>  public:
>   virtual std::unique_ptr<eval::Evaluator> make_evaluator(const compile::Program&) = 0;
>   virtual std::unique_ptr<cache::SpatialIndex> make_index(IndexKind) = 0;
>   virtual BackendInfo info() const = 0;      // name, precision, device
>   virtual ~Backend() = default;
> };
> }
> ```
>
> - The CPU reference backend is the definition of correct. It is float64, interval-based and
>   deterministic at any thread count (reductions use index-ordered tie-breaks and a fixed summation
>   order).
> - The CUDA backend must return results within the stated bound of the reference's. The same test
>   suites run against both backends through this interface.
> - No file outside `fg::gpu` includes a CUDA header. The build works with no toolkit installed.
> - Because everything above this interface is backend-neutral, a different GPU technology is one
>   more backend and not a redesign. That matters for the open question of where the GPU runs
>   (section 13.5).
>

Open in VS Code: [docs/ARCHITECTURE.md:1112](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:1112)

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

#graphify/concept #graphify/EXTRACTED #community/Community_3