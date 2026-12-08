---
source_file: "docs/ARCHITECTURE.md"
type: "rationale"
community: "Community 3"
location: "L1010"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_3
---

# The facade: Engine and Project; one facade with three faces, no global state, versioned

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

**Why:** A feature that exists in one face exists in all three, because there is one implementation

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 9. Identity and provenance
> *As built in step 2c* (`DECISIONS.md`, L1 to L15). The records are in `fg::graph`
> (`graph/feature.h`): `Feature`, `FaceName` (role, number, and the node and face it comes from now),
> `FaceRef`, `Datum`, and a catalogue of 27 kinds with a rule per role. They are stored in the shape
> file. `owner_of` turns a `PatchId` into the feature and face name, and `resolve` turns a reference
> into faces, by name only. What state a feature is in is worked out in a module of its own,
> `fg::feature` (`feature/check.h`), which needs the compiled field: it samples the field on each
> named face. Not built: recognising features in an import, datums taken from faces, names for the
> pieces of a face that is cut in two, and the tree of features in the view page.

Open in VS Code: [docs/ARCHITECTURE.md:1010](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:1010)

Groups it belongs to:

- Product-ready mechanisms: facade, jobs, commands, project model, importers: with [[Jobs anything longer than a frame runs as a cancellable job with progress; JobContext lives in core]], [[Commands, revisions, undo and redo every change is a command that produces a new immutable revision]], [[Project model (section 12.4) Project, Part, Assembly, Resources, Graph now; Stock, Setup, Tool, Operation, Toolpath, Post later]], [[Importers, exporters and diagnostics (section 12.5) Importer, Diagnostic, ImportResult]]
<!-- context:end -->

## Connections
- [[ApiVersion]] - `implements` [EXTRACTED]
- [[Deterministic, seeded, no hidden global state]] - `references` [INFERRED]
- [[Engine_1]] - `implements` [EXTRACTED]
- [[Engine API (section 12) what product-ready from day one means in code]] - `references` [EXTRACTED]
- [[S5 one facade fgapi with three faces (C++, Python, HTTP service); clients contain no geometry code]] - `semantically_similar_to` [INFERRED]
- [[Stable, versioned engine API (C++, Python, service interface)]] - `references` [INFERRED]
- [[The fourteen positions that needed approval]] - `references` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Community_3