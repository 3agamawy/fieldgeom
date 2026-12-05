---
source_file: "docs/ARCHITECTURE.md"
type: "rationale"
community: "Product Readiness and Identity"
location: "L858"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Product_Readiness_and_Identity
---

# Identity and provenance (section 9): PatchId is (node, face, instance), from ids that are never reused

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture
> **9. Identity and provenance**
>
> `PatchId` is `(node, face, instance)`:
>
> - `node` is the `NodeId` of the primitive, imported solid or sweep that owns the surface at that
>   point.
> - `face` is the leaf's own face number. A box has six, a cylinder has a side and two caps, a tool
>   has one per profile segment, and an imported solid has one per STEP face, in the order of the
>   file.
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

Open in VS Code: [docs/ARCHITECTURE.md:858](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:858)
<!-- context:end -->

## Connections
- [[Drawing generation views from patch-id changes, sections as 2D fields, dimensions attached by PatchId]] - `references` [EXTRACTED]
- [[Evaluation API (section 6) Sample with value, error_bound, gradient, PatchId and Status]] - `references` [EXTRACTED]
- [[Every answer names the STEP face that produced it]] - `references` [INFERRED]
- [[Face table of an imported solid STEP entity id, name, surface kind and geometric signature]] - `references` [EXTRACTED]
- [[Mesh extraction dual contouring over boundary cells, with a patch id on every triangle]] - `references` [EXTRACTED]
- [[Not given yet a stable face name across re-imports, and names for the pieces of a split face]] - `references` [EXTRACTED]
- [[Persistent identity (patch_id) each surface patch maps back to its face and assembly instance]] - `references` [INFERRED]
- [[Product readiness (section 14) how each part of the Phase 4 product fits the core without redesign]] - `references` [EXTRACTED]
- [[The fourteen positions that needed approval]] - `references` [EXTRACTED]
- [[What a result from a face set promises certified, with rounding, in-trim and tolerance terms]] - `references` [EXTRACTED]
- [[docsARCHITECTURE]] - `references` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Product_Readiness_and_Identity