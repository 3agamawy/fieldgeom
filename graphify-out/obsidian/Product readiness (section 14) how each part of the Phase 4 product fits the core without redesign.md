---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Product Readiness and Identity"
location: "L1271"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Product_Readiness_and_Identity
---

# Product readiness (section 14): how each part of the Phase 4 product fits the core without redesign

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture
> **14. Product readiness (CAD and CAM)**
>
> How each part of the Phase 4 product fits the core above without redesign. Interfaces only. Nothing
> here is built before its phase. The breakdown of Phase 4 and the hooks each earlier phase must
> leave are in `docs/PRODUCT_ROADMAP.md`.
>
> **Project model.** Section 12.4. Parts, assemblies, stock, setups, tools, operations, toolpaths and
> posts are records that refer to field nodes by id and to faces by `PatchId`. The field graph is the
> single geometric model under all of them.
>
> **Parametric editing.** Numeric arguments are literals or named parameters. An edit is a command
> that produces a new `Graph` value. Recompiling and comparing leaves by id gives the region to
> rebuild (section 5), so re-evaluation after a parameter change costs in proportion to what changed.
> Feature history is an ordered view over the same nodes: `suppressed` and stable ids are already
> there (the brief decides both views, API first, history in M7).
>
> **Undo and redo.** Section 12.3. A consequence of immutable revisions, not a separate mechanism.
>
> **Serialization.** One canonical JSON document: a schema version, the parameter table, and the
> nodes sorted by id, each with its kind, inputs, arguments, resources and name. Numbers are written
> in the shortest form that reads back to the same float64. The same project always produces the
> same bytes, so files can be compared as text and `diff` can report added, removed and changed nodes
> by id. Imported data is referenced by hash and stored beside it.
>
> **Persistent identity and picking.** Every evaluation result carries a `PatchId` (section 9). Mesh
> triangles, slices, mass-property contributions, deviation reports, probe points and toolpath
> targets inherit it. Picking is a ray cast that returns it. Design-side names are node names plus
> face numbers. Manufacturing provenance is the sweep node plus the move index. Both are the same
> mechanism.
>
> **Mass properties.** `query::mass_properties` uses only `range`, which every leaf must provide
> anyway for culling. Results are enclosures, so the error bound is the half-width. Closed forms for
> sphere, box and torus give the pass criteria in M7. Saye 2015, retrieved on 2026-12-04 and not read
> yet, is the candidate for faster convergence.
>
> **Mesh extraction.** Dual contouring (Ju 2002) over the cache's boundary cells. The inputs it needs
> are surface crossings on cell edges and normals there, which `eval` returns with bounds. Because
> each crossing carries a `PatchId`, sharp edges are found exactly as changes of patch across a cell
> and feature vertices can be placed on the intersection of the named faces. The mesh error bound is
> checked with the certified distance tier and not with the raw field value. Every triangle carries
> its patch id into display and STL groups. P4 needs a first version for the viewer. M7 completes it.
>
> **Sketch profiles, blends, shell, patterns.** A 2D profile is a field in two dimensions built from
> the same node kinds. Extruding or revolving an exact 2D distance gives an exact 3D distance. Each
> blend, shell and pattern is a node kind whose distance class is known in advance (section 3.2).
> Where a feature needs a true distance from a composite that only has a bound, the `Redistance` node
> supplies it.
>
> **Toolpath format (controller-neutral).** A list of moves in the setup's work coordinate system, in
> millimetres:
>
> ```
> Move   kind: rapid | linear | arc | helix
>        end point of the tool tip, and for 5-axis the tool axis as a unit vector
>        arc: centre and plane (arcs stay arcs, they are not chopped into lines)
>        feed, spindle, coolant, tool id, operation id
>        index: its position in the program, which is the `instance` in PatchId
> ```
>
> The tool axis is a direction, not a pair of machine angles, so a toolpath is independent of the
>
> *… 46 more lines in the source.*

Open in VS Code: [docs/ARCHITECTURE.md:1271](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:1271)
<!-- context:end -->

## Connections
- [[Commands, revisions, undo and redo every change is a command that produces a new immutable revision]] - `references` [EXTRACTED]
- [[Controller-neutral toolpath format moves with the tool axis as a direction; arcs stay arcs]] - `references` [EXTRACTED]
- [[Drawing generation views from patch-id changes, sections as 2D fields, dimensions attached by PatchId]] - `references` [EXTRACTED]
- [[Identity and provenance (section 9) PatchId is (node, face, instance), from ids that are never reused]] - `references` [EXTRACTED]
- [[Inspection (CMM) probe contact is a sphere cast followed by the certified distance at the contact]] - `references` [EXTRACTED]
- [[Machine models a chain of axes with solids that are fields; collision is queryclearance]] - `references` [EXTRACTED]
- [[Mass properties as enclosures computed from ranges]] - `references` [EXTRACTED]
- [[Mesh extraction dual contouring over boundary cells, with a patch id on every triangle]] - `references` [EXTRACTED]
- [[Post-processors one per target controller behind one interface; the G-code reader is the inverse]] - `references` [EXTRACTED]
- [[Project model (section 12.4) Project, Part, Assembly, Resources, Graph now; Stock, Setup, Tool, Operation, Toolpath, Post later]] - `references` [EXTRACTED]
- [[Serialization one canonical JSON document that always produces the same bytes]] - `references` [EXTRACTED]
- [[docsARCHITECTURE]] - `references` [EXTRACTED]
- [[docsPRODUCT_ROADMAP]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Product_Readiness_and_Identity