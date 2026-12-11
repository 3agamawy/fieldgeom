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

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture
> **9. Identity and provenance**
>
> `PatchId` is `(node, face, instance)`:
>
> - `node` is the `NodeId` of the primitive, imported solid or sweep that owns the surface at that
>   point.
> - `face` is the leaf's own face number. A box has six, a cylinder has a side and two caps, a tool
>   has one per profile segment, and an imported solid has one per STEP face: the index of the face
>   in the part's model, in the order of the file.
> - `instance` is an index into the program's instance table. An entry holds whichever of these
>   apply: the path of assembly occurrences from the root, the move index of a sweep, the copy index
>   of a pattern.
>
> Ids are assigned when a node is created and are never reused, so they survive parameter edits and
> edits elsewhere in the graph. On the GPU the triple is a compact leaf index plus a face number, and
> the CPU maps it back.
>
> For an imported solid a face table is kept with the leaf: for each face the STEP entity id, the
> name if the file gives one, the surface kind, and a geometric signature (surface parameters,
> bounding box, neighbours). Picking returns the `PatchId`, and the table turns it into what a person
> recognizes.
>
> What this does **not** give yet:
>
> - A stable name for a face **across re-imports**. When a customer edits the part in their CAD
>   system and exports again, entity ids change. Matching old faces to new ones needs the names some
>   systems write into the file, or the geometric signature. The table holds both. The matching
>   itself is not planned before P6 shows what your files contain.
> - A name for each separate region when one face is cut into several pieces by other features. That
>   is the persistent-naming problem of history-based CAD (Farjana and Han 2018, still not
>   retrieved). It is derived data and is left to M7. The core does not need to change for it,
>   because the pieces are always subsets of one `(node, face, instance)`.
>
> **Features, from step 2** (`specs/P2.md`, section 9; `DECISIONS.md`, U19). The feature layer is the
> `Feature` record of `PRODUCT_ROADMAP.md`, section 4, built early, with datums beside it. A feature
> names its faces by role, and a reference is stored as data (feature, role, origin, number) that
> resolves to a `PatchId`, so it survives a feature being rebuilt from other nodes. A name that is
> lost is reported and never replaced by the nearest face. The layer is records over the graph: it
> adds no evaluation code. "Feature" means a design feature everywhere; the part of a patch that a
> point lies on (face interior, edge or vertex) is an `ElementRef`.
>
> *As built in step 2c* (`DECISIONS.md`, L1 to L15). The records are in `fg::graph`
> (`graph/feature.h`): `Feature`, `FaceName` (role, number, and the node and face it comes from now),
> `FaceRef`, `Datum`, and a catalogue of 27 kinds with a rule per role. They are stored in the shape
> file. `owner_of` turns a `PatchId` into the feature and face name, and `resolve` turns a reference
> into faces, by name only. What state a feature is in is worked out in a module of its own,
> `fg::feature` (`feature/check.h`), which needs the compiled field: it samples the field on each
> named face. Not built: recognising features in an import, datums taken from faces, names for the
> pieces of a face that is cut in two, and the tree of features in the view page.
>
> **Planned (step #1, not built).** One provenance record of fixed size,
> `(surface_role, op_id, parent_a, parent_b)`, aligned to 16 bytes, is to replace the flat face and
> instance integers in the answers of the processor and the GPU, in the brick caches and in the
> payloads of the service. Roles are reserved now for original CAD faces, swept cuts, blends and the
> zones of a tool assembly (`CUTTING_FLUTE`, `NON_CENTER_CORE`, `NECK_RELIEF`, `SHANK`,
> `HOLDER_TAPER`), so that Phase 2 and M7 do not change the binary interface. How today's
> `(node, face, instance)` maps into it, and the widths of its fields, are settled in the item's own
> spec: saved selections and the service protocol will hold whatever is chosen. The user calls the
> identity a `Face ID`. In the code and in this document it is the `PatchId`.
>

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