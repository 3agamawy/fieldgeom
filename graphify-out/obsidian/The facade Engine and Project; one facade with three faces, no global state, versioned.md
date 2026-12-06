---
source_file: "docs/ARCHITECTURE.md"
type: "rationale"
community: "Product Readiness and Identity"
location: "L971"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Product_Readiness_and_Identity
---

# The facade: Engine and Project; one facade with three faces, no global state, versioned

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

**Why:** A feature that exists in one face exists in all three, because there is one implementation

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 1. The design in one page
> 8. **An imported solid is one leaf, a "face set".** Its value is the exact distance to the nearest
>    point of its faces, found directly on the trimmed analytic surfaces. It is not converted to a
>    Boolean expression and not tessellated (section 4).
> 9. **The sign comes from the nearest face, edge or vertex**, using the topology that STEP states
>    explicitly. A second, independent method checks it in the tests and takes over at the few
>    features where the first cannot decide (section 4.4).
> 10. **The tolerance of the file is measured on import and is part of every error bound**
>     (section 4.5).
> 11. **A face the engine cannot evaluate exactly yet is kept as a "bound-only" face. Nothing is
>     dropped.** Results that could depend on such a face say so (section 4.6).
> 12. **One engine facade with three faces (C++, Python, HTTP service).** Every change to a project
>     is a command, and undo is a walk back through immutable revisions (section 12).
> 13. **Web stack:** a small C++ service in front of the engine, and a browser UI in TypeScript with
>     React and three.js. All proposed dependencies are permissively licensed (section 13).
> 14. **Where the GPU runs for customers stays open.** Four options are laid out and the engine does
>     not depend on the choice (section 13.5).

Open in VS Code: [docs/ARCHITECTURE.md:75](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:75)

Groups it belongs to:

- Product-ready mechanisms: facade, jobs, commands, project model, importers: with [[Jobs anything longer than a frame runs as a cancellable job with progress; JobContext lives in core]], [[Commands, revisions, undo and redo every change is a command that produces a new immutable revision]], [[Project model (section 12.4) Project, Part, Assembly, Resources, Graph now; Stock, Setup, Tool, Operation, Toolpath, Post later]], [[Importers, exporters and diagnostics (section 12.5) Importer, Diagnostic, ImportResult]]
<!-- context:end -->

## Connections
- [[ApiVersion]] - `implements` [EXTRACTED]
- [[Deterministic, seeded, no hidden global state]] - `references` [INFERRED]
- [[Engine]] - `implements` [EXTRACTED]
- [[Engine API (section 12) what product-ready from day one means in code]] - `references` [EXTRACTED]
- [[S5 one facade fgapi with three faces (C++, Python, HTTP service); clients contain no geometry code]] - `semantically_similar_to` [INFERRED]
- [[Stable, versioned engine API (C++, Python, service interface)]] - `references` [INFERRED]
- [[The fourteen positions that needed approval]] - `references` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Product_Readiness_and_Identity