---
source_file: "README.md"
type: "document"
community: "Community 133"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Community_133
---

# README.md

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [README.md](vscode://file/C:/Users/3agamawy/fieldgeom/README.md) · 383 lines

Recent commits:

- 2026-12-08 · `b870099db` · README: the web viewer, the fingerprint, freeform faces on the GPU, the RTX 5070 run
- 2026-12-08 · `063fe9524` · README: touching and overlapping solids, simulations, Python. A7 kept as a question for P6
- 2026-12-08 · `be38a35c5` · Notes and report: 61 refused files are read, overlapping coils are one body
- 2026-12-08 · `4fe5492f3` · Report on freeform faces, and what is left without a side
- 2026-12-07 · `a0760bb4c` · Speed test: compare another GPU with the GTX 1080
- 2026-12-06 · `7f336c1ba` · docs: step 3 report, decisions and status
- 2026-12-06 · `3693c6f36` · README: the shape file's node kinds as accepted today
- 2026-12-06 · `c59db88bf` · README: step 2 done, with its interactive and measured results
- 2026-12-04 · `f0e0731b7` · fg view: a file without a solid is called "no solid", not "failed"
- 2026-12-04 · `0b0d62616` · docs: research/references lists the reference papers with links
- and 4 earlier

### Full text

#### fieldgeom

A GPU-native, field-based geometry engine, and in the long run a CAD/CAM product built on it.

Geometry is represented as analytic signed distance fields: for any point in space, the engine
gives the distance to the part's surface, whether the point is inside or outside, which face of
the original model is nearest, and a certified bound on the error of that answer. A sparse,
adaptive grid is kept only as a cache derived from the analytic fields.

The aim is one kernel for design, machining and inspection: the same field graph that defines a
part is what gets machined, simulated and measured.

**Status:** early development. The engine reads STEP files and its own shape files, turns each part
into a distance field with a certified error bound, and answers on the processor or on an NVIDIA GPU:
`fg probe` at any point, slices and surfaces in `fg view`. Freeform faces (B-spline surfaces and
surfaces of revolution and extrusion) are read too (`docs/reports/FREEFORM.md`). So are solids that
touch themselves along an edge, and coil springs whose turns overlap, which count as one body.
`fg simulate` and a Python package [[SIMULATE|run many toolpaths]] against a part and
its fixture. `fg fingerprint` writes a part's field as an
[[FINGERPRINT_4|equation and a short code]] that stay the same when the part is moved
or turned.

**The web viewer** runs on your own computer: drop a STEP file on the page, turn the solid, click
it for the distance and its error bound, cut it open, and lay an STL scan of the same part over it.
It is built and is being tested on real files. More below.

**In progress:** near freeform faces the GPU still asks the processor. Moving that search to the
GPU [[FREEFORM_GPU|passed its trial]] and is being built into the engine. In the
trial, on the middle one of 11 public parts, the GPU was 12.1 times as fast as 8 processor threads,
and there was no point where the two disagreed.

**Speed:** [[RACE|measured against Open CASCADE and CadQuery]]. To compare your own
GPU with ours, run the [[speedtestREADME|speed test]]. It needs only Windows and an NVIDIA driver.
On an RTX 5070 the GPU's part of a simulation ran 4.7 times as fast as on the GTX 1080 this is
developed on, with the same answers. The whole job ran 4.1 times as fast, with that computer's
processor slowed to about the speed of ours
(both runs (`docs/reports/FORMULA.md`)).

##### Why fields, and why on the GPU

Seven interactives explain the idea. Click a picture to open the live version. They show the
planned design with simple shapes, not fieldgeom's code, and every timing in them is modelled from
published peak specifications, not measured. Step 4 of the plan below is the speed check that will
measure them.

###### 1. B-rep against field, in 2D

[[imgplate-2d.png|![A plate with a hole as a B-rep and as a distance field, in 2D]]](https://3agamawy.github.io/fieldgeom/interactives/#plate-2d)

A B-rep kernel such as Parasolid or Open CASCADE holds the plate as a graph of faces, edges and
vertices. Slide the hole across the plate's edge and that graph has to be cut and sewn again. As a
field the same plate is one function, `max(box, -hole)`, and moving the hole changes one number.

###### 2. The same plate in 3D

[[imgplate-3d.png|![The plate in 3D: faces and edges on the left, shells of the field on the right]]](https://3agamawy.github.io/fieldgeom/interactives/#plate-3d)

The field fills all of space. Each shell is the set of points at one distance from the part, and
the probe sphere touches the part exactly at its closest point.

###### 3. CPU against GPU

[[imgcpu-gpu.png|![A 6-core CPU and a GTX 1080 rendering the same field]]](https://3agamawy.github.io/fieldgeom/interactives/#cpu-gpu)

An i7-8700K and a GTX 1080 render the same field. Large jobs in single precision belong on the
GPU. Small jobs and double precision favour the CPU. Modelled, not measured.

###### 4. GPU against a more powerful GPU

[[imgtwo-chip-race.png|![A GTX 1080 and an RTX 5090 rendering the same field]]](https://3agamawy.github.io/fieldgeom/interactives/#two-chips)

The same race between any two chips, from the GTX 1080 of 2016 to an RTX 5090 and an H200. A
bigger GPU needs a bigger batch of points before its advantage shows. Modelled, not measured.
[All five chips on one chart](https://3agamawy.github.io/fieldgeom/interactives/#generations).

###### 5. Why a GPU cannot shorten B-rep Booleans

[[imgbrep-pipeline.png|![Drilling holes into a plate with a B-rep kernel, timed three ways]]](https://3agamawy.github.io/fieldgeom/interactives/#brep-race)

A B-rep kernel drills the holes one after another. Each hole cuts the result of the one before, so
the Booleans form a chain that cannot be spread over many processors. Tessellating and drawing can
be, which is why the usual split keeps the kernel on the CPU and gives the GPU only the triangles.
Pushing the kernel itself onto the GPU does not help in this model: every hole still waits for the
one before, and each small step pays for launching GPU work and copying its data across.
Illustrative model, not measured.

###### 6. How a field avoids that chain

[[imgbrep-vs-field.png|![A B-rep kernel on the CPU and a field on the GPU doing the same job on a plate with holes]]](https://3agamawy.github.io/fieldgeom/interactives/#head-to-head)

In a field each hole is one more `max()`, and there is no topology to rebuild. The interactive runs
four jobs both ways. In its model, building or editing the plate is about even at twelve holes and
tips towards the field as holes are added. Measuring a million scan points is far faster as a
field on the GPU. Redrawing an unchanged part is faster from the B-rep's cached triangles, which
is the case fieldgeom's brick cache and meshing are planned for. Illustrative model, not measured.

###### 7. Why fields through the whole stack

[[imgwhole-stack.png|![A translated CAD, CAM and inspection stack beside one where every stage asks the same field]]](https://3agamawy.github.io/fieldgeom/interactives/#stack)

Today a design is translated at every stage: tessellated for display, exported as a mesh to CAM,
exported again for inspection. Each copy adds error and loses the identity of the faces. With a
field, every stage asks the same function, so there is one copy of the geometry and nothing to
translate. That is why fieldgeom uses fields from design to inspection. The values shown are
typical examples, not measurements.

All fourteen interactives, with their explanations, are on one page:
[fieldgeom explained](https://3agamawy.github.io/fieldgeom/interactives/). The last three show
what step 2 built and what its tests measured.

##### Step 1, done: reading and viewing STEP

- **`fg inspect model.stp`** reads a STEP file (AP203, AP214 or AP242) and reports its units, its
  parts and assembly tree, its faces and edges by kind, whether each solid is a closed shell,
  bounding boxes in millimetres, the tolerance the file states beside the gaps actually measured,
  and every entity that was not converted. `--json` gives the same report in a fixed layout.
- **`fg view model.stp`** writes a self-contained HTML page: a 3D outline of the model's edges
  beside that report, with picking and colouring by face, instance or curve kind. The page needs no
  server and loads nothing from the network.
- **The engine API** (`fg::api::Engine`) runs an import as a cancellable job with progress. `fg` is
  a client of it, as every later UI will be.

What it did not do at the end of step 1: there was no distance field yet, and faces on B-spline
surfaces were counted and reported but not converted. Step 2 below added the field.

Measured in December 2026, with details in [[reportsP1|`docs/reports/P1.md`]]: 184 tests
pass with MSVC and with clang-cl. The reader loads 37 public sample files (NIST and STEPcode test
files, which are not part of this repository) with 0 errors and 2,606 warnings: 42 solids, all
closed, 7,987 faces and 19,265 edges, the slowest file in 0.12 s. One of the files holds only
tessellated geometry, which is reported and not converted. 18.5% of the faces are not exact yet,
because they lie on a B-spline surface or have a B-spline edge.

###### Where the imported solid goes next: the face-set leaf and its BVH

Step 1 reads a solid as exact faces. Step 2 turns that solid into one building block of the field,
the face-set leaf, and searches its faces through a bounding volume hierarchy (BVH). The two
interactives show that design. Both were built in step 2.

[[imgface-set.png|![A probe point measured against the five faces of a plate with a hole]]](https://3agamawy.github.io/fieldgeom/interactives/#face-set)

**The face-set leaf.** To answer one query the leaf measures the distance to every face, keeps the
closest, and reads inside or outside from the normal at the closest point. The answer names the
face it came from.

[[imgbvh.png|![Nested boxes around the faces, with the boxes a query skips]]](https://3agamawy.github.io/fieldgeom/interactives/#bvh)

**The BVH.** The faces are grouped into nested boxes. A query skips every box that is farther away
than the closest face found so far, so it measures a handful of faces and still returns exactly
the same answer.

##### Step 2, done: files and shapes as fields

![Step 2 in four tabs: a slice through an imported part with its nearest face, the shape file, the feature layer, and curved edges (`docs/interactives/img/step2.png`)](https://3agamawy.github.io/fieldgeom/interactives/#step2)

The interactive walks through the four parts of step 2, one tab each. It is drawn in 2D, and the
numbers it quotes are measured.

- **2a. An imported solid as a field.** Each solid of a STEP file becomes a face-set leaf: the
  distance to every face as the file states it, the nearest kept, the sign from that face, and the
  face's number attached. `fg probe model.stp x y z` gives the distance, inside or outside, the
  face, its STEP entity and its assembly occurrence, and a certified error bound. `fg view` gains
  slices through the field. Faces that cannot be evaluated yet answer as bounds and say why.
- **2b. The shape file.** A part can be written directly as a field: a JSON file that holds the
  field graph (planes, spheres, boxes, cylinders, capsules, cones, tori; moves and rotations;
  union, intersection, difference, offset) with named parameters. Profiles and revolves are
  reserved in the format and not accepted yet. `--set name=value` changes a parameter before the field is built.
- **2c. The feature layer.** Holes, pockets, slots, bosses and 21 more kinds are declared with
  named faces and datums. Edits are commands with undo. After each edit the engine works out from
  the field what became of every feature: "ok", "changed" (a hole that now breaks out of the part)
  or "broken", with a remedy. `fg features` reports them.
- **2d. Curved edges.** Faces whose edges are B-spline curves, hyperbolas or parabolas are
  evaluated exactly, using only add, subtract, multiply, divide and square root, so the answers are
  the same on every platform.

Measured, with details in [[reportsP2|`docs/reports/P2.md`]]:

- **Error bounds:** the largest on the test models is 1.87e-12 mm. A wider bound comes from a
  file's own gaps, which are measured and added.
- **Sign:** 0 disagreements with an independent ray count on 1,588 public STEP files (NIST,
  STEPcode, SolidCraft and the BenchCAD edit set, none of them in this repository). Certified
  points per folder: benchcad 99.9%, nist 100.0%, solidcraft 100.0%, stepcode-data 99.8%. Most
  of the rest belongs to one invalid file and to two with a kind of edge that is not read yet.
- **Against Open CASCADE:** on the 745 before/after pairs of the BenchCAD edit set, 26,956,671
  points were classified by both. They disagreed at 19. Each was checked by hand against the
  part's own geometry, and each was an error of Open CASCADE's. Open CASCADE was used in a test
  script only. It is not part of fieldgeom.
- **Build:** 453 of 453 tests pass on MSVC and clang-cl, and both compilers give the same bits.

[Every pass criterion and what it measured](https://3agamawy.github.io/fieldgeom/interactives/#tests),
and [why some answers are bound-only](https://3agamawy.github.io/fieldgeom/interactives/#witness)
(a field written as block minus cutters is only a lower bound next to an opening; the engine says
so and never calls it exact).

##### The web viewer

Built on 8 December 2026 and now being tested on real files. What it must do, with its pass marks,
is in [[P4|`docs/specs/P4.md`]]. Its report follows when that test is done.

- **What runs.** `fg_service` is a small program around the engine that also serves the page. It
  listens on your own computer only, asks for a key that it makes new at each start, and connects
  to nothing. Files stay in memory: nothing is written to disk, and a file is forgotten when it is
  closed or the program ends.
- **Open a file.** Drop a STEP file or a shape file on the page. The outline comes first and the
  shaded solid follows, with a progress bar and a Cancel button. The tree on the left lists the
  parts and their faces, and a list says what the file holds that was not converted, and why.
- **Check it with numbers.** Click the part. The engine follows the click as a ray through the
  field, never through the triangles, and gives the place, the face, the distance and the error
  bound. A second click adds the distance between the two. A point can also be typed in.
- **Cut it open.** A cut along x, y or z, moved with a slider, coloured by distance, by error
  bound, by nearest face or by status.
- **Compare a scan.** Drop an STL of the same part on the page. Its numbers are read as
  millimetres. The map shows where the scan has too little material and where it has too much. It
  looks from the scan to the part, so a piece that is missing from the scan altogether shows only
  as a gap.

Parts with freeform faces work, but their solid and their cuts are slow today: near such faces the
processor still does the work. [[FREEFORM_GPU|Freeform faces on the GPU]] is meant to
change that.

To start it, build the engine and the page as [[RUNBOOK|`docs/RUNBOOK.md`]] says, then
double-click `start_viewer.bat`.

##### Design principles

- **Analytic fields are the source of truth.** Grids and bricks are caches.
- **Every result carries an error bound.** Bounds and culling use interval arithmetic, not
  sampling.
- **CPU reference first.** A float64 CPU implementation comes first. The GPU must match it within
  the stated bound.
- **Our own STEP reader, read-only.** STEP files are parsed and converted to fields. There is no
  B-rep modelling kernel.
- **Persistent identity.** Every surface patch maps back to the face and assembly instance it came
  from, and that identity survives edits.
- **Engine and app are separate.** The engine exposes a versioned API (C++, Python and a service
  interface). Every UI, including the first viewer, is a client of it. Long work runs as
  cancellable jobs with progress.
- **Conventions:** distances are negative inside (union = min). Lengths are in millimetres
  internally. Results are deterministic.

##### Phase 1 build plan (current order)

Phase 1 delivers this: load a STEP model, convert it to the engine's distance-field
representation, and see, probe and check the result. To show real results early and allow a stop
at each step, it is being built in this order (details in
[[docsCOST_PLAN|`docs/COST_PLAN.md`]]):

| Step | What it delivers | Status |
|---|---|---|
| **1. Finish P1, with a first view** | `fg inspect` reports a STEP file's units, parts and assembly tree, faces and edges by kind, whether each solid is a valid closed shell, its real tolerance, and everything unsupported. `fg view model.step` writes a self-contained HTML page with a 3D outline of the model's edges beside that report | done |
| **Gate S1** | Hard stop. The views and sample files are checked before step 2 starts | passed |
| **2. P2 (slimmed), with slices** | `fg probe` gives distance, inside/outside, face and instance id, and error bound at any point. The view gains slices through the field. Added to it: the shape file, the feature layer and edges on B-spline curves | done ([[reportsP2\|report]]) |
| **3. Finish the view** | Legend, layout, and speed on the largest file. Added to it: a shaded 3D surface for shape files, traced from the field and checked against it, that a slice cuts open | done ([[STEP3\|report]]) |
| **4. GPU speed check** | GPU against CPU at equal error bound on an imported part's field | done ([[reportsSTEP4\|report]]) |
| **5. The engine on the GPU** | Whole scenes, designs by their formula, simulations of a tool against part and fixture from Python, freeform faces | done ([[STEP5\|GPU]], formula (`docs/reports/FORMULA.md`), [[DESIGNS\|designed parts exact]], [[SIMULATE\|simulations]], freeform faces (`docs/reports/FREEFORM.md`)) |
| **P4. The web viewer** | Open a STEP file in the browser, see it as a solid, probe it with a click, cut it open, compare an STL scan with it | built, being tested on real files ([[P4\|what it must do]], [[RUNBOOK\|how to start it]]) |
| **Freeform faces on the GPU** | Near a freeform face the GPU gives the whole answer itself (distance, nearest face, side) and no longer asks the processor | trial passed, engine work in progress ([[FREEFORM_GPU\|plan and trial result]]) |

Next: the fixes from the test of the viewer, then hardening on real files (P6) and the review of
Phase 1 (Gate 1).

##### All phases

###### Phase 1: STEP in, distance-field engine, see it

| Item | Content | Status |
|---|---|---|
| P0 | Repository, build, test runner, benchmark harness | done |
| P1 | STEP reader: ISO 10303-21 parsing; AP203, AP214 and AP242 geometry and topology; units; assemblies; topology validation and measured tolerance | done ([[reportsP1\|report]]) |
| P2 | B-rep to field: the CPU float64 reference with error bounds | done in its slimmed form, as step 2 ([[reportsP2\|report]]) |
| P3 | GPU evaluation: face hierarchy with lower-bound culling, brick cache, GPU matching the CPU within the bound | done ([[STEP5\|report]]) |
| P4 | Upload and viewer, the first client of the engine API: face and instance tree, 3D view, sections coloured by distance, click-to-probe, error-bound heat map | built, being tested on real files ([[P4\|what it must do]], [[RUNBOOK\|runbook]]) |
| P5 | Freeform faces: trimmed B-spline surfaces with certified bounds; surfaces of revolution and extrusion | done on the CPU (report (`docs/reports/FREEFORM.md`)). Near such faces the GPU still asks the CPU: the search on the GPU passed its trial and is in progress ([[FREEFORM_GPU\|plan and trial result]]) |
| P6 | Hardening on real files and larger assemblies | |
| Gate 1 | Review of Phase 1 | |

###### Phase 2: cuts (after Phase 1 is approved)

| Item | Content |
|---|---|
| C1 | Cusp test and the tool-sweep tests |
| C2 | Guaranteed interval culling for tool sweeps, with a workload of 500,000 cutter locations |
| C3 | Cut playback for 3-axis and 3+2: tools, stock, toolpaths, G-code reading, deviation and gouge display |
| C4 | Simple toolpath generators: raster finishing and Z-level roughing |
| Gate G1 | Thesis check: the GPU against an optimized CPU reference at equal error |

###### Phase 3: deeper engine

| Item | Content |
|---|---|
| M4 | Continuous 5-axis swept volumes |
| M5 | Curve tracing as field intersection, and 3D constant engagement |
| M6 | Accessibility and sequencing |
| M7 | CAD modelling layer: parametric editing, sketches, blends, shells, patterns, mass properties, meshing |

###### Phase 4: the CAD/CAM product (planned only, built last)

| Item | Content |
|---|---|
| Q1 | CAD application: sketcher, feature tree, parametric editing, assemblies |
| Q2 | CAM application: setups, stock, tool library, operations, simulation, machine models and collision |
| Q3 | Post-processors and G-code output, with simulation of the emitted program |
| Q4 | Drawings (views, sections, dimensions) and 2D import |
| Q5 | Inspection (CMM): planning, probe paths, deviation reports |

The breakdown is proposed in [[docsPRODUCT_ROADMAP|`docs/PRODUCT_ROADMAP.md`]]. Nothing built in
Phases 1 to 3 should need to be thrown away or redesigned for Phase 4.

##### Building

Windows with Visual Studio Build Tools 2022 (MSVC, with CMake, Ninja and clang-cl). The script
loads the compiler environment itself:

```powershell
./tools/build.ps1                    # configure, build and run the tests
./tools/build.ps1 -Preset clang-cl   # the second compiler
./tools/build.ps1 -Bench -Format     # also the benchmark harness and the format check
```

The first configure downloads GoogleTest, so it needs network access. See
[[docsENVIRONMENT|`docs/ENVIRONMENT.md`]] for the toolchain.

The page of the web viewer is built separately, with Node.js. The steps are in
[[RUNBOOK|`docs/RUNBOOK.md`]].

##### Trying it

After a build, on one of the generated test models:

```powershell
./build/default/apps/fg.exe inspect tests/data/step/bracket.stp   # the report, as text
./build/default/apps/fg.exe view tests/data/step/bracket.stp      # writes out/view/bracket.stp.html
./build/default/apps/fg.exe probe tests/data/step/bracket.stp 10 5 3   # distance, side, face, bound
```

A part written directly as a field, with a hole declared as a feature:

```powershell
$shape = "tests/data/shape/block_with_hole_feature.shape.json"
./build/default/apps/fg.exe features $shape                       # each feature and its state
./build/default/apps/fg.exe features $shape --set hole_diameter=35   # the hole now breaks out
./build/default/apps/fg.exe probe $shape 0 0 0 --set hole_diameter=20
```

Open the written page in a browser. `fg view` takes several files at once and then also writes an
index page. `fg inspect` ends with exit code 0 when the model was read, 2 when it was read and has
errors, and 1 when it could not be read at all.

The code of a part, and the equation of its field:

```powershell
./build/default/apps/fg.exe fingerprint tests/data/step/bracket.stp --equation
```

The web viewer: build its page as [[RUNBOOK|`docs/RUNBOOK.md`]] says, double-click
`start_viewer.bat`, and drop a STEP file on the page that opens.

##### Repository layout

| Path | Contents |
|---|---|
| `include/fieldgeom/`, `src/` | the C++20 library: core types, B-rep data model and checks, importers, STEP reader, inspection report, face-set fields, field graph and shape file, feature layer, evaluator, STL reader, surface meshing, ray casting, the GPU backend, engine API |
| `apps/fg/` | the `fg` command-line tool and the page that `fg view` writes |
| `apps/service/` | `fg_service`: the engine behind a local web interface, with jobs, probes and comparisons |
| `apps/web/` | the page of the web viewer (TypeScript, React, three.js) and its test in a real browser |
| `start_viewer.bat` | starts the web viewer |
| `tests/` | unit tests; generated STEP test files in `tests/data/step/`, example shape files in `tests/data/shape/` |
| `python/` | the Python package: simulations of a tool against a part and its fixture |
| `bench/` | benchmark harness, and the trial of freeform faces on the GPU |
| `speedtest/` | the speed test for your own GPU |
| `tools/` | build script and helper scripts, including the STEP test-file generator |
| `docs/` | architecture, specifications, reports, decisions, open questions, task list |
| `docs/interactives/` | the interactive pages shown above (explainers, step 2, test results), and their pictures |
| `research/references/` | the list of the papers the design draws on, each with a link to where it can be read; the PDF files themselves are not in the repository |

##### Documents

- [[docsARCHITECTURE|`docs/ARCHITECTURE.md`]]: how the engine is built
- `docs/specs/` (`docs/specs`): specifications and pass criteria per plan item
- `docs/reports/` (`docs/reports`): what each finished plan item measured, starting with P1
- [[RUNBOOK|`docs/RUNBOOK.md`]]: how to start the web viewer, and what to try in it
- [[docsTASKS|`docs/TASKS.md`]]: current status
- [[docsCOST_PLAN|`docs/COST_PLAN.md`]]: the current order of Phase 1
- [[docsDECISIONS|`docs/DECISIONS.md`]] and [[docsOPEN_QUESTIONS|`docs/OPEN_QUESTIONS.md`]]
<!-- context:end -->

## Connections
- [[All phases (P0 to P6, C1 to C4, M4 to M7, Q1 to Q5)]] - `references` [EXTRACTED]
- [[Building on Windows with toolsbuild.ps1]] - `references` [EXTRACTED]
- [[Design principles]] - `references` [EXTRACTED]
- [[FORMULA_12]] - `references` [EXTRACTED]
- [[FREEFORM_1]] - `references` [EXTRACTED]
- [[Phase 1 build plan in the current order (steps 1 to 4, Gate S1)]] - `references` [EXTRACTED]
- [[RACE]] - `references` [EXTRACTED]
- [[Repository layout]] - `references` [EXTRACTED]
- [[SIMULATE]] - `references` [EXTRACTED]
- [[STEP3]] - `references` [EXTRACTED]
- [[STEP5]] - `references` [EXTRACTED]
- [[Status early development; P1 and fg are done; the engine does not produce a field yet]] - `references` [EXTRACTED]
- [[Step 1 done fg inspect, fg view and the engine API]] - `references` [EXTRACTED]
- [[Trying it fg inspect and fg view on a generated test model; exit codes 0, 2 and 1]] - `references` [EXTRACTED]
- [[Where the imported solid goes next the face-set leaf and its BVH (not built yet)]] - `references` [EXTRACTED]
- [[Why fields, and why on the GPU seven interactives (modelled, not measured)]] - `references` [EXTRACTED]
- [[docsARCHITECTURE]] - `references` [EXTRACTED]
- [[docsCOST_PLAN]] - `references` [EXTRACTED]
- [[docsDECISIONS]] - `references` [EXTRACTED]
- [[docsENVIRONMENT]] - `references` [EXTRACTED]
- [[docsOPEN_QUESTIONS]] - `references` [EXTRACTED]
- [[docsPRODUCT_ROADMAP]] - `references` [EXTRACTED]
- [[docsTASKS]] - `references` [EXTRACTED]
- [[fieldgeom a GPU-native, field-based geometry engine, and in the long run a CADCAM product]] - `references` [EXTRACTED]
- [[reportsP1]] - `references` [EXTRACTED]
- [[reportsP2]] - `references` [EXTRACTED]
- [[reportsSTEP4]] - `references` [EXTRACTED]
- [[speedtestREADME]] - `references` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Community_133