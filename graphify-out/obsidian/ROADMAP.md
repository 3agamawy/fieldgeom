---
source_file: "docs/ROADMAP.md"
type: "document"
community: "Community 84"
location: "L1"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Community_84
---

# ROADMAP.md

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [docs/ROADMAP.md](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ROADMAP.md) · 1,074 lines

Recent commits:

- 2026-12-11 · `1777200ea` · Phase 1 up to Gate 1: steps 1 to 7, shapes in Python, viewer sizes, five planned steps
- 2026-12-10 · `98917dd85` · docs: STEP export and cutting force planned, first part of the Python layer moved to Phase 1
- 2026-12-10 · `f8f420666` · docs: one roadmap of phases and steps, new sources in the one list
- 2026-12-10 · `af03dae94` · docs: engineering roadmap of 22 items, where fieldgeom sits, references

### Full text

#### Roadmap: every phase and step of the plan

**Status on 2026-12-10.** Phase 1 is built: P1 to P6, steps #1 to #7 and the first part of #20
([[reportsSTEPS_1_TO_7|reports/STEPS_1_TO_7.md]]). It waits for the owner's review (Gate 1).
Open in Phase 1: two items of P6 (A11) and the first run of the Linux build (#3). Nothing of Phases 1.5 to 4 is started.
On 2026-12-11 the owner added five steps to Phase 1.5: #23 and #24 (U47), and #25, #26 and #27
(U49). All five are planned.

This page is the one plan of the project, in the order it is built. It holds two kinds of steps,
and they are steps of the same plan:

- the steps of the [[docsPROJECT_BRIEF|brief]], section 5: P0 to P6 (Phase 1), C1 to C4 (Phase 2), M4
  to M7 (Phase 3), Q1 to Q5 (Phase 4), and the gates;
- the 22 steps that the owner added on 2026-12-10, numbered #1 to #22 as the owner gave them
  ([[docsDECISIONS|DECISIONS.md]], U34 and U38). Each stands in the phase it belongs to. Phase 1.5
  came with them. On 2026-12-11 the owner added five more to Phase 1.5: #23 and #24 (U47), and
  #25, #26 and #27 (U49).

Everything the plan held before 2026-12-10 still holds, done or not yet done. The additions take
nothing away. Where they go beyond the brief is listed
at the end.

For every step: its pass marks are explained and confirmed with the owner before it starts, and it
ends with a report of what was measured.

**Sign convention: NEGATIVE inside (union = min). Units: millimetres.**

Two labels are used on this page and in the [[README|README]]. They are never mixed:

- **Implemented & Measured**: built, with a test or a benchmark that was run. Each figure names its
  report.
- **Planned / Roadmap (Modelled, not yet measured)**: not built. A figure under this label is
  arithmetic or an estimate, and says which.

Related pages: [[docsTASKS|TASKS.md]] (the same steps as a checklist, with the status day by day),
[[docsCOST_PLAN|COST_PLAN.md]] (the build order of Phase 1), [[docsPRODUCT_ROADMAP|PRODUCT_ROADMAP.md]]
(the breakdown of Phase 4 and what the earlier phases must leave in place),
[[REFERENCES_1|REFERENCES.md]] (the prior art each step draws on), and [[docsDECISIONS|DECISIONS.md]]
(why things are built as they are, and X1 to X8: approaches that are ruled out, so that later work
does not bring them back).

##### All steps in order

"Built today" is short for **Implemented & Measured**. The figures are under each step.

| Step | What it delivers | Status |
|---|---|---|
| **Phase 1** | **STEP in, distance-field engine, see it** | **in progress** |
| P0 | Repository, build, test runner, benchmark harness | done |
| P1 | STEP reader, with a first view | done, 2026-12-03 |
| Gate S1 | The owner checks the views and the sample files | passed, 2026-12-05 |
| P2 | B-rep to field: the float64 reference, with slices | done, 2026-12-05 and 2026-12-06 |
| View | The view, finished | done, 2026-12-06 |
| P3 | GPU evaluation: the speed check, then the engine on the GPU | done, 2026-12-07 and 2026-12-08 |
| P5 | Freeform faces, on the processor and on the GPU | done, 2026-12-08 and 2026-12-09 |
| P4 | The web viewer | built, marks measured on 2026-12-10. The owner's own check is to come |
| P6 | Hardening on real files | run on 2026-12-09 and 2026-12-10. Two of seven items are open |
| #1 | Face ID and tool-role provenance record | done, 2026-12-10: one record of 64 bits on every answer, marks 60 to 65 pass. The owner kept the 64 bits for now (U46) |
| #2 | Local-frame float32 precision guard | done, 2026-12-10: checked 2,000 mm from the origin, 0 of 46,000 points outside the bound. The engine needed no change |
| #3 | Directed rounding behind a trait, and Linux CI | built, 2026-12-10: marks 70 to 73 pass on the processor and on the GPU. The Linux build is written and has not run |
| #4 | Seam-free canonical primitives | done, 2026-12-10: marks 75 to 77 pass. The answers had no seam. The equation text of a design had one, and it is fixed |
| #5 | `.shape.json` frozen as a wire format | done, 2026-12-10: `schema_version` 1, a published schema, marks 78 to 82 pass. What the format promises waits for the owner at Gate 1 (U44) |
| #20, first part | Shapes written in Python, saved as `.shape.json` | done, 2026-12-10: `python/fieldgeom/shapes.py`, marks 83 to 87 pass. The rest of #20 stays in Phase 3 |
| #6 | Field certification apart from process data and motion | done, 2026-12-10: marks 88 to 90 pass. The build check holds the names `process` and `motion`, and no engine code had to change |
| #7 | Onboarding and reproducibility | done, 2026-12-10, without a licence, which the owner dropped (U45): marks 91 to 93 pass |
| Gate 1 | The owner's review of Phase 1 | **reached on 2026-12-10: waiting for the owner** |
| **Phase 1.5** | **Three surface paths side by side, inspection and DFM** | **planned** |
| #8 | Three surface paths side by side: today's checked triangles, Plan A and Plan B | planned. Built today: a triangle surface drawn from the field and checked against it, clicks cast through the field |
| #9 | Scan read-outs by status, coverage per face | planned. Built today: the map from an STL scan to the part |
| #10 | Curvature on the winning leaf, crease checks by Face ID | planned. Built today: gradient and face on every answer |
| #11 | Relations between bodies, DFM queries | planned. Built today: least clearance of a tool against part and fixture |
| #12 | Dual contouring with sharp edges from Face IDs | planned. Built today: dual contouring, checked against the field |
| #23 | Round features recognised on an imported part: holes, bores and cones | planned, added on 2026-12-11. Built today: every face of an imported part with its surface, edges and neighbours, and feature states for designs |
| #24 | Edits of a recognised feature as field operations, with undo: resize, move, remove | planned, added on 2026-12-11. Built today: named sizes and edit commands with undo, for designs only |
| #25 | Viewer and service surface for the engine controls that exist: sizes, features with their state, undo and redo, the provenance record, the fingerprint check, datums and notes | planned, added on 2026-12-11. Built today: each of these in the engine, and in the viewer the sizes of the shape behind a clicked face |
| #26 | Warm re-evaluation in place when a parameter changes | planned, added on 2026-12-11. Built today: the same design with other sizes, from Python and C++, with only the changed faces worked out again |
| #27 | A "dirty, re-check needed" mark on earlier results after an edit | planned, added on 2026-12-11. Built today: feature states are worked out anew after every edit. Nothing marks an earlier result as stale |
| **Phase 2** | **Cuts, and CAM for the shop floor** | **planned** |
| C1 | Cusp test and the tool-sweep tests | planned. The spec is written |
| C2 | Guaranteed interval culling for tool sweeps, 500,000 cutter locations | planned |
| C3 | Cut playback, 3-axis and 3+2 | planned |
| #13 | Calibrated tool twin with two envelopes | planned. Built today: tools as sets of balls, in simulations |
| #14 | G-code certifier before cycle start | planned |
| C4 | Simple toolpath generators | planned |
| #15 | Cutter offsets by support functions | planned |
| #16 | Integrals with bounds | planned |
| #17 | Tools that do not spin, and force per flute | planned |
| Gate G1 | Thesis check: the GPU against the processor at equal error | planned |
| **Phase 3** | **Deeper engine** | **planned** |
| M4 | Continuous 5-axis swept volumes | planned |
| #18 | Interval gradients | planned. Built today: value ranges over boxes |
| #19 | Exact distance through Boolean cuts | planned. Built today: exact for designs without offsets, by a table of faces and edges |
| M5 | Curve tracing as field intersection, and 3D constant engagement | planned |
| M6 | Accessibility and sequencing | planned |
| M7 | CAD modelling layer | planned. Built today: the feature layer of P2 |
| #20, the rest | Python authoring layer: sub-assemblies, constraints, bindings to processes | planned. Its first part runs in Phase 1, after #5 |
| **Phase 4** | **The CAD/CAM product, built last** | **plan only** |
| Q1 | CAD application | planned |
| Q2 | CAM application | planned |
| Q3 | Post-processors and G-code output | planned |
| Q4 | Drawings and 2D import | planned |
| Q5 | Inspection (CMM) | planned. Built today: a scan compared with the part, in the viewer |
| #21 | Derivatives by parameter, boundary integrals | planned. Built today: named parameters, many versions in one call |
| #22 | Meshes with a certified tolerance, selective STEP export | planned. Built today: display meshes checked against the field |

**The order.** In Phase 1 it is the order that was built. In the later phases it follows what each
step needs, and it is confirmed with the owner when the phase starts.

##### Phase 1: STEP in, distance-field engine, see it

The first deliverable: upload a STEP model, the engine converts it to its signed-distance
representation on the GPU, and the owner can see it, probe it and check that it is correct. The
steps are in the order they were built. Five of them were counted as build steps 1 to 5
([[docsCOST_PLAN|COST_PLAN.md]]), which is where the names of the reports STEP3 to STEP5 come from.

###### P0. Foundation

- **What it is:** repository, build, test runner and benchmark harness.
- **Implemented & Measured:** one build script with two presets, MSVC and clang-cl, both on Windows
  ([[docsDECISIONS|DECISIONS.md]], T2). The full test suites stood at 504 of 504 with both compilers
  after P6 ([[reportsP6|reports/P6.md]], 2026-12-10).

###### P1. STEP reader, with a first view (build step 1)

- **What it is:** our own read-only STEP reader: the exchange file of ISO 10303-21, geometry and
  topology for AP203, AP214 and AP242, units converted to millimetres, assemblies, validation of
  the topology and the measured tolerance. With it `fg inspect`, which reports what a file holds
  and what was not converted, and `fg view`, which writes a page with a 3D outline of the model's
  edges.
- **Implemented & Measured:** its twelve criteria pass ([[reportsP1|reports/P1.md]], 2026-12-03;
  [[specsP1|specs/P1.md]]). Of 10,000 corrupted copies, none crashed or hung the reader. The entity table was checked against four public schema files: 135 entities, no mismatch
  ([[docsTASKS|TASKS.md]], P1.0).
- **Left for a later step, as the brief says:** B-spline surfaces and surfaces of revolution and
  extrusion were recognised and reported here, and handled in P5.

###### Gate S1

A hard stop after P1: the owner checked the views and the sample files before anything of P2
started. It was opened on 2026-12-05 ([[docsDECISIONS|DECISIONS.md]], U18 to U20).

###### P2. B-rep to field, with slices (build step 2)

- **What it is:** the float64 reference on the processor: core types, outward-rounded intervals,
  primitives, the graph, and the face-set leaf, which gives the signed distance to the trimmed
  faces of an imported solid, with value, gradient, error bound and `PatchId` on every answer. It
  was built in its slimmed form ([[docsCOST_PLAN|COST_PLAN.md]]) and in four parts: 2a, an imported
  file as a field, with `fg probe` and slices in the view; 2b, the shape file, a field without
  STEP; 2c, the feature layer, with named faces, datums and edits as commands with undo; 2d, edges
  on B-spline curves, hyperbolas and parabolas.
- **Implemented & Measured:** criteria 1 to 18 and 20 to 35 pass ([[reportsP2|reports/P2.md]],
  2026-12-05 and 2026-12-06; [[specsP2|specs/P2.md]]). The largest error bound of the float64
  reference on the test models is 1.87e-12 mm. On the 1,588 public files, part 2d raised the
  certified points from 81.8% to 90.3%. An outside check against Open CASCADE 7.9.3 ran on 1,490
  of the files at 26,956,671 points: 19 disagreements, all of them Open CASCADE's.
- **Open:** criterion 19, the Python bindings, was left out of the slimmed form. A Python package
  came later, with the simulations of P3.

###### View. The view, finished (build step 3)

- **What it is:** legend, layout and speed of the page that `fg view` writes, and a shaded 3D
  surface for shape files, traced from the field and checked against it, which a slice cuts open.
- **Implemented & Measured:** criteria 36, 37 and 39 pass ([[STEP3|reports/STEP3.md]],
  2026-12-06).
- **Open:** criterion 38, the speed on the largest file, is measured. Its targets are the owner's
  to set.

###### P3. GPU evaluation (build steps 4 and 5)

- **What it is:** a hierarchy over the faces with culling by lower bounds, a brick cache in local
  frames, and the GPU matching the reference on the processor within the stated bound.
- **Implemented & Measured:**
  - The speed check ([[reportsSTEP4|reports/STEP4.md]], 2026-12-07): on five public parts the
    largest stated error is 0.00065 mm, the largest difference from the reference 0.00005 mm, and 0
    of 2,000,000 checked points are wrong. With everything counted the GPU was 1.9 to 3.6 times as
    fast as 12 processor threads on scattered points, and 1.7 to 27.8 times on slices.
  - The engine on the GPU ([[STEP5|reports/STEP5.md]], from 2026-12-07): preparing a part
    takes 0.26 to 1.6 s on the GPU, against 7 to 63 s before. `fg view` and `fg probe` use the GPU,
    with every solid of a file.
  - Parts designed here ([[DESIGNS|reports/DESIGNS.md]],
    [[FORMULA_15|reports/FORMULA.md]]): exact distances, also on the GPU, at 6,000 of 6,000
    test points on four designs.
  - Simulations of a tool against part and fixture, from Python and as `fg simulate`
    ([[SIMULATE|reports/SIMULATE.md]], 2026-12-08): 837 versions of a design a second
    with 100 motions each on a simple block, 209 on a milled test part.
  - The comparison with Open CASCADE and CadQuery is in [[RACE|reports/RACE.md]].
- **Open:** several GPUs, and memory for the largest parts ([[docsOPEN_QUESTIONS|OPEN_QUESTIONS.md]],
  B13).

###### P5. Freeform faces

- **What it is:** faces on trimmed B-spline surfaces, with certified bounds, and on surfaces of
  revolution and of extrusion.
- **Implemented & Measured:**
  - On the processor ([[FREEFORM_2|reports/FREEFORM.md]], 2026-12-08), its three marks
    pass: no wrong answer against a slow brute-force check, a stated error of at most 0.00035 mm on
    the 89 sound BenchCAD files with freeform faces, and 0.20% of the points of the BenchCAD edit
    set where inside or outside cannot be told.
  - On the GPU ([[FREEFORM_GPU|specs/FREEFORM_GPU.md]], marks F1 to F7, 2026-12-09): near a
    freeform face the GPU gives the whole answer itself. On the middle one of 11 public parts it
    gave 158 times as many answers a second as 8 processor threads, and none of 600,000 checked
    answers was wrong. The widest bound near freeform faces is 0.000334 mm (mark F2).
- **Open:** a solid whose surface passes through itself stays on the processor.

###### P4. The web viewer

- **What it is:** upload and viewer, the first client of the engine's service interface. A STEP
  file is dropped on the page and shown as a solid with its face and instance tree. A click probes
  it, a plane cuts it open, and an STL scan of the same part is laid over it. It runs on the
  owner's own computer.
- **Implemented & Measured:** marks 43 to 52 are measured and pass, two of them with a stated
  limit ([[reportsP4|reports/P4.md]], 2026-12-10; [[specsP4|specs/P4.md]]; how to start it:
  [[RUNBOOK|RUNBOOK.md]]). A probe gives the engine's numbers bit for bit at 10,000 points on 4
  test models. Of 2,000 rays the worst lands 3.3e-8 mm off the surface, and none goes through a
  wall. A step of 0.1 mm put into a scan shows as 0.1 mm, within 0.001 mm. On three demo parts the
  outline is there after 0.76 to 0.82 s and the solid after 2.94 to 3.05 s.
- **Open:** the owner's own check, which the brief makes the pass mark of this step.

###### P6. Hardening on real files

- **What it is:** every public file through today's engine, which kinds of entity appear and which
  are not supported, larger assemblies, memory for large parts, and the viewer's loose ends
  ([[plansP6|plans/P6.md]]).
- **Implemented & Measured:** run on 2026-12-09 and 2026-12-10 ([[reportsP6|reports/P6.md]]).
  Items 1, 4, 5, 6 and 7 are done. Item 3 is half done: building takes half the GPU memory it took.
  Item 2 was stopped without a fix. The census covers 1,595 public files. The check for a surface
  that passes through itself now runs on every solid and finds 10, all coil springs whose coils
  overlap. The full suites pass 504 of 504 with both compilers.
- **Open:** items 2 and 3, and the owner's answers to the questions at the top of the report
  ([[docsOPEN_QUESTIONS|OPEN_QUESTIONS.md]], A11).

The seven steps below were added on 2026-12-10. They are contracts and housekeeping that are cheap
to fix now and costly once more depends on them. The owner decided the same day that they run in
Phase 1, before the Gate 1 review ([[docsDECISIONS|DECISIONS.md]], U36). All seven, and the first
part of #20, were built on 2026-12-10 ([[reportsSTEPS_1_TO_7|reports/STEPS_1_TO_7.md]]). What
each still needs from the owner is in [[docsOPEN_QUESTIONS|OPEN_QUESTIONS.md]], B17.

###### #1. Face ID and tool-role provenance record

- **Goes with:** P3 and P4, then C1 to C3 and M7.
- **Planned / Roadmap (Modelled, not yet measured):** the roles of swept cuts (Phase 2), of blends
  (M7) and of the zones of a tool assembly, `CUTTING_FLUTE`, `NON_CENTER_CORE`, `NECK_RELIEF`,
  `SHANK` and `HOLDER_TAPER`, have their values in the record and are not given out yet. So later
  phases do not break the binary interface.
- **Implemented & Measured:** since 2026-12-10 one fixed-size provenance record replaces the flat
  face and instance integers in the answers of the processor and the GPU and in the payloads of
  `fg_service`. It is the tuple `(surface_role, op_id, parent_a, parent_b)` in 8, 20, 18 and 18
  bits: 64 bits, not the 16 bytes first planned (`include/fieldgeom/core/patch_id.h`;
  [[docsDECISIONS|DECISIONS.md]], U43). The bricks and the GPU's own structures keep their compact
  pair, and the host forms the record. Marks 60 to 65 pass: the layout is pinned, 100,000 seeded
  tuples come back with the same bits, a record of each of the 11 roles goes through the text form
  and the service, and the limits are refused by name
  ([[reportsSTEPS_1_TO_7|reports/STEPS_1_TO_7.md]]). Before that step every answer carried `node`, `face` and `instance` in 16 bytes. For an
  imported solid the face is the STEP face and the instance is the assembly occurrence. Ids are
  never given out twice. Step 2 criterion 12, face and occurrence identity, passes: the nearest
  face at between 2,480 and 100,000 points per test model, and 37,391 occurrences in each assembly
  file ([[reportsP2|reports/P2.md]]).
- **How it was checked:** a test pins the size, the alignment and every reserved value. An id of
  every role goes through the text form and the service and comes back with the same bits, and the
  processor and the GPU name the same record at 46,000 points. The drawn surface of the seven
  example shapes has the same SHA-256 as before the change.
- **The widths, answered by the owner on 2026-12-11: 64 bits stay for now** (U46). A node id goes
  up to 1,048,575, a face number to 262,142, and there are at most 262,143 placements. A record of
  16 bytes would lift all three, and would change more than the size: Python holds one whole
  number per answer today. It comes back when the record of a swept cut is designed (C1 to C3).

###### #2. Local-frame float32 precision guard

- **Goes with:** P3.
- **Planned / Roadmap (Modelled, not yet measured):** nothing of this step is left.
- **Implemented & Measured:** a query point is moved into the frame of its brick or of its design
  before any float32 coordinate is squared: it reaches the GPU in float64. The translation test of
  2026-12-10 shows it, and the engine needed no change: the same part and the same points, 2,000 mm
  away along x, y and z, give 0 of 46,000 points outside the bound and 0 unlike the origin, and the
  GPU's largest stated bound is the same at both places, between 0.000034 and 0.00078 mm (marks 66
  to 69a, ([[reportsSTEPS_1_TO_7|reports/STEPS_1_TO_7.md]])). With the far points rounded to float32 first, 1,202 of 2,000 answers leave their
  bound, so the check can fail. The bricks of an imported solid hold its faces, edges and corners
  relative to the centre of their own cell, and each cell carries an error bound worked out in
  float64 ([[docsARCHITECTURE|ARCHITECTURE.md]], section 7.5; [[docsDECISIONS|DECISIONS.md]], G2 and
  G3). On five public parts the largest stated error is 0.00065 mm, the largest difference from the
  reference 0.00005 mm, and 0 of 2,000,000 checked points are wrong
  ([[reportsSTEP4|reports/STEP4.md]]). Near freeform faces the widest bound is 0.000334 mm
  ([[FREEFORM_GPU|specs/FREEFORM_GPU.md]], mark F2). For tool motions the bound is allowed
  to grow with distance, to 0.001 mm at 100 mm (G20).
- **Why it matters (arithmetic, not a measurement):** float32 numbers between 1,024 and 2,048 are
  0.00012 mm apart, and 0.00024 mm apart above 2,048. A point whose three coordinates are rounded
  there, before it is moved into a local frame, is off by up to 0.00011 mm below 2,048 mm and
  0.00021 mm above it. That is a sixth to a third of the 0.00065 mm that the bricks state today.
- **How it was checked:** at +2,000 mm along each axis every answer stays within its stated bound
  of the unmoved answer, no bound understates the difference from the float64 reference, and a
  status changes only where the bound says so (`tests/far_from_origin_test.cpp`).

###### #3. Directed rounding behind a trait, and Linux CI

- **Goes with:** P0 and P3.
- **Planned / Roadmap (Modelled, not yet measured):** the headless Linux preset for Clang and CMake
  and its workflow are written and have not run: there is no Linux on the development computer, so
  the first run is on GitHub after a push. The engine's own GPU kernels do not use the trait yet:
  interval gradients (#18) and the exact distance through cuts (#19) will.
- **Implemented & Measured:** since 2026-12-10 CUDA's arithmetic with a chosen rounding direction
  (`__fadd_rd`, `__fmul_ru` and the like) is behind one portable header trait, `IntervalMath`
  (`include/fieldgeom/core/interval_math.h`; [[docsDECISIONS|DECISIONS.md]], G60). Without CUDA it
  falls back to a step of one unit in the last place with `nextafter`. Marks 70 to 73 pass: of
  1,000,000 seeded ranges per operation and type, 0 do not hold the exact result on the processor
  and 0 on the GPU, after one fault of the GPU compiler was found and fixed (G61). The build check
  refuses a rounding call in any other file ([[reportsSTEPS_1_TO_7|reports/STEPS_1_TO_7.md]]). On the processor, `Interval` rounds outward
  through that header and never changes the rounding mode (N3). The largest error bound of the
  float64 reference on the test models is 1.87e-12 mm ([[reportsP2|reports/P2.md]]). The bounds
  of the engine's GPU kernels come from one float32 kernel that gives the same bits on the GPU and
  on the processor, with an error budget per cell worked out in float64 (G1, G3, G11), and they
  are tested against the reference. The build has two presets on Windows, MSVC and clang-cl.
- **How it was checked:** on a seeded property test the two implementations of the trait enclose
  the same exact results, and the fallback is never narrower than the true result and at most one
  unit in the last place wider per operation. Still to be checked: the Linux job builds without a
  GPU, which the build already allows (G9), and runs the unit tests.
- **Open:** the first run of the workflow (`.github/workflows/linux.yml`, GitHub's own service).
  Expect it to find things: the second path of every `_WIN32` branch was never compiled. Sample
  files are never in the repository, so nothing private can reach it.
- **From the reading of 2026-12-10:** Knoll and others 2009 and Sharp and Jacobson 2022 both leave
  outward rounding out, and both say so. Their ranges are inclusions in exact arithmetic only.
  Ranges computed their way on the GPU count as bounds here only once this step is done
  ([[refsREADING_LIST|refs/READING_LIST.md]]).

###### #4. Seam-free, coordinate-invariant canonical primitives

- **Goes with:** P2 and M7.
- **Planned / Roadmap (Modelled, not yet measured):** the equation text of a solid from a STEP file
  without the file's seam edges. Today that text lists every edge of the file, so that it can be
  read back into the same faces (G62).
- **Implemented & Measured:** every canonical primitive is defined by what does not depend on a
  coordinate system: centre, axis, radius, normal. Checked on 2026-12-10, marks 75 to 77
  ([[reportsSTEPS_1_TO_7|reports/STEPS_1_TO_7.md]]): each of the seven primitives, put elsewhere and turned onto itself, gives the same
  answers, 0 of 56,000 on the reference and 0 of 14,000 on the GPU unlike. One design written in
  three ways and put in other places has one code and one equation, 0 of 1,100 differ: before the
  step 400 of them gave another equation text, because a round shape that leans was written through
  its own x and y (G62). Sixteen files with round faces, their seams written elsewhere: 0 of 240
  codes differ, and 0 of 80,000 answers. A build check refuses an inverse trigonometric function in
  every module that answers a point. Before that step: the kernels compare angles through sines and cosines taken from
  coordinates and never through inverse trigonometric functions
  ([[docsARCHITECTURE|ARCHITECTURE.md]], section 6.4). The fingerprint of a part ignores seams, the
  order in the file and its unit, and stays the same when the part is moved or turned: all four of
  its marks pass ([[FINGERPRINT_5|reports/FINGERPRINT.md]];
  [[docsDECISIONS|DECISIONS.md]], G21 to G24). In STEP input the seams are those the file writes, and
  the reader handles them case by case. One such case gave 31 wrong sides on a public file before
  it was fixed (E9).
- **How it was checked:** the same solid written with its seams in other places and in other
  frames gives the same answers and the same fingerprint (`tests/seam_free_test.cpp`).

###### #5. `.shape.json` frozen as a flat, versioned wire format

- **Goes with:** P2, part 2b.
- **Planned / Roadmap (Modelled, not yet measured):** profiles and revolves, whose names version 1
  holds back and refuses today. An explicit status for bounds and certainty stays in the answers
  (certified, bound-only, unknown) and is not in the file: a file that stated it could be wrong
  about itself (`specs/SHAPE_FORMAT.md`).
- **Implemented & Measured:** since 2026-12-10 `.shape.json` is locked as a compiled wire format
  with a `schema_version`: flat, acyclic and deterministic, in the way SPIR-V is for shaders.
  Marks 78 to 82 pass ([[reportsSTEPS_1_TO_7|reports/STEPS_1_TO_7.md]]): 30 of 30 shape
  files of the repository are valid against the published schema
  (`specs/shape_v1.schema.json`), 62 of 62 bad files are refused by the reader with the stated
  code, 20 of 20 files read and written give the same bytes, and another version is refused with
  a message that names version 1. Before that step: the shape file of step 2b is one fixed JSON form: version, units,
  root, parameters, then the nodes by increasing id, with datums and features beside them
  ([[docsDECISIONS|DECISIONS.md]], H1 to H10, L1). The same shape gives the same bytes, a number is
  written in the shortest form that reads back to the same float64, and the reader refuses
  everything it does not know. Of 20,000 copies with one random damage, 19,645 were refused and 355
  read as a whole shape, 211 of them a different one (H8). Criteria 23 and 24 pass
  ([[reportsP2|reports/P2.md]]).
- **What was missing for "frozen", and is there now:** a published schema and a promise about
  which versions read which files. Profiles and revolves are reserved by name and not accepted.
- **Open, for the owner at Gate 1:** the promise itself (U44). The member that holds the version
  was `fieldgeom_shape` and is `schema_version` now. The earlier spelling is still read and never
  written, and the ten parts of `speedtest/parts` keep it, because the programs of `speedtest/bin`
  were built before the freeze.

###### #20, first part. Shapes written in Python

- **Goes with:** #5, and P2, parts 2b and 2c.
- **Moved here by the owner on 2026-12-10** ([[docsDECISIONS|DECISIONS.md]], U40). The step was
  listed whole at the end of Phase 3. Its first part runs here, so that the format frozen in #5 is
  tried by a real user while a change is still cheap. The rest stays in Phase 3.
- **Planned / Roadmap (Modelled, not yet measured):** profiles and revolves follow when the format
  accepts them. Blends wait for M7. Features, datums and imported solids from Python are the rest
  of #20, in Phase 3.
- **Implemented & Measured:** since 2026-12-10 a shape is written in Python as functions: the
  seven basic shapes the format accepts, joined, cut, moved, turned, scaled and offset, with named
  parameters (`python/fieldgeom/shapes.py`). The script saves a `.shape.json` that the engine
  reads like any other. Marks 83 to 87 pass ([[reportsSTEPS_1_TO_7|reports/STEPS_1_TO_7.md]]):
  17 files of `tests/data` rebuilt through these functions give the bytes the engine writes, one
  script run three times gives the same bytes, the engine reads a file from Python bit for bit
  like the hand-written one at 12,000 points, and 20 mistakes are each refused with a message
  before a file is written. The Python package also loads parts, asks distances and runs
  simulations ([[SIMULATE|reports/SIMULATE.md]]).
- **How it was checked:** the same script gives the same bytes on every run. A shape written in
  Python and the same shape written by hand give the same file. A parameter changed in the script
  changes the shape as expected.
- **Decided in the step (G64):** the Python layer writes the file itself and does not call the
  engine for it. So the format is written in two places, and a test holds them to the same bytes.

###### #6. Field certification apart from process data and trajectory kinematics

- **Goes with:** C1 to C3 and Q2.
- **Planned / Roadmap (Modelled, not yet measured):** the modules `process` and `motion`
  themselves, in Phase 2. Their names are held, and they have no file yet.
- **Implemented & Measured:** evaluating distances and intervals in space is separate from
  manufacturing context (`op_id`, tool axes, scan tolerances) and from the time derivatives of CNC
  motion (`v`, `a`, `j`, `s`), and since 2026-12-10 the build holds it there. Marks 88 to 90 pass
  ([[reportsSTEPS_1_TO_7|reports/STEPS_1_TO_7.md]]): the layering check refuses a header
  or a term of process or motion in the 13 geometry modules, and two planted faults are refused.
  Six designs rebuilt with other node ids give, at 24,000 points, 0 answers with another value,
  bound, direction or status, on the reference and on the GPU. A test pins the five members of an
  answer. No engine code had to change: the modules were layered, the graph is pure data
  ([[docsARCHITECTURE|ARCHITECTURE.md]], section 2), and a simulation takes the places of the tool
  tip and returns clearances.
- **How it was checked:** the layering check refuses any process or motion header or term in the
  geometry modules. An `op_id` travels only inside the provenance record of #1, as a number the
  evaluator does not interpret (G65).

###### #7. Repository onboarding and reproducibility

- **Goes with:** P0.
- **Planned / Roadmap (Modelled, not yet measured):** nothing of this step is left. An explicit
  `LICENSE` was part of it, and the owner dropped it on 2026-12-11 (U45).
- **Implemented & Measured:** since 2026-12-10 the README holds a compact `.shape.json` with a
  Python example that loads it, measures, simulates and saves a new shape, and a test runs that
  text as it stands. `tools/fetch_test_corpora.ps1` fetches the public STEP files the measurements
  use, each from its own source, and keeps a file only when its SHA-256 is the one in
  `tools/test_corpora.sha256`: 1,596 of 1,596 files fetched and matched (1,496 BenchCAD, 33 NIST,
  63 SolidCraft with their notes, 4 STEPcode). Marks 91 to 93 pass
  ([[reportsSTEPS_1_TO_7|reports/STEPS_1_TO_7.md]]). Before that step: one build script, generated test models and 30 shape files are in the
  repository, seven of them examples in `tests/data/shape`, and the README shows the commands. The public files are never committed:
  1,588 at step 2 (1,493 of the BenchCAD edit set, 33 NIST, 58 SolidCraft, 4 STEPcode) and 1,595 in
  the census of P6 ([[reportsP2|reports/P2.md]], [[reportsP6|reports/P6.md]]). There is no
  licence file ([[docsDECISIONS|DECISIONS.md]], U13).
- **Closed by the owner on 2026-12-11** ("c9 forget it"; [[docsDECISIONS|DECISIONS.md]], U45): the
  licence. It was the owner's decision, set aside on 2026-12-10
  ([[docsDECISIONS|DECISIONS.md]], U37; [[docsOPEN_QUESTIONS|OPEN_QUESTIONS.md]], C9). No `LICENSE` is
  added until then, and the rest of this step did not wait for it. The
  script fetches each set from its own source and redistributes nothing: the repository holds
  addresses and hashes only. The terms of each source are named in the script. For the STEPcode
  files none are stated (P9).

###### Gate 1

The owner's review of Phase 1. By the brief it follows P6. Since 2026-12-10 it also follows steps
#1 to #7 (U36) and the first part of #20 (U40). Nothing of Phase 1.5 or of Phase 2 starts before the owner approves Phase 1.

##### Phase 1.5: three surface paths side by side, inspection and DFM

Added on 2026-12-10. It sits between Gate 1 and Phase 2. All ten of its steps are added steps:
#8 to #12 on 2026-12-10, and #23 to #27 on 2026-12-11 ([[docsDECISIONS|DECISIONS.md]], U47 and
U49). Every
step of this phase is **Planned / Roadmap (Modelled, not yet measured)** until it is built and
tested, and none starts before Gate 1 is passed and its pass marks are confirmed.

###### #8. Three surface paths side by side: today's triangles, Plan A and Plan B

- **Goes with:** P4.
- **All three paths are kept** ([[docsDECISIONS|DECISIONS.md]], U41). Step #8 is a measurement
  before it is a choice. Nothing of today's path is removed, replaced or cut down for it:
  `include/fieldgeom/mesh/surface.h`, `src/mesh/surface.cpp`, `fg view`, `apps/service` and the
  surface path of `apps/web` stay as they are, so that the three can be run on identical parts,
  turns of the camera, parameter edits and error tolerances.
  - **Current surface path (Built & Measured):** a triangle surface derived from the field and
    checked against it (`src/mesh/surface.cpp`), drawn from a cache. Its figures are below.
- **Planned / Roadmap (Modelled, not yet measured):** two more ways to form the surface are built
  and measured beside it on the same GPU:
  - **Plan A, direct field:** nothing is kept between views. Empty space is skipped with an
    occupancy structure, and each view is evaluated from the field: exact ray spans for planes and
    quadrics, and interval evaluation elsewhere.
  - **Plan B, surface witnesses:** a cache of 3D surface points in object space. Each point holds
    its position, its normal, the provenance record of step #1 (`PatchId`), its bound and status,
    and its footprint. The page turns and cuts them at once. The cache is refilled only where an
    edit or a newly exposed view changed something: after an edit `fg_service` refills the boxes
    that the changed parameters can reach, `AABB_old U AABB_new`, and the regions that come into
    view.

  Both are run on two cases: a hole dragged across the edge of a drilled plate until it breaks out
  (time from the edit to the picture), and a freeform spring (gaps between coils seen at a grazing
  angle).
- **Implemented & Measured:** the picture is a triangle mesh that the engine draws from the field
  and checks against it ([[docsDECISIONS|DECISIONS.md]], V1 to V4). A click is a ray through the
  field itself: of 2,000 rays the worst lands 3.3e-8 mm off, and none goes through a wall
  ([[reportsP4|reports/P4.md]], mark 44). What the mesh costs:
  - 839 ms for the picture of a STEP part on the GPU, average of 8 designs, against 11 ms for Open
    CASCADE, which lays triangles on the faces it knows ([[RACE|reports/RACE.md]]).
  - Flat faces take 40 to 79% of the points asked and 45 to 82% of the triangles on four public
    parts drawn on the processor ([[docsOPEN_QUESTIONS|OPEN_QUESTIONS.md]], A11).
  - Through the viewer: outline after 0.76 to 0.82 s and solid after 2.94 to 3.05 s on three demo
    parts (mark 50). For an assembly of 6,391 faces, 1.53 s to the solid and 1.62 s for a cut of
    442,400 points ([[reportsP6|reports/P6.md]]).

  A parameter can be changed from the command line (`--set`) and from Python, not in the viewer.
- **How it would be checked (proposal):** edit-to-picture time on the drag. On the spring no gap is
  closed or opened wrongly, judged against certified probes along the outline. Memory on the GPU.
  The targets are set with the owner.
- **Open (our note):** where Plan A is evaluated. In the engine, every view still has to reach the
  page: colour alone is 0.50 GB a second at 1080p and 60 Hz, by the arithmetic of X1. In the page,
  it would be a second evaluator in float32, which V1 decided against. The shootout has to settle
  it.
- **From the reading of 2026-12-10 (our notes,** [[refsREADING_LIST|refs/READING_LIST.md]]**):**
  - Plan A has two ways to combine the leaves along a ray, and the shootout should try both. Ray
    spans (Roth 1982, not read yet) need every crossing of every leaf, kept and ordered for each
    ray. The single-hit method of Kensler 2006 asks each leaf only for its nearest hit beyond a
    given distance and stores nothing. It is a different method, not a variant of spans. Its
    condition is that every solid is closed and does not pass through itself: the 10 coil springs
    of the P6 census do not meet it.
  - The occupancy bits of Müller and others 2022 are estimates from random samples. Here a bit may
    be cleared only when a range proves that the field stays away from zero over the whole cell.
    Otherwise a thin wall can be skipped. Refilling only the boxes that an edit changed is not in
    that paper. It is this step's own design and has no measured precedent.
  - In the tracer of Knoll and others 2009 a hit is a piece of the ray, shorter than the tolerance,
    that cannot exclude zero. That never misses a surface, and it is not a proof that one is there:
    a narrow gap can be drawn closed. A hit found this way must not be shown as a certified one.
    The spring case tests exactly this.
  - For Plan B: drawing one splat per sample left pinholes in Mark and others 1997, and Huang and
    others 2024 keep a disc seen edge-on alive with a blur on the screen. The coverage of the
    witnesses has to be proven from the field, not assumed.
- **Draws on:** Roth 1982, Kensler 2006, BRL-CAD, Keeter 2020, Hart 1996, Knoll 2009, Müller 2022,
  Huang 2024 ([[REFERENCES_1|REFERENCES.md]]). Ruled out: warping depth images
  ([[docsDECISIONS|DECISIONS.md]], X1).

###### #9. Scan read-outs by status, and coverage per face in both directions

- **Goes with:** P4 and Q5.
- **Planned / Roadmap (Modelled, not yet measured):** heat maps and headline numbers keep certified
  deviations apart from samples where the field only gives a lower bound. A second pass runs the
  other way, from each CAD face to the scan, and reports how much of every `Face ID` the scan
  covers. A face with 0% is flagged: a boss that is missing, or a place the scanner did not see.
- **Implemented & Measured:** the viewer compares an STL scan with the part. Steps of +0.1 and
  -0.1 mm put into a scan of a test box show as +0.1 and -0.1 mm, within 0.001 mm
  ([[reportsP4|reports/P4.md]], mark 47). The map looks from the scan to the part only, so a
  piece that is missing from the scan shows only as a gap. How the map shows points whose distance
  is only a bound was not looked up for this page.
- **How it would be checked (proposal):** a scan of a test part with one boss removed reports that
  boss's faces at 0%. A scan with a known step reports it under "certified" only where the status
  is certified.

###### #10. Principal curvature on the winning leaf, and crease checks by Face ID

- **Goes with:** C4 and M7.
- **Planned / Roadmap (Modelled, not yet measured):** the principal curvatures `k1` and `k2` are
  read in closed form on the analytic leaf that wins. A local second-order jet is worked out only
  on demand, at hit points on blends and NURBS. Where the `Face ID` changes, the dihedral angle is
  checked, so a sharp concave pocket corner of 90 degrees, where the curvature of both faces is
  zero, is caught together with tight smooth fillets.
- **Implemented & Measured:** every answer has the gradient of the winning leaf and its face. No
  curvature is computed anywhere.
- **How it would be checked (proposal):** closed-form values against the known radii of the
  generated test models. Every concave edge of a test pocket is reported with its angle.
- **Ruled out:** Hessians carried through the whole tree on the GPU, third derivatives, and hole
  checks by integrating curvature ([[docsDECISIONS|DECISIONS.md]], X4 to X6). On the processor,
  curvature by automatic differentiation through the tree, as in Fayolle and Maltsev 2025, stays
  available as an independent check of the closed forms.

###### #11. Relations between bodies, and DFM queries

- **Goes with:** Q2 and Q5.
- **Planned / Roadmap (Modelled, not yet measured):** certified bounds on clearance and
  interference between a part and its fixture, local wall thickness between opposite faces, the
  radius of internal corners against an endmill, and maps of what a setup can reach, including
  undercuts, from rays in a cone. All are built on the queries of Phase 1.
- **Implemented & Measured:** a simulation returns the least clearance of a tool against part and
  fixture, with its bound: 837 versions of a design a second with 100 motions each on a simple
  block, 209 on a milled test part ([[SIMULATE|reports/SIMULATE.md]]). The tool is a set
  of balls ([[docsDECISIONS|DECISIONS.md]], G18, G36). Wall thickness, corner radius and reach are
  not built.
- **Note:** where two parts touch, the engine certifies nothing and says so (bound-only). A
  clearance of zero is therefore reported as a bound, not as a number.

###### #12. Dual contouring with sharp edges from Face IDs (for utility and export meshes only)

- **Goes with:** the meshing of M7.
- **Planned / Roadmap (Modelled, not yet measured):** where a triangle mesh is asked for, a cell
  whose corners lie on different `Face ID`s gets its vertex from the intersection of the analytic
  tangent planes of those faces. Creases are no longer guessed from a threshold on normals. After
  #8 a mesh is an export, not the display.
- **Implemented & Measured:** the display mesh is dual contouring on an octree that is refined by
  the smooth pieces of the shape and checked against the field while it is made
  ([[docsDECISIONS|DECISIONS.md]], V2 and V3). Its triangles carry patch ids. What it costs is under
  #8.
- **Draws on:** Ju 2002 ([[REFERENCES_1|REFERENCES.md]]).

###### #23. Round features recognised on an imported part: holes, bores and cones

- **Goes with:** #11, #24, C4 and M7.
- **Added by the owner on 2026-12-11** ([[docsDECISIONS|DECISIONS.md]], U47). The step stays planned
  until Gate 1 is passed and its pass marks are confirmed. The marks below are a draft
  ([[STEPS_23_24|specs/STEPS_23_24.md]]).
- **Planned / Roadmap (Modelled, not yet measured):**
  - **Where it lives.** In the engine's feature layer. `fg features`, the C++ and Python API and
    the service give the same answer. The web viewer shows what the service sends and recognises
    nothing itself.
  - **What is recognised.** Round holes, bores, and conical features such as a countersink or a
    conical seat, from the faces of the imported solid: their surfaces, edges and neighbours, and
    the provenance record of step #1. A recognised feature is a record of the feature layer of P2:
    its kind, its named faces, its axis, its diameters, its depth, and whether it goes through.
  - **Void against material.** A cylinder or a cone is the wall of a hole when the material lies
    outside it, and the side of a boss, a pin or a spigot when the material lies inside it. The
    side is read from the orientation of the face in the file and checked against the sign of the
    field on both sides of the face. A cylinder is never taken for a hole because its rims are
    circles. A round surface that the file splits into several faces is put together by axis and
    radius before it is judged, and each piece is judged by the same orientation and sign.
  - **Three states, each with its reason.** `recognized`, `ambiguous` and `unsupported`. Cross-holes
    that cut each other, a blind hole with a stepped or conical floor, a wall that does not go all
    the way round, and a feature that reaches an outer boundary or a neighbouring feature are
    reported as `ambiguous` or `unsupported`, and say why. An example of the last: an inner bore
    that comes close to the outer rim of its face and to a ring of bolt holes beyond it.
  - **Nothing is repaired or guessed.** An ambiguous feature is reported as it is found. The file
    is not healed, and no topology is settled in silence.
- **Implemented & Measured:** for every face of an imported part the engine gives the surface with
  its axis and radius, the edges and the neighbours, and the viewer shows them
  ([[reportsVIEWER_FIXES|reports/VIEWER_FIXES.md]], item 10). The feature layer of P2 checks the features that a design
  declares, among them holes, countersunk holes and bosses, and gives each a state
  ([[reportsP2|reports/P2.md]], criteria 25 to 29). On an imported part nothing is recognised:
  `fg features` lists every face as belonging to no feature (run on `tests/data/step/bracket.stp`
  on 2026-12-11: 13 of 13 faces).
- **How it would be checked (draft pass marks, not confirmed):**
  - **Recognition accuracy.** Precision, recall and the rate of false positives, counted on the
    public STEP files of NIST, STEPcode, SolidCraft and BenchCAD
    (`tools/fetch_test_corpora.ps1`). A boss, a pin, a spigot or a piece of a split face that is
    reported as a `recognized` hole is a false positive, and the draft mark for these is 0.
  - **The three states.** Every case of the list above that a test part holds is reported as
    `ambiguous` or `unsupported` with its reason, and never as `recognized`.
  - **Open with the owner:** where the true list of features of each counted file comes from, and
    the values that precision and recall must reach.
- **Ruled out:** a B-rep modelling kernel, healing or silent repair of the file, and recognition
  written into the web viewer. U39 and X1 to X8 stand as they are.

###### #24. Edits of a recognised feature as field operations, with undo: resize, move, remove

- **Goes with:** #23, #19, C1 and M7.
- **Added by the owner on 2026-12-11** ([[docsDECISIONS|DECISIONS.md]], U47). The step stays planned
  until Gate 1 is passed and its pass marks are confirmed. The marks below are a draft
  ([[STEPS_23_24|specs/STEPS_23_24.md]]).
- **Planned / Roadmap (Modelled, not yet measured):**
  - **The edits.** On a feature that #23 reports as `recognized`: a new radius or diameter, a new
    centre or axis, and removal, which plugs a clean through hole, or a recognised pocket where
    that is unambiguous. An edit of an `ambiguous` or `unsupported` feature is refused with the
    reason.
  - **As field operations.** The imported solid stays one leaf of the field graph and is not
    changed. A removal fills the feature. A new size or place fills it and cuts it again. No face
    of the file is moved, trimmed or stitched, the STEP file is never written, and no B-rep
    modelling kernel is built.
  - **With undo.** Every edit is one command of the history of P2, with undo and redo.
  - **States, and nothing in silence.** After every edit each feature has a state: `ok`, `changed`
    or `broken`, and `ambiguous` with a boundary reason when the new size or place reaches an
    outer boundary or a neighbouring feature. Every neighbour that an edit touches is named in
    the answer. No neighbouring geometry is altered or deleted without being reported.
  - **Bound honesty.** Near an edited cut an answer is `certified` only where the distance is
    proven within its bound. Elsewhere it is a lower bound and is labelled as one, and the region
    where that holds is reported with the edit. The exact distance through cuts is step #19.
  - **Provenance.** A face that an edit makes carries a `PatchId` that names the edit and the
    feature it came from. An untouched face keeps its record bit for bit, and an undo gives every
    record back. The width of the record (U46) is looked at again here.
  - **The three surface paths stay.** An edited part is drawn by the paths that exist
    (U41). None is replaced or cut down for this step.
- **Implemented & Measured:** for a design, sizes have names and can be changed, edits are
  commands with undo and redo, and every declared feature has a state after each edit
  ([[reportsP2|reports/P2.md]], criteria 25 to 29). The field graph has a node kind for an
  imported solid, and the shape file can name one by the hash of its content
  ([[SHAPE_FORMAT|specs/SHAPE_FORMAT.md]]). Not built: opening a shape file together with
  the imported solid it names, any edit on an imported part, a state for an edit that reaches a
  neighbour or an outer boundary, and all of it from Python or the viewer.
- **How it would be checked (draft pass marks, not confirmed):**
  - **Distance and bound honesty near edits.** 0 points outside the stated error bound near an
    edited feature, against the same part written as a design with the new size. 0 answers
    labelled `certified` where the distance is only a lower bound.
  - **Provenance and states.** For resize, move and remove, each also undone: the `PatchId` of
    every sampled face and the state of every feature (`ok`, `changed`, `broken`, `ambiguous`)
    are the expected ones. After an undo the part has the fingerprint it had before.
  - **Open with the owner:** whether an edit that reaches a neighbour is refused, or applied and
    reported.
- **Ruled out:** B-rep modelling operations on the file, silent repair of ambiguous topology,
  and replacing or removing any of the three surface paths of #8. U39 and X1 to X8 stand as they
  are.

###### #25. Viewer and service surface for the engine controls that exist

- **Goes with:** P4, #24, #26 and #27.
- **Added by the owner on 2026-12-11** ([[docsDECISIONS|DECISIONS.md]], U49). The step stays planned
  until Gate 1 is passed and its pass marks are confirmed. It is kept focused: it shows what the
  engine can already do with one open model, and adds no new engine capability.
- **Planned / Roadmap (Modelled, not yet measured):** these controls of the engine are reached
  through `fg_service` and shown in `apps/web`:
  - **Named design parameters and sizes.** The list of the parameters of a design with their
    values, a change of a value (what `--set` does on the command line), and the sizes of the
    shape behind a clicked face where there are any.
  - **Declared features with their state.** Every feature with `ok`, `changed` or `broken`, the
    reason and the remedy.
  - **Undo and redo** for edits of parameters, features and shapes.
  - **The full 64-bit provenance record** (`PatchId`) when a face is inspected.
  - **The fingerprint check** (`--check`) beside the code and the equation.
  - **Datums and design notes** in the inspector or the side panel.
- **Kept out of the interactive viewer, on purpose:** heavy sweeps over many versions of a design,
  full sweeps of a tool through many motions against part and fixture, and bulk point batches
  (`--points`). They stay in the command line, in Python, or in background jobs, so that the page
  is not crowded.
- **Implemented & Measured:** every control of the list exists in the engine. Named parameters,
  feature states with reason and remedy, datums, notes, and edits as commands with undo and redo:
  [[reportsP2|reports/P2.md]], criteria 25 to 29. The provenance record:
  [[reportsSTEPS_1_TO_7|reports/STEPS_1_TO_7.md]], step #1; the service sends it with every
  face. The fingerprint check: [[FINGERPRINT_5|reports/FINGERPRINT.md]]. In the viewer,
  since 2026-12-11: the sizes of the shape behind a clicked face of a design, with the parameter
  that holds each, and the note of its feature
  ([[reportsVIEWER_FIXES|reports/VIEWER_FIXES.md]], last section). Not in the viewer: the list
  of parameters and any change of one, the states of the features, undo and redo, the record, the
  check, and the datums. Undo and redo are reached from C++ only. The service has no request that
  changes a model.
- **How it would be checked (proposal):** for the same file, the page shows what the command line
  gives: the parameters, every feature with its state, reason and remedy, the record of a face,
  the result of the fingerprint check, the datums and the notes. After a row of edits, undoing
  all of them gives the fingerprint the part had before. No control of the page starts one of the
  workloads that are kept out.
- **Ruled out:** new engine features under this step, and any change to how the surface is formed
  (U41). U39 and X1 to X8 stand as they are.

###### #26. Warm re-evaluation in place when a parameter changes

- **Goes with:** #25, #8, #21 and #24.
- **Added by the owner on 2026-12-11** ([[docsDECISIONS|DECISIONS.md]], U49, the owner's addition
  1). The step stays planned until Gate 1 is passed and its pass marks are confirmed.
- **Planned / Roadmap (Modelled, not yet measured):** a loaded model is evaluated again in place
  when its parameters change, by `--set` or by an edit in the page. What is loaded stays warm.
  Nothing is read from disk again when only parameters changed, and the page keeps its tab without
  a reload.
- **Implemented & Measured:** the engine gives the same design with other values for some of its
  parameters, and works out again only the faces that changed (`api::changed`; from Python,
  `Scene.changed`). A simulation takes many versions of a design in one call, with the engine kept
  loaded: 837 versions a second with 100 motions each on a simple block, 209 on a milled test part
  ([[SIMULATE|reports/SIMULATE.md]]). The command line applies `--set` to a file it has
  just read, in a new run each time. The service cannot change a model: the viewer shows another
  size only after the file is opened again, as a new model.
- **How it would be checked (proposal):** after a change in place, every answer equals the answer
  of the same file read cold with that value: bit for bit on the processor, and within the stated
  bound on the GPU. The time of the change is measured against the cold reload and reported, with
  where the time goes. The open page shows the change without a reload.
- **Note:** how much of the drawn surface can be kept after a change is measured in #8, which
  compares the three surface paths on parameter edits. This step does not choose among them.

###### #27. A "dirty, re-check needed" mark on earlier results after an edit

- **Goes with:** #25, #26, #9, #11 and #24.
- **Added by the owner on 2026-12-11** ([[docsDECISIONS|DECISIONS.md]], U49, the owner's addition
  3). The step stays planned until Gate 1 is passed and its pass marks are confirmed.
- **Planned / Roadmap (Modelled, not yet measured):** after an edit of a parameter or a feature,
  the engine keeps track of which earlier comparisons, overlays and checks were made on the part
  as it was before: a scan overlay, a clearance check, a feature check. Each of them is shown as
  "dirty, re-check needed" until it is run again. A stale result is never shown as current.
  An undo does not clear a mark: a result stays marked after an undo back to the state it was
  made on, so that the user can move forward again with a redo and nothing is taken for current
  by mistake (the owner's answer of 2026-12-11, [[docsDECISIONS|DECISIONS.md]], U50).
- **Implemented & Measured:** the state of every feature is worked out anew after each edit and is
  not stored ([[reportsP2|reports/P2.md]], criteria 25 to 29). Nothing else knows that a model
  changed: the service has no request that changes one, so a scan overlay or a cut in the viewer
  always belongs to the model as it was opened.
- **How it would be checked (proposal):** on a test part with a scan overlay, a clearance check
  and a feature check: after an edit all three are marked stale, 0 of them shown as current. After
  each is run again its mark is gone. After an undo back to the state a result was made on, the
  result is still marked, and only a new run clears it.
- **Ruled out:** hiding or silently re-running a stale result. It is marked, and the user decides
  when to run it again.

##### Phase 2: cuts, and CAM for the shop floor

It starts only after the owner approves Phase 1. Nothing of it is built. C1 to C4 and Gate G1 are
the brief's steps. #13 to #17 were added on 2026-12-10: calibrated tools, checking G-code before
the machine runs it, and integrals with bounds.

###### C1. Cusp test and the tool-sweep tests

- **Planned / Roadmap (Modelled, not yet measured):** the first cut. A ball-end tool leaves a cusp
  between two passes, and the engine has to give its height. The expected height is
  `R - sqrt(R^2 - (s/2)^2)`, which is 0.6251 um for `R` = 2 mm and `s` = 100 um (arithmetic, from
  the brief). With it come the tests that are specific to sweeps. The proposed marks are a
  half-width of 1 nm for the reference on the processor, 50 nm for the float32 path on the GPU, and
  the same bits from MSVC and clang-cl ([[specsC1|specs/C1.md]]).
- **Before it starts:** the marks are explained in plain language and confirmed with the owner.

###### C2. Guaranteed interval culling for tool sweeps

- **Planned / Roadmap (Modelled, not yet measured):** culling that changes no answer. With it and
  without it, value, gradient, patch id and status are the same bit for bit on randomised scenes.
  The workload is synthetic: at least 500,000 cutter locations, a raster finishing pattern of a
  ball-end tool over a smooth analytic surface on a block of 100 mm, with time and memory reported.
  It is designed for 16 GB of memory.

###### C3. Cut playback, 3-axis and 3+2

- **Planned / Roadmap (Modelled, not yet measured):** tools from a revolved profile (ball, flat,
  bull), stock, toolpaths in the controller-neutral internal format, and a reader for G-code with
  G0 to G3 in absolute coordinates. The sweep sits behind the sweep interface. On the page:
  scrubbing along the timeline, the remaining stock against the uploaded part as a map of
  deviation, flags for gouges and collisions, engagement, and a click on a point of the surface
  that shows which move cut it. Small cases are validated against a brute-force reference.
- **Implemented & Measured:** no cut is played back. What exists is a simulation that moves a tool,
  as a set of balls, against part and fixture and returns the least clearance
  ([[SIMULATE|reports/SIMULATE.md]]).
- **Before it starts:** what the toolpath format keeps ([[docsOPEN_QUESTIONS|OPEN_QUESTIONS.md]],
  B10).

###### #13. Calibrated tool twin with two envelopes

- **Goes with:** C3 and Q2.2.
- **Planned / Roadmap (Modelled, not yet measured):** when a vendor's STEP of a tool and its holder
  is imported, the fluted 3D geometry is spun about the spindle axis `Z` and projected to 2D masks
  in `(r, z)`, one for what cuts and one for what does not. The raw helical flutes and clamp screws
  are never subtracted from the stock of a spinning tool ([[docsDECISIONS|DECISIONS.md]], X2). The
  gauge length `Z` and the cutting contour are then joined with, or replaced by, a presetter's
  optical or laser scan of the real tool (for example a DXF silhouette from a ZOLLER »smile«, or an
  ISO 13399 profile), with radial runout as an interval `[r_min(z), r_max(z)]`.
- **Implemented & Measured:** in simulations a tool is a set of balls. A ball-nosed tip is exact,
  and a holder is covered by balls up to 1.5 mm too large ([[docsDECISIONS|DECISIONS.md]], G36). The
  brief already plans the tool as a revolved profile (C3). No tool file and no presetter data is
  read.
- **Open:** sample data from the owner, a vendor tool STEP and a presetter export. Both would be
  private files and stay on this computer. A DXF reader is a new importer. What presetters export
  has not been checked against a real file.

###### #14. G-code certifier before cycle start, with crash attribution

- **Goes with:** C3 and Q3.3.
- **Planned / Roadmap (Modelled, not yet measured):** the calibrated tool assembly, widened by its
  runout, is swept over the stock and the fixture before the program runs on the machine. The
  result certifies the clearance of holder and shank, catches a plunge with the dead centre of a
  tool that does not cut there (`NON_CENTER_CORE`), and shows where a reground diameter or a worn
  corner moves a datum out of tolerance. Every finding names the zone of the tool and the move.
- **Depends on:** C1 to C3 (sweeps and the G-code reader), #1 (roles) and #13 (the tool).

###### C4. Simple toolpath generators

- **Planned / Roadmap (Modelled, not yet measured):** drop-cutter raster finishing and Z-level
  roughing for 3 axes, generated on the field and shown in the playback of C3.

###### #15. Cutter offsets for general cutters, by convex support functions

- **Goes with:** C4.
- **Planned / Roadmap (Modelled, not yet measured):** closed-form tangent cutter locations (`CL`)
  for any convex `(r, z)` profile, flat, bull-nose, barrel or circle-segment, and tapered, from the
  first derivative of the surface, `grad f`. For barrel cutters the flank is matched to the
  curvature from #10. Every location is then checked globally against the field of the part, which
  removes gouges in concave corners.
- **Depends on:** C4, #10 and #13.

###### #16. CAD and CAM integrals with bounds

- **Goes with:** C3 and M7.
- **Planned / Roadmap (Modelled, not yet measured):** volume, removed stock, mass and inertia from
  an octree pruned by intervals, with the divergence theorem. A cell that is certainly inside is
  integrated in closed form, so there is no voxel or sampling noise. Cells that the surface passes
  through set the width of the bound, and refining them narrows it. Cutter engagement and removal
  rate come from 1D rays and arcs along the cutter's envelope against the stock field. The motion
  planner, not the field engine (#6), couples curvature to the S-curve of a move (`v`, `a`, `j`,
  `s`) through `a_n = k_n * v^2`.
- **Depends on:** C2 and C3 for removed stock, and #10 for curvature.
- **Draws on:** the divergence theorem. Sharp and Jacobson 2022 are a precedent for the scheme:
  cells proven inside are added up, and the cells left unknown give the largest and the smallest
  possible value. For their estimate they sample the unknown cells. This step reports the interval
  ([[REFERENCES_1|REFERENCES.md]]).

###### #17. Tools that do not spin, and force waves per flute

- **Goes with:** C3 and the steps after it.
- **Planned / Roadmap (Modelled, not yet measured):** the raw 3D solid of a vendor tool is kept
  beside its spun `(r, z)` twin. It is used for operations where the tool does not spin: touch
  probes, broaching, and the oriented retract of a boring bar (`G76`, `G87`). It is also used for
  integrals of one flute against the stock over one revolution, which give the cutting force
  `F(t)`, the deflection of thin walls and chatter.
- **Confirmed by the owner on 2026-12-10** ([[docsDECISIONS|DECISIONS.md]], U39): the second half is
  cutting physics. Brief section 6 listed force and wear physics as not planned, and U29 of
  2026-12-07 kept them out "for now". Force, wall deflection and chatter are planned now, in this
  step, and the brief's line was changed. Wear physics stays out.
- **Open (our note):** the force half cannot be checked by geometry alone. A force model needs
  cutting coefficients for each material and tool, and chatter needs to know how tool and machine
  vibrate. Both come from measurements on a real machine, so the pass marks of this half need data
  from the owner. What the simulation of Phase 2 keeps for it is how much material the tool is in
  ([[docsARCHITECTURE|ARCHITECTURE.md]], "Engagement").

###### Gate G1. Thesis check

- **Planned / Roadmap (Modelled, not yet measured):** the GPU engine with certified bounds is
  compared with an optimised multi-threaded float64 reference on the processor, with a simple
  voxel or dexel baseline on the GPU at equal accuracy, and NanoVDB is compared with a hash grid.
  If the GPU engine is not roughly 10 times as fast as the processor reference at equal error, the
  work stops and is reported. Before it, three things are defined with the owner: which reference,
  which hardware, and what "equal error" means (brief section 5).
- **Where it stands in the order:** the brief places it after C4. It is listed last here by the
  owner's rule of 2026-12-10 for Phase 1, that the steps of a phase run before its gate (U36).
  Whether that holds for Phase 2 as well is asked in [[docsOPEN_QUESTIONS|OPEN_QUESTIONS.md]], B17.

##### Phase 3: deeper engine

Nothing of it is started. By the brief its steps run in the order M4, M5, M6, M7. The three steps
added on 2026-12-10 stand where they are needed: #18 and #19 before M5, the rest of #20 with M7. The first part of #20 runs in Phase 1, after #5
(U40).

###### M4. Continuous 5-axis swept volumes

- **Planned / Roadmap (Modelled, not yet measured):** sweeps of a tool that moves in five axes at
  once, with alternative sweep methods behind the sweep interface (SVSDF, spacetime continuation, a
  conservative depth buffer), validated at high resolution.

###### #18. Interval-valued gradients for topological certification

- **Goes with:** M5, which it comes before.
- **Planned / Roadmap (Modelled, not yet measured):** forward differentiation of first order on
  intervals, over the bricks that hold the surface. Where `0` is not in `grad f([X])`, Snyder's
  test, the surface in that box is smooth and has one sheet. This certifies that there is no
  hidden pinch in a thin wall, no missed small tunnel and no offset contour that crosses itself.
- **Implemented & Measured:** ranges of the value over a box are built
  ([[docsARCHITECTURE|ARCHITECTURE.md]], section 6.3). Gradients are point values. Another kind of
  check exists: a solid is searched for a surface that passes through itself as it is read. Over
  the 1,595 public files it finds 10 solids, all coil springs whose coils overlap
  ([[reportsP6|reports/P6.md]], item 4).
- **Note (ours):** in a field of `min` and `max` the gradient jumps at every crease. The test
  therefore applies inside one leaf, and creases are found by `Face ID` (#10).

###### #19. Exact Euclidean distance through Boolean cuts, by intersection-curve witnesses

- **Goes with:** M5 and M7, which it comes before.
- **Planned / Roadmap (Modelled, not yet measured):** a cut `max(A, -B)` gives the true distance at
  any radius `r > 0` and no longer only a lower bound. The nearest point on the curve where two
  surfaces meet is found by a witness for each pair, or by a local projection onto both. Offsets,
  the shells and blends of M7 and the constant-engagement fields of M5 then do not bulge next to
  the rim of a cut.
- **Implemented & Measured:** this exists for parts designed here that have no offset and hold no
  STEP solid. The engine works out the faces, edges and corners of a design, and the exact distance
  is the smallest over them ([[docsDECISIONS|DECISIONS.md]], U33, G32, G37). On four designs it is
  exact at 6,000 of 6,000 test points, where the formula alone was exact at 4,412 to 5,938
  ([[DESIGNS|reports/DESIGNS.md]]). With the formula asked first, getting a design ready
  and 10,000 distances take 74 ms on the GPU, average of 8 designs, all of them exact
  ([[RACE|reports/RACE.md]]). Elsewhere the answer is a lower bound and says so.
- **What is left:** designs with an offset, designs that hold a STEP solid, and the general search
  that the architecture plans as `Certify::Exact` ([[docsOPEN_QUESTIONS|OPEN_QUESTIONS.md]], B5,
  B11).

###### M5. Curve tracing and 3D constant engagement

- **Planned / Roadmap (Modelled, not yet measured):** curves traced as the intersection of fields,
  and toolpaths of constant engagement in 3D. The brief marks this step as a research risk.

###### M6. Accessibility and sequencing

- **Planned / Roadmap (Modelled, not yet measured):** what a tool can reach, and the order of
  operations, measured against the PARC baseline.

###### M7. CAD modelling layer

- **Planned / Roadmap (Modelled, not yet measured):** parametric editing, sketches, blends, shell,
  patterns, mass properties, meshing that keeps features, and the naming of faces that an edit
  splits or merges, only as far as the history of features needs it. Two parts of it stand
  earlier in the plan: round features of an imported part are recognised in #23 and edited in
  #24, both in Phase 1.5.
- **Implemented & Measured:** a first part of it came early, with P2: the feature layer of the
  shape file, with named faces, datums, a state for every feature and edits as commands with undo
  (criteria 25 to 29, [[reportsP2|reports/P2.md]]).

###### #20, the rest. Composable Python layer: geometry as code

- **Goes with:** M7. Its first part, shapes written in Python, runs in Phase 1 after #5 (U40).
- **Planned / Roadmap (Modelled, not yet measured):** `python/` grows into an authoring layer with
  reusable sub-assemblies, constraints on parameters and bindings to processes. It compiles
  deterministically to the `.shape.json` of #5.
- **Implemented & Measured:** the Python package loads parts, asks distances and runs simulations
  through a small C interface with ctypes and NumPy ([[docsDECISIONS|DECISIONS.md]], G34;
  [[SIMULATE|reports/SIMULATE.md]]). It does not write shapes. A shape file is written by
  hand or by a tool.
- **How it would be checked (proposal):** the same script gives the same bytes on every run and
  platform.

##### Phase 4: the CAD/CAM product, built last

Plan only. Nothing of it starts before the owner approves [[docsPRODUCT_ROADMAP|PRODUCT_ROADMAP.md]],
which breaks each step down (Q1.1 and so on) and is updated after Phase 3. The earlier phases only
have to keep these steps possible, so that nothing has to be thrown away or redesigned. The order
inside this phase is set when it is planned. #21 and #22 were added on 2026-12-10.

###### Q1. CAD application

- **Planned / Roadmap (Modelled, not yet measured):** sketcher, feature tree, parametric editing,
  assemblies.

###### Q2. CAM application

- **Planned / Roadmap (Modelled, not yet measured):** setups and work coordinate systems, stock, a
  tool library, operations (roughing, finishing, 3+2, continuous 5-axis), a simulation view,
  machine models, and collision with machine and fixture.

###### Q3. Output: post-processors and G-code

- **Planned / Roadmap (Modelled, not yet measured):** post-processors and G-code for our own
  controllers, with the emitted program simulated. The first test target is Mazak ISO on a
  VARIAXIS 630-5X with an M640M control.
- **Before it is planned:** driving our own controllers and 3D printers without G-code
  ([[docsOPEN_QUESTIONS|OPEN_QUESTIONS.md]], C6).

###### Q4. Drawings and import

- **Planned / Roadmap (Modelled, not yet measured):** 2D drawings with views, sections and
  dimensions, and the import of DWG, DXF and PDF.

###### Q5. Inspection (CMM)

- **Planned / Roadmap (Modelled, not yet measured):** inspection planning, probe paths and
  deviation reports.
- **Implemented & Measured:** a first piece exists in the viewer of P4: an STL scan is compared
  with the part ([[reportsP4|reports/P4.md]], mark 47).

###### #21. Derivatives by parameter, and Reynolds transport boundary integrals

- **Goes with:** Q5 and Q2.
- **Planned / Roadmap (Modelled, not yet measured):** derivatives with respect to the parameters
  of a shape, `df / dtheta`, are carried separately from the gradient in space, `grad_x f`. They
  drive the inverse fitting of Q5: the real diameter of a machined hole, a tool-wear offset or the
  tilt of an axis, solved from a cloud of scan points. They also give boundary integrals on `f = 0`
  by the Reynolds transport theorem, `d/dtheta` of `int g dV`, without the bias of a smoothed step,
  for optimising mass, wall thickness and toolpaths.
- **Implemented & Measured:** parameters have names and can be changed by command. 1,000 versions
  of a design are evaluated in one call from Python ([[SIMULATE|reports/SIMULATE.md]]).
  No derivative with respect to a parameter is computed.
- **Draws on:** Fayolle and Maltsev 2025 ([[REFERENCES_1|REFERENCES.md]]), read on 2026-12-10. It
  confirms that derivatives in space and derivatives by parameter are separate things. Three
  points for this step: the paper uses POSITIVE inside, the opposite of ours. Its fit minimises the
  squared value of the field, which is a distance only for a true distance function, so the
  residual here would be the certified distance with its status. And in its example gradient
  descent alone ended far from the data until another search had found the start, so this step
  should also be tested from a start that is not close.

###### #22. Meshes with a certified tolerance, and selective analytic STEP export

- **Goes with:** Q1 and Q4.
- **Planned / Roadmap (Modelled, not yet measured):** 3MF and STL meshes with a bound on their
  Hausdorff distance from the field, grouped by `Face ID`. For STEP, the trimmed loops of analytic
  B-rep faces are rebuilt at export time by tracing the curves where fields meet (M5). Fields stay
  the only kernel inside.
- **Implemented & Measured:** the display mesh is checked against the field while it is made, and
  what is beyond its tolerance is drawn striped and counted ([[docsDECISIONS|DECISIONS.md]], V3). The
  engine reads STL and writes neither meshes for export nor STEP. For a design it already works out
  a read-only table of faces, edges and corners (U33).
- **Confirmed by the owner on 2026-12-10** ([[docsDECISIONS|DECISIONS.md]], U39): brief section 6
  listed STEP export as not planned, and [[docsPRODUCT_ROADMAP|PRODUCT_ROADMAP.md]] said a design
  cannot leave as STEP. This step changes that for Phase 4, and the brief's line was changed. The
  rule against a B-rep modelling kernel is not touched: nothing is modelled on the loops, they are
  written and forgotten.
- **How it would be checked (proposal):** the bound of a mesh is certified by the field in both
  directions. An exported STEP file, read back by our own reader, gives the same field within the
  stated bound, and an outside kernel reads it in tests.

##### Where the added steps go beyond the brief

The steps added on 2026-12-10 and on 2026-12-11 are part of the plan. This table lists the points where they say
more than the brief or an earlier decision did, and how each point stands.

| Point | The brief or an earlier decision | The added step | Standing |
|---|---|---|---|
| STEP export | Brief section 6: not planned at all. [[docsPRODUCT_ROADMAP\|PRODUCT_ROADMAP.md]], section 2. [[docsOPEN_QUESTIONS\|OPEN_QUESTIONS.md]], C2 | #22: selective analytic STEP export in Phase 4 | Confirmed by the owner on 2026-12-10 (U39). The brief's line is changed |
| Cutting force, deflection, chatter | Brief section 6: force and wear physics not planned. U29: out for now, can be added later | #17: force per flute, thin-wall deflection and chatter in Phase 2 | Confirmed by the owner on 2026-12-10 (U39). The brief's line is changed. Wear stays out |
| A phase between Gate 1 and Phase 2 | Brief section 5: Phase 2 follows Gate 1 | Phase 1.5, #8 to #12, and since 2026-12-11 #23 to #27 | New |
| Edits on an imported part | Brief section 6: B-rep modelling operations are not planned. M7: parametric editing, in Phase 3 | #23 and #24: round features of an imported part are recognised, and edited as field operations with undo, in Phase 1.5 | Added by the owner on 2026-12-11 (U47). Consistent with the brief: the field is edited, the STEP file and its faces are not |
| The viewer after Phase 1 | Brief section 5, P4: a viewer to see, probe and check a model. Q1: the CAD application, in Phase 4 | #25 to #27: the viewer reaches the controls the engine already has for one open model, a parameter change is evaluated in place, and earlier results are marked stale after an edit | Added by the owner on 2026-12-11 (U49). No new engine capability. Heavy batch work stays out of the page |
| Steps #1 to #7 before Gate 1 | Brief section 9: Gate 1 follows P6 | #1 to #7 run in Phase 1 | Decided by the owner on 2026-12-10 (U36) |
| First part of #20 before Gate 1 | Brief section 9: Gate 1 follows P6 | Shapes written in Python, after #5 | Decided by the owner on 2026-12-10 (U40) |
| Gate G1 | Brief section 5: after C4 | Listed after #13 to #17, at the end of Phase 2 | Asked in B17 |
| A licence | U13: no licence yet | #7: an explicit `LICENSE` | Set aside by the owner on 2026-12-10 (U37, C9), and dropped on 2026-12-11 (U45) |
| Linux and CI | T2: MSVC and clang-cl on Windows | #3: a headless Linux preset and CI | New |
| Tool geometry | Brief section 3: a tool is a revolved 2D profile | #13 keeps that for spinning tools. #17 adds the raw 3D solid for tools that do not spin | Consistent |
| B-rep kernel | Brief section 2: no B-rep modelling kernel | Unchanged. #22 rebuilds loops only at export. #24 edits the field and leaves the faces of the file as they are | Consistent. U33 draws the same line |

##### What is ruled out

Recorded in [[docsDECISIONS|DECISIONS.md]], X1 to X8, and summarised in
[[docsARCHITECTURE|ARCHITECTURE.md]], section 17: warping depth images for the live view, subtracting
a raw fluted tool, sphere tracing made safe by a gradient at one point, Hessians through the whole
tree, third derivatives of the field, hole checks by integrating curvature, voxel integrals with a
smoothed step, and neural weights in the kernel.
<!-- context:end -->

## Connections
- [[DESIGNS]] - `references` [EXTRACTED]
- [[FINGERPRINT_5]] - `references` [EXTRACTED]
- [[FORMULA_15]] - `references` [EXTRACTED]
- [[FREEFORM_2]] - `references` [EXTRACTED]
- [[FREEFORM_GPU]] - `references` [EXTRACTED]
- [[RACE]] - `references` [EXTRACTED]
- [[README]] - `references` [EXTRACTED]
- [[REFERENCES_1]] - `references` [EXTRACTED]
- [[RUNBOOK]] - `references` [EXTRACTED]
- [[Roadmap every phase and step of the plan]] - `contains` [EXTRACTED]
- [[SHAPE_FORMAT]] - `references` [EXTRACTED]
- [[SIMULATE]] - `references` [EXTRACTED]
- [[STEP3]] - `references` [EXTRACTED]
- [[STEP5]] - `references` [EXTRACTED]
- [[STEPS_23_24]] - `references` [EXTRACTED]
- [[docsARCHITECTURE]] - `references` [EXTRACTED]
- [[docsCOST_PLAN]] - `references` [EXTRACTED]
- [[docsDECISIONS]] - `references` [EXTRACTED]
- [[docsOPEN_QUESTIONS]] - `references` [EXTRACTED]
- [[docsPRODUCT_ROADMAP]] - `references` [EXTRACTED]
- [[docsPROJECT_BRIEF]] - `references` [EXTRACTED]
- [[docsTASKS]] - `references` [EXTRACTED]
- [[plansP6]] - `references` [EXTRACTED]
- [[refsREADING_LIST]] - `references` [EXTRACTED]
- [[reportsP1]] - `references` [EXTRACTED]
- [[reportsP2]] - `references` [EXTRACTED]
- [[reportsP4]] - `references` [EXTRACTED]
- [[reportsP6]] - `references` [EXTRACTED]
- [[reportsSTEP4]] - `references` [EXTRACTED]
- [[reportsSTEPS_1_TO_7]] - `references` [EXTRACTED]
- [[reportsVIEWER_FIXES]] - `references` [EXTRACTED]
- [[specsC1]] - `references` [EXTRACTED]
- [[specsP1]] - `references` [EXTRACTED]
- [[specsP2]] - `references` [EXTRACTED]
- [[specsP4]] - `references` [EXTRACTED]
- [[specsSTEPS_1_TO_7]] - `references` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Community_84