---
source_file: "docs/ROADMAP.md"
type: "document"
community: "Community 292"
location: "L38"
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
> | #1 | Face ID and tool-role provenance record | planned, next. Built today: `PatchId` (node, face, instance) on every answer |
> | #2 | Local-frame float32 precision guard | planned. Built today: bricks in the frame of their own cell, with an error bound per cell |
> | #3 | Directed rounding behind a trait, and Linux CI | planned. Built today: outward rounding by `nextafter` on the processor |
> | #4 | Seam-free canonical primitives | planned. Built today: fingerprints that ignore seams, position and orientation |
> | #5 | `.shape.json` frozen as a wire format | planned. Built today: the shape file, version 1, deterministic |
> | #20, first part | Shapes written in Python, saved as `.shape.json` | planned. Built today: Python loads parts and runs simulations |
> | #6 | Field certification apart from process data and motion | planned. Built today: the layering of the modules, checked in the build |
> | #7 | Onboarding and reproducibility | planned. Built today: build scripts, generated test models, example shape files |
> | Gate 1 | The owner's review of Phase 1 | after #7 |
> | **Phase 1.5** | **Live surface without a mesh, inspection and DFM** | **planned** |
> | #8 | Live surface without a mesh: Plan A against Plan B | planned. Built today: a mesh drawn by the engine, clicks cast through the field |
> | #9 | Scan read-outs by status, coverage per face | planned. Built today: the map from an STL scan to the part |
> | #10 | Curvature on the winning leaf, crease checks by Face ID | planned. Built today: gradient and face on every answer |
> | #11 | Relations between bodies, DFM queries | planned. Built today: least clearance of a tool against part and fixture |
> | #12 | Dual contouring with sharp edges from Face IDs | planned. Built today: dual contouring, checked against the field |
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
> | Q5 | Inspection (CMM) | planned. Built today: a scan compared with the part, in the viewer |
> | #21 | Derivatives by parameter, boundary integrals | planned. Built today: named parameters, many versions in one call |
> | #22 | Meshes with a certified tolerance, selective STEP export | planned. Built today: display meshes checked against the field |
>
> **The order.** In Phase 1 it is the order that was built. In the later phases it follows what each
>
> *… 2 more lines in the source.*

Open in VS Code: [docs/ROADMAP.md:38](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ROADMAP.md:38)
<!-- context:end -->

## Connections
- [[PatchId]] - `references` [INFERRED]
- [[Roadmap every phase and step of the plan]] - `contains` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Community_292