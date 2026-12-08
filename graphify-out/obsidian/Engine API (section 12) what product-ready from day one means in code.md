---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Community 3"
location: "L1004"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_3
---

# Engine API (section 12): what product-ready from day one means in code

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 9. Identity and provenance
> **Features, from step 2** (`specs/P2.md`, section 9; `DECISIONS.md`, U19). The feature layer is the
> `Feature` record of `PRODUCT_ROADMAP.md`, section 4, built early, with datums beside it. A feature
> names its faces by role, and a reference is stored as data (feature, role, origin, number) that
> resolves to a `PatchId`, so it survives a feature being rebuilt from other nodes. A name that is
> lost is reported and never replaced by the nearest face. The layer is records over the graph: it
> adds no evaluation code. "Feature" means a design feature everywhere; the part of a patch that a
> point lies on (face interior, edge or vertex) is an `ElementRef`.

Open in VS Code: [docs/ARCHITECTURE.md:1004](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:1004)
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

#graphify/concept #graphify/EXTRACTED #community/Community_3