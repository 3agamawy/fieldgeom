---
source_file: "docs/ROADMAP.md"
type: "document"
community: "Community 292"
location: "L42"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Community_292
---

# All steps in order

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[ROADMAP|docs/ROADMAP.md]] › Roadmap: every phase and step of the plan
> **All steps in order**
>
> "Built today" is short for **Implemented & Measured**. The figures are under each step.
>
> | Step | What it delivers | Status |
> |---|---|---|
> | **Phase 1** | **STEP in, distance-field engine, see it** | **in progress** |
> | P0 | Repository, build, test runner, benchmark harness | done |
> | P1 | STEP reader, with a first view | done, 2026-12-03 |
> | Gate S1 | The owner checks the views and the sample files | passed, 2026-12-05 |
> | P2 | B-rep to field: the float64 reference, with slices | done, 2026-12-05 and 2026-12-06 |
> | View | The view, finished | done, 2026-12-06 |
> | P3 | GPU evaluation: the speed check, then the engine on the GPU | done, 2026-12-07 and 2026-12-08 |
> | P5 | Freeform faces, on the processor and on the GPU | done, 2026-12-08 and 2026-12-09 |
> | P4 | The web viewer | built, marks measured on 2026-12-10. The owner's own check is to come |
> | P6 | Hardening on real files | run on 2026-12-09 and 2026-12-10. Two of seven items are open |
> | #1 | Face ID and tool-role provenance record | done, 2026-12-10: one record of 64 bits on every answer, marks 60 to 65 pass. The owner kept the 64 bits for now (U46) |
> | #2 | Local-frame float32 precision guard | done, 2026-12-10: checked 2,000 mm from the origin, 0 of 46,000 points outside the bound. The engine needed no change |
> | #3 | Directed rounding behind a trait, and Linux CI | built, 2026-12-10: marks 70 to 73 pass on the processor and on the GPU. The Linux build is written and has not run |
> | #4 | Seam-free canonical primitives | done, 2026-12-10: marks 75 to 77 pass. The answers had no seam. The equation text of a design had one, and it is fixed |
> | #5 | `.shape.json` frozen as a wire format | done, 2026-12-10: `schema_version` 1, a published schema, marks 78 to 82 pass. What the format promises waits for the owner at Gate 1 (U44) |
> | #20, first part | Shapes written in Python, saved as `.shape.json` | done, 2026-12-10: `python/fieldgeom/shapes.py`, marks 83 to 87 pass. The rest of #20 stays in Phase 3 |
> | #6 | Field certification apart from process data and motion | done, 2026-12-10: marks 88 to 90 pass. The build check holds the names `process` and `motion`, and no engine code had to change |
> | #7 | Onboarding and reproducibility | done, 2026-12-10, without a licence, which the owner dropped (U45): marks 91 to 93 pass |
> | Gate 1 | The owner's review of Phase 1 | **reached on 2026-12-10: waiting for the owner** |
> | **Phase 1.5** | **Three surface paths side by side, inspection and DFM** | **planned** |
> | #8 | Three surface paths side by side: today's checked triangles, Plan A and Plan B | planned. Built today: a triangle surface drawn from the field and checked against it, clicks cast through the field |
> | #9 | Scan read-outs by status, coverage per face | planned. Built today: the map from an STL scan to the part |
> | #10 | Curvature on the winning leaf, crease checks by Face ID | planned. Built today: gradient and face on every answer |
> | #11 | Relations between bodies, DFM queries | planned. Built today: least clearance of a tool against part and fixture |
> | #12 | Dual contouring with sharp edges from Face IDs | planned. Built today: dual contouring, checked against the field |
> | #23 | Round features recognised on an imported part: holes, bores and cones | planned, added on 2026-12-11. Built today: every face of an imported part with its surface, edges and neighbours, and feature states for designs |
> | #24 | Edits of a recognised feature as field operations, with undo: resize, move, remove | planned, added on 2026-12-11. Built today: named sizes and edit commands with undo, for designs only |
> | #25 | Viewer and service surface for the engine controls that exist: sizes, features with their state, undo and redo, the provenance record, the fingerprint check, datums and notes | planned, added on 2026-12-11. Built today: each of these in the engine, and in the viewer the sizes of the shape behind a clicked face |
> | #26 | Warm re-evaluation in place when a parameter changes | planned, added on 2026-12-11. Built today: the same design with other sizes, from Python and C++, with only the changed faces worked out again |
> | #27 | A "dirty, re-check needed" mark on earlier results after an edit | planned, added on 2026-12-11. Built today: feature states are worked out anew after every edit. Nothing marks an earlier result as stale |
> | **Phase 2** | **Cuts, and CAM for the shop floor** | **planned** |
> | C1 | Cusp test and the tool-sweep tests | planned. The spec is written |
> | C2 | Guaranteed interval culling for tool sweeps, 500,000 cutter locations | planned |
> | C3 | Cut playback, 3-axis and 3+2 | planned |
> | #13 | Calibrated tool twin with two envelopes | planned. Built today: tools as sets of balls, in simulations |
> | #14 | G-code certifier before cycle start | planned |
> | C4 | Simple toolpath generators | planned |
> | #15 | Cutter offsets by support functions | planned |
> | #16 | Integrals with bounds | planned |
> | #17 | Tools that do not spin, and force per flute | planned |
> | Gate G1 | Thesis check: the GPU against the processor at equal error | planned |
> | **Phase 3** | **Deeper engine** | **planned** |
> | M4 | Continuous 5-axis swept volumes | planned |
> | #18 | Interval gradients | planned. Built today: value ranges over boxes |
> | #19 | Exact distance through Boolean cuts | planned. Built today: exact for designs without offsets, by a table of faces and edges |
> | M5 | Curve tracing as field intersection, and 3D constant engagement | planned |
> | M6 | Accessibility and sequencing | planned |
> | M7 | CAD modelling layer | planned. Built today: the feature layer of P2 |
> | #20, the rest | Python authoring layer: sub-assemblies, constraints, bindings to processes | planned. Its first part runs in Phase 1, after #5 |
> | **Phase 4** | **The CAD/CAM product, built last** | **plan only** |
> | Q1 | CAD application | planned |
> | Q2 | CAM application | planned |
> | Q3 | Post-processors and G-code output | planned |
> | Q4 | Drawings and 2D import | planned |
>
> *… 7 more lines in the source.*

Open in VS Code: [docs/ROADMAP.md:42](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ROADMAP.md:42)
<!-- context:end -->

## Connections
- [[Roadmap every phase and step of the plan]] - `contains` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Community_292