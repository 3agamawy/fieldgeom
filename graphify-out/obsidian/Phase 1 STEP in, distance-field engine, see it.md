---
source_file: "docs/ROADMAP.md"
type: "document"
community: "Community 165"
location: "L119"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Community_165
---

# Phase 1: STEP in, distance-field engine, see it

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[ROADMAP|docs/ROADMAP.md]] › Roadmap: every phase and step of the plan
> **Phase 1: STEP in, distance-field engine, see it**
>
> The first deliverable: upload a STEP model, the engine converts it to its signed-distance
> representation on the GPU, and the owner can see it, probe it and check that it is correct. The
> steps are in the order they were built. Five of them were counted as build steps 1 to 5
> ([[docsCOST_PLAN|COST_PLAN.md]]), which is where the names of the reports STEP3 to STEP5 come from.
>
> **P0. Foundation**
>
> - **What it is:** repository, build, test runner and benchmark harness.
> - **Implemented & Measured:** one build script with two presets, MSVC and clang-cl, both on Windows
>   ([[docsDECISIONS|DECISIONS.md]], T2). The full test suites stood at 504 of 504 with both compilers
>   after P6 ([[reportsP6|reports/P6.md]], 2026-12-10).
>
> **P1. STEP reader, with a first view (build step 1)**
>
> - **What it is:** our own read-only STEP reader: the exchange file of ISO 10303-21, geometry and
>   topology for AP203, AP214 and AP242, units converted to millimetres, assemblies, validation of
>   the topology and the measured tolerance. With it `fg inspect`, which reports what a file holds
>   and what was not converted, and `fg view`, which writes a page with a 3D outline of the model's
>   edges.
> - **Implemented & Measured:** its twelve criteria pass ([[reportsP1|reports/P1.md]], 2026-12-03;
>   [[specsP1|specs/P1.md]]). Of 10,000 corrupted copies, none crashed or hung the reader. The entity table was checked against four public schema files: 135 entities, no mismatch
>   ([[docsTASKS|TASKS.md]], P1.0).
> - **Left for a later step, as the brief says:** B-spline surfaces and surfaces of revolution and
>   extrusion were recognised and reported here, and handled in P5.
>
> **Gate S1**
>
> A hard stop after P1: the owner checked the views and the sample files before anything of P2
> started. It was opened on 2026-12-05 ([[docsDECISIONS|DECISIONS.md]], U18 to U20).
>
> **P2. B-rep to field, with slices (build step 2)**
>
> - **What it is:** the float64 reference on the processor: core types, outward-rounded intervals,
>   primitives, the graph, and the face-set leaf, which gives the signed distance to the trimmed
>   faces of an imported solid, with value, gradient, error bound and `PatchId` on every answer. It
>   was built in its slimmed form ([[docsCOST_PLAN|COST_PLAN.md]]) and in four parts: 2a, an imported
>   file as a field, with `fg probe` and slices in the view; 2b, the shape file, a field without
>   STEP; 2c, the feature layer, with named faces, datums and edits as commands with undo; 2d, edges
>   on B-spline curves, hyperbolas and parabolas.
> - **Implemented & Measured:** criteria 1 to 18 and 20 to 35 pass ([[reportsP2|reports/P2.md]],
>   2026-12-05 and 2026-12-06; [[specsP2|specs/P2.md]]). The largest error bound of the float64
>   reference on the test models is 1.87e-12 mm. On the 1,588 public files, part 2d raised the
>   certified points from 81.8% to 90.3%. An outside check against Open CASCADE 7.9.3 ran on 1,490
>   of the files at 26,956,671 points: 19 disagreements, all of them Open CASCADE's.
> - **Open:** criterion 19, the Python bindings, was left out of the slimmed form. A Python package
>   came later, with the simulations of P3.
>
> **View. The view, finished (build step 3)**
>
> - **What it is:** legend, layout and speed of the page that `fg view` writes, and a shaded 3D
>   surface for shape files, traced from the field and checked against it, which a slice cuts open.
> - **Implemented & Measured:** criteria 36, 37 and 39 pass ([[STEP3|reports/STEP3.md]],
>   2026-12-06).
> - **Open:** criterion 38, the speed on the largest file, is measured. Its targets are the owner's
>   to set.
>
> **P3. GPU evaluation (build steps 4 and 5)**
>
>
> *… 288 more lines in the source.*

Open in VS Code: [docs/ROADMAP.md:119](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ROADMAP.md:119)
<!-- context:end -->

## Connections
- [[1. Face ID and tool-role provenance record]] - `contains` [EXTRACTED]
- [[2. Local-frame float32 precision guard]] - `contains` [EXTRACTED]
- [[20, first part. Shapes written in Python_1]] - `contains` [EXTRACTED]
- [[3. Directed rounding behind a trait, and Linux CI]] - `contains` [EXTRACTED]
- [[4. Seam-free, coordinate-invariant canonical primitives]] - `contains` [EXTRACTED]
- [[5. `.shape.json` frozen as a flat, versioned wire format]] - `contains` [EXTRACTED]
- [[6. Field certification apart from process data and trajectory kinematics]] - `contains` [EXTRACTED]
- [[7. Repository onboarding and reproducibility]] - `contains` [EXTRACTED]
- [[Gate 1]] - `contains` [EXTRACTED]
- [[Gate S1]] - `contains` [EXTRACTED]
- [[P0. Foundation]] - `contains` [EXTRACTED]
- [[P1. STEP reader, with a first view (build step 1)]] - `contains` [EXTRACTED]
- [[P2. B-rep to field, with slices (build step 2)]] - `contains` [EXTRACTED]
- [[P3. GPU evaluation (build steps 4 and 5)]] - `contains` [EXTRACTED]
- [[P4. The web viewer]] - `contains` [EXTRACTED]
- [[P5. Freeform faces]] - `contains` [EXTRACTED]
- [[P6. Hardening on real files]] - `contains` [EXTRACTED]
- [[Roadmap every phase and step of the plan]] - `contains` [EXTRACTED]
- [[View. The view, finished (build step 3)]] - `contains` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Community_165