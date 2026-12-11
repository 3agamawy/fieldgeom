# fieldgeom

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
surfaces of revolution and extrusion) are [read too](docs/reports/FREEFORM.md). So are solids that
touch themselves along an edge, and coil springs whose turns overlap, which count as one body.
`fg simulate` and a Python package [run many toolpaths](docs/reports/SIMULATE.md) against a part and
its fixture. `fg fingerprint` writes a part's field as an
[equation and a short code](docs/reports/FINGERPRINT.md) that stay the same when the part is moved
or turned.

**The web viewer** runs on your own computer: drop a STEP file on the page, turn the solid, click
it for the distance and its error bound, cut it open, and lay an STL scan of the same part over it.
It is built and its marks are measured ([report](docs/reports/P4.md)). The owner's own check is
still to come. [More below](#the-web-viewer).

**Freeform faces on the GPU** are built since 9 December 2026: near such a face the GPU gives the
whole answer itself. On the middle one of 11 public parts it gave 158 times as many answers a
second as 8 processor threads, and none of 600,000 checked answers was wrong
([marks and results](docs/specs/FREEFORM_GPU.md)). A solid whose surface passes through itself
still goes to the processor.

**Hardening on real files (P6)** ran on 9 and 10 December 2026 ([report](docs/reports/P6.md)): five
of its seven items are done, one is half done and one was stopped without a fix
([what is open](docs/OPEN_QUESTIONS.md), A11). Next come items #1 to #7 of the roadmap, and then
the review of Phase 1 (Gate 1).

**Where it is going:** [what is new here and how it compares](#where-fieldgeom-sits), and the
[engineering roadmap](docs/ROADMAP.md) of 22 planned items, summarised
[below](#engineering-roadmap-22-planned-items).

**Speed:** [measured against Open CASCADE and CadQuery](docs/reports/RACE.md). To compare your own
GPU with ours, run the [speed test](speedtest/README.md). It needs only Windows and an NVIDIA driver.
On an RTX 5070 the GPU's part of a simulation ran 4.7 times as fast as on the GTX 1080 this is
developed on, with the same answers. The whole job ran 4.1 times as fast, with that computer's
processor slowed to about the speed of ours
([both runs](docs/reports/FORMULA.md#both-methods-2026-12-08)).

## Where fieldgeom sits

Two kinds of geometry kernel are in use today, and each lacks what the other has.

- **Implicit field engines** evaluate one function everywhere. That is fast on a GPU, and a Boolean
  is one `min` or `max` that cannot fail. But the function is an anonymous number. It does not say
  which CAD face a point belongs to, and away from the surface it need not be the true distance,
  with nothing in the answer to say so.
- **Classical B-rep kernels** keep exact faces, edges and tolerances, which is what GD&T,
  inspection and CAM refer to. But they walk a graph of pointers on the processor, their Booleans
  rebuild that graph and can fail, and the picture is a separate copy in triangles.

fieldgeom is built to close that split: a field engine whose every answer names the face it came
from and says how far it can be trusted.

Two labels are used from here on, and they are never mixed. **Implemented & Measured** means built,
with a test or a benchmark that was run and a report that holds the numbers. **Planned / Roadmap
(Modelled, not yet measured)** means not built: a figure there is arithmetic or an estimate. Item
numbers such as #8 are those of the [engineering roadmap](docs/ROADMAP.md).

### What is new: four points

**1. A field that says what it knows: certified distances apart from lower bounds.** In a field
built from `min` and `max` the surface is exact, but the value away from it need not be the
distance. Outside the opening of a cut, for example above a drilled hole, `max(A, -B)` is only a
lower bound. A picture does not show that. A tool offset, a clearance or a measured deviation is
wrong by it. In fieldgeom the status (certified, bound-only or unknown) is part of every answer,
with an error bound, on the processor and on the GPU.

- *Implemented & Measured:* the float64 reference encloses every value in outward-rounded
  intervals, and its largest error bound on the test models is 1.87e-12 mm. On the GPU the largest
  stated error on five public parts is 0.00065 mm, and 0 of 2,000,000 checked points are wrong
  ([step 4](docs/reports/STEP4.md)). A bound becomes a certified distance only through a witness
  check ([architecture](docs/ARCHITECTURE.md), section 6.2). For parts designed here the distance
  is exact at all 6,000 test points of four designs, where the plain formula was exact at 4,412 to
  5,938 ([designs](docs/reports/DESIGNS.md)).
- *Planned / Roadmap (Modelled, not yet measured):* rounding with a chosen direction on the GPU
  itself (#3), interval gradients (#18), the exact distance through every Boolean cut, offsets
  included (#19), and scan read-outs split by status (#9).

**2. The face survives the field.** Turning a B-rep into a function `f(x, y, z) = 0` normally
dissolves its faces into anonymous points. With them go GD&T datums, scan coverage per face, and
the answer to which move gouged which face. In fieldgeom every answer carries a `Face ID`
(`PatchId` in the code): the node, the face of the STEP file and the assembly occurrence.

- *Implemented & Measured:* the face named is the nearest one at between 2,480 and 100,000 points
  per test model, and 37,391 occurrences are right in each assembly file (step 2, criterion 12,
  [report](docs/reports/P2.md)). Features name their faces by role, and a name survives the feature
  being rebuilt.
- *Planned / Roadmap (Modelled, not yet measured):* one provenance record,
  `(surface_role, op_id, parent_a, parent_b)`, that also covers the swept cuts of Phase 2, the
  zones of a tool assembly (`CUTTING_FLUTE`, `NON_CENTER_CORE`, `NECK_RELIEF`, `SHANK`,
  `HOLDER_TAPER`) and the blends of M7 (#1). Matching faces between two exports of one part is not
  built.

**3. STEP goes straight into the field, with no voxels and no triangles in between.** A STEP file
is usually tessellated first, which adds chord error, or sampled onto a grid of distances, which
loses sharp edges below the grid and fills the GPU's memory. fieldgeom evaluates the faces as the
file states them: planes, cylinders, cones, spheres and tori inside their trimmed boundaries, and
freeform faces as Bezier patches. The GPU's bricks hold lists of that geometry, not sampled
distances.

- *Implemented & Measured:* 1,595 public STEP files load and none fails. At 3,442,897 points no
  side disagrees with an independent ray count. Against brute force no distance lies outside its
  bound, at 2,664,000 points on the reference and 2,225,415 on the GPU's bricks
  ([P6](docs/reports/P6.md)). Against Open CASCADE, 19 of 26,956,671 points disagree, each an
  error of Open CASCADE's ([step 2](docs/reports/P2.md)). Limits today: 23 kinds of entity are not
  supported and are reported, and a solid whose surface passes through itself, or one that does
  not fit the GPU's memory, is answered by the processor in whole or in part.
- *Planned / Roadmap (Modelled, not yet measured):* a guard for float32 far from the origin, with a
  test at +2,000 mm (#2), and canonical primitives without seams (#4).

**4. One kernel of equations for viewing, editing, measuring and checking.** The usual split is an
exact kernel on the processor and a throwaway triangle mesh for the screen. Here the same certified
equations and `Face ID`s are meant to drive the live view, parameter edits such as dragging a hole
until it breaks through the edge of a plate, cuts, the comparison of a scan with its CAD model, DFM
checks and the verification of CAM programs on the shop floor. With a deterministic shape file
under Python authoring, the engine can also referee designs written by programs and AI agents: it
returns bounds on clearance, wall thickness and tolerances, not geometry that nobody checked.

- *Implemented & Measured:* one engine answers the command line, Python and the web viewer. A click
  in the viewer is a ray through the field, and the worst of 2,000 lands 3.3e-8 mm off
  ([P4](docs/reports/P4.md)). A step of 0.1 mm in an STL scan shows as 0.1 mm, within 0.001 mm. A
  parameter edit is a command, after which the engine works out what became of every feature, for
  example a hole that now breaks out. From Python, 837 versions of a design a second are simulated
  against a fixture, with 100 tool motions each, on a simple block, and 209 on a milled test part
  ([simulations](docs/reports/SIMULATE.md)). The same shape always gives the same bytes in its
  file.
- *Not there yet:* the picture is still a triangle mesh, which the engine draws from the field and
  checks against it. It is the slow side: 839 ms, against 11 ms for Open CASCADE
  ([race](docs/reports/RACE.md)).
- *Planned / Roadmap (Modelled, not yet measured):* a live surface without a mesh, with edits by
  dragging (#8), inspection and DFM queries (#9 to #11), calibrated tools and certified G-code
  (#13, #14), and authoring in Python (#20).

### Implemented & Measured, in one table

| What | Measured | Conditions | Report |
|---|---|---|---|
| Error bound of the float64 reference | 1.87e-12 mm at most | the test models | [P2](docs/reports/P2.md) |
| Error stated on the GPU | 0.00065 mm at most, 0 of 2,000,000 checked points wrong | five public parts, GTX 1080 | [step 4](docs/reports/STEP4.md) |
| Inside or outside, against an independent ray count | 0 disagreements | 1,588 public STEP files at step 2, then 3,442,897 points on 1,595 files in P6 | [P2](docs/reports/P2.md), [P6](docs/reports/P6.md) |
| Inside or outside, against Open CASCADE 7.9.3 | 19 disagreements in 26,956,671 points, each an error of Open CASCADE's | 1,490 files of the BenchCAD edit set | [P2](docs/reports/P2.md) |
| Distances against brute force | 0 outside their bound | 2,664,000 points on the reference and 2,225,415 on the bricks, 1,493 files | [P6](docs/reports/P6.md) |
| A part made ready, and 10,000 distances | 27 ms on the GPU, from STEP. Open CASCADE 7.9: 3,420 ms | average of 8 designs, i7-8700K and GTX 1080. Open CASCADE was called from Python over 8 processes, and it is not made for many single distances | [race](docs/reports/RACE.md) |
| The picture of the same parts | 839 ms. Open CASCADE: 11 ms | the same run. The picture is fieldgeom's weak side | [race](docs/reports/RACE.md) |
| Answers near freeform faces, GPU against 8 threads | 158 times as many a second, 0 of 600,000 checked wrong | the middle one of 11 public parts | [marks and results](docs/specs/FREEFORM_GPU.md) |
| Tests | 504 of 504 with MSVC and with clang-cl | after item 6 of P6 | [P6](docs/reports/P6.md) |

### Next to other systems

| System | Kind | Strong at | What it leaves open for measuring and CAM, as far as we know |
|---|---|---|---|
| Open CASCADE, Parasolid | classical B-rep kernels | exact STEP topology and tolerances, with the face identity that GD&T and CAM refer to | queries on one or a few processor cores, Booleans that can fail, a separate tessellation for the display |
| libfive, MPR, Fidget (Keeter) | implicit compilers | fast interval evaluation with pruned tapes: SIMD and a JIT on the processor, or the GPU | one anonymous function `f(x, y, z)`: no STEP reader, no face on an answer, nothing that tells an exact distance from a lower bound |
| nTop | commercial implicit engineering | implicit modelling for many design variants: Booleans, fillets and large changes of parameters without repair. Its [platform page](https://www.ntop.com/platform/) lists STEP and Parasolid among its exports, besides STL, 3MF and meshes | that page names no bound on a query and no identity of imported CAD faces. Not examined further |
| omega-core and unit gradient fields (Gradient Control Laboratories) | geometry as code, differentiable fields | programmatic authoring, differential geometry on fields, applications built on surface fields (LOOP, VEER). Its README names a certified interval evaluator | made for synthesis, differentiability and authoring by AI. Its README names no STEP or B-rep import and no face identity |
| NeRF, 2D Gaussian splatting, neural SDFs | learned fields | rendering in real time on a GPU | statistical fits: no certified tolerance, edges blurred, no faces |
| **fieldgeom, Implemented & Measured** | a field engine with identity and bounds | batches on the GPU with a stated bound and a status on every answer, STEP read without baking, a face on every answer, one kernel for probing, cuts, scan maps and simulations | the picture is a mesh and slow, nothing is cut yet, and the largest parts do not fit the GPU's memory in one piece |
| **fieldgeom, Planned / Roadmap** | | a live view without a mesh, provenance for cuts and tool zones, inspection and DFM queries, calibrated tools, certified G-code | not built: [the roadmap](docs/ROADMAP.md) |

Only Open CASCADE was run here: in tests, and in the speed comparison above. The other rows are our
reading of public material, not a review. For libfive and nTop the review that the brief asks for
before any claim of a difference is still owed ([open questions](docs/OPEN_QUESTIONS.md), D3). What
was checked, and when, is in [docs/REFERENCES.md](docs/REFERENCES.md).

### Credit and scope

The building blocks are prior art, and fieldgeom claims none of them:

- interval evaluation of implicit surfaces, ray casting with intervals and the non-degeneracy test:
  Snyder 1992 and Duff 1992;
- pruning an expression by intervals over space: Keeter 2020;
- the algebra of ray spans through CSG: Roth 1982 and BRL-CAD;
- programmatic and relational engineering fields: Courter and Gradient Control Laboratories.

What is fieldgeom's own is their combination, and what it is combined for: a status on every answer
that tells a certified distance from a lower bound, so that the field can be used to measure
(built); the faces of the STEP file carried through the field (built), and on to cuts and tool
zones (planned); STEP evaluated without baking (built); and tools calibrated on the shop floor,
with G-code checked against them before the machine runs (planned). Every source, with what is
adopted from it and where fieldgeom differs, is in [docs/REFERENCES.md](docs/REFERENCES.md).

## Why fields, and why on the GPU

Seven interactives explain the idea. Click a picture to open the live version. They show the
planned design with simple shapes, not fieldgeom's code, and every timing in them is modelled from
published peak specifications, not measured. Step 4 of the plan below is the speed check that will
measure them.

### 1. B-rep against field, in 2D

[![A plate with a hole as a B-rep and as a distance field, in 2D](docs/interactives/img/plate-2d.png)](https://3agamawy.github.io/fieldgeom/interactives/#plate-2d)

A B-rep kernel such as Parasolid or Open CASCADE holds the plate as a graph of faces, edges and
vertices. Slide the hole across the plate's edge and that graph has to be cut and sewn again. As a
field the same plate is one function, `max(box, -hole)`, and moving the hole changes one number.

### 2. The same plate in 3D

[![The plate in 3D: faces and edges on the left, shells of the field on the right](docs/interactives/img/plate-3d.png)](https://3agamawy.github.io/fieldgeom/interactives/#plate-3d)

The field fills all of space. Each shell is the set of points at one distance from the part, and
the probe sphere touches the part exactly at its closest point.

### 3. CPU against GPU

[![A 6-core CPU and a GTX 1080 rendering the same field](docs/interactives/img/cpu-gpu.png)](https://3agamawy.github.io/fieldgeom/interactives/#cpu-gpu)

An i7-8700K and a GTX 1080 render the same field. Large jobs in single precision belong on the
GPU. Small jobs and double precision favour the CPU. Modelled, not measured.

### 4. GPU against a more powerful GPU

[![A GTX 1080 and an RTX 5090 rendering the same field](docs/interactives/img/two-chip-race.png)](https://3agamawy.github.io/fieldgeom/interactives/#two-chips)

The same race between any two chips, from the GTX 1080 of 2016 to an RTX 5090 and an H200. A
bigger GPU needs a bigger batch of points before its advantage shows. Modelled, not measured.
[All five chips on one chart](https://3agamawy.github.io/fieldgeom/interactives/#generations).

### 5. Why a GPU cannot shorten B-rep Booleans

[![Drilling holes into a plate with a B-rep kernel, timed three ways](docs/interactives/img/brep-pipeline.png)](https://3agamawy.github.io/fieldgeom/interactives/#brep-race)

A B-rep kernel drills the holes one after another. Each hole cuts the result of the one before, so
the Booleans form a chain that cannot be spread over many processors. Tessellating and drawing can
be, which is why the usual split keeps the kernel on the CPU and gives the GPU only the triangles.
Pushing the kernel itself onto the GPU does not help in this model: every hole still waits for the
one before, and each small step pays for launching GPU work and copying its data across.
Illustrative model, not measured.

### 6. How a field avoids that chain

[![A B-rep kernel on the CPU and a field on the GPU doing the same job on a plate with holes](docs/interactives/img/brep-vs-field.png)](https://3agamawy.github.io/fieldgeom/interactives/#head-to-head)

In a field each hole is one more `max()`, and there is no topology to rebuild. The interactive runs
four jobs both ways. In its model, building or editing the plate is about even at twelve holes and
tips towards the field as holes are added. Measuring a million scan points is far faster as a
field on the GPU. Redrawing an unchanged part is faster from the B-rep's cached triangles, which
is the case fieldgeom's brick cache and meshing are planned for. Illustrative model, not measured.

### 7. Why fields through the whole stack

[![A translated CAD, CAM and inspection stack beside one where every stage asks the same field](docs/interactives/img/whole-stack.png)](https://3agamawy.github.io/fieldgeom/interactives/#stack)

Today a design is translated at every stage: tessellated for display, exported as a mesh to CAM,
exported again for inspection. Each copy adds error and loses the identity of the faces. With a
field, every stage asks the same function, so there is one copy of the geometry and nothing to
translate. That is why fieldgeom uses fields from design to inspection. The values shown are
typical examples, not measurements.

All fourteen interactives, with their explanations, are on one page:
[fieldgeom explained](https://3agamawy.github.io/fieldgeom/interactives/). The last three show
what step 2 built and what its tests measured.

## Step 1, done: reading and viewing STEP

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

Measured in December 2026, with details in [`docs/reports/P1.md`](docs/reports/P1.md): 184 tests
pass with MSVC and with clang-cl. The reader loads 37 public sample files (NIST and STEPcode test
files, which are not part of this repository) with 0 errors and 2,606 warnings: 42 solids, all
closed, 7,987 faces and 19,265 edges, the slowest file in 0.12 s. One of the files holds only
tessellated geometry, which is reported and not converted. 18.5% of the faces are not exact yet,
because they lie on a B-spline surface or have a B-spline edge.

### Where the imported solid goes next: the face-set leaf and its BVH

Step 1 reads a solid as exact faces. Step 2 turns that solid into one building block of the field,
the face-set leaf, and searches its faces through a bounding volume hierarchy (BVH). The two
interactives show that design. Both were built in step 2.

[![A probe point measured against the five faces of a plate with a hole](docs/interactives/img/face-set.png)](https://3agamawy.github.io/fieldgeom/interactives/#face-set)

**The face-set leaf.** To answer one query the leaf measures the distance to every face, keeps the
closest, and reads inside or outside from the normal at the closest point. The answer names the
face it came from.

[![Nested boxes around the faces, with the boxes a query skips](docs/interactives/img/bvh.png)](https://3agamawy.github.io/fieldgeom/interactives/#bvh)

**The BVH.** The faces are grouped into nested boxes. A query skips every box that is farther away
than the closest face found so far, so it measures a handful of faces and still returns exactly
the same answer.

## Step 2, done: files and shapes as fields

[![Step 2 in four tabs: a slice through an imported part with its nearest face, the shape file, the feature layer, and curved edges](docs/interactives/img/step2.png)](https://3agamawy.github.io/fieldgeom/interactives/#step2)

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

Measured, with details in [`docs/reports/P2.md`](docs/reports/P2.md):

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

## The web viewer

Built on 8 December 2026. What it must do, with its pass marks, is in
[`docs/specs/P4.md`](docs/specs/P4.md), and what was measured against each mark is in
[`docs/reports/P4.md`](docs/reports/P4.md). The owner's own check on real files is still to come.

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
- **Show and hide.** Every part and every face has a switch in the tree, and a face or a part can
  be hidden from the picture with a click. This changes the picture only: distances still count
  what is hidden.

Parts with freeform faces are answered on the GPU as well since 9 December 2026
([marks and results](docs/specs/FREEFORM_GPU.md)). The page says how many points the GPU answered
and how many went to the processor. A solid whose surface passes through itself, and what does not
fit the GPU's memory, still go to the processor and are slow.

The picture is a triangle mesh today, and it is the slowest thing the viewer does. Replacing it by
a live surface without a mesh is item #8 of the [engineering roadmap](docs/ROADMAP.md): planned,
not built.

To start it, build the engine and the page as [`docs/RUNBOOK.md`](docs/RUNBOOK.md) says, then
double-click `start_viewer.bat`.

## Design principles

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
- **Measured and planned are kept apart.** A number in these documents comes from a test or a
  benchmark that was run, and names its report. What is only planned is labelled as planned.

## Phase 1 build plan (current order)

Phase 1 delivers this: load a STEP model, convert it to the engine's distance-field
representation, and see, probe and check the result. To show real results early and allow a stop
at each step, it is being built in this order (details in
[`docs/COST_PLAN.md`](docs/COST_PLAN.md)):

| Step | What it delivers | Status |
|---|---|---|
| **1. Finish P1, with a first view** | `fg inspect` reports a STEP file's units, parts and assembly tree, faces and edges by kind, whether each solid is a valid closed shell, its real tolerance, and everything unsupported. `fg view model.step` writes a self-contained HTML page with a 3D outline of the model's edges beside that report | done |
| **Gate S1** | Hard stop. The views and sample files are checked before step 2 starts | passed |
| **2. P2 (slimmed), with slices** | `fg probe` gives distance, inside/outside, face and instance id, and error bound at any point. The view gains slices through the field. Added to it: the shape file, the feature layer and edges on B-spline curves | done ([report](docs/reports/P2.md)) |
| **3. Finish the view** | Legend, layout, and speed on the largest file. Added to it: a shaded 3D surface for shape files, traced from the field and checked against it, that a slice cuts open | done ([report](docs/reports/STEP3.md)) |
| **4. GPU speed check** | GPU against CPU at equal error bound on an imported part's field | done ([report](docs/reports/STEP4.md)) |
| **5. The engine on the GPU** | Whole scenes, designs by their formula, simulations of a tool against part and fixture from Python, freeform faces | done ([GPU](docs/reports/STEP5.md), [formula](docs/reports/FORMULA.md), [designed parts exact](docs/reports/DESIGNS.md), [simulations](docs/reports/SIMULATE.md), [freeform faces](docs/reports/FREEFORM.md)) |
| **P4. The web viewer** | Open a STEP file in the browser, see it as a solid, probe it with a click, cut it open, compare an STL scan with it | built, marks measured ([report](docs/reports/P4.md), [what it must do](docs/specs/P4.md), [how to start it](docs/RUNBOOK.md)). The owner's own check is still to come |
| **Freeform faces on the GPU** | Near a freeform face the GPU gives the whole answer itself (distance, nearest face, side) and no longer asks the processor | done ([marks and results](docs/specs/FREEFORM_GPU.md)). Solids whose surface passes through itself stay on the processor |
| **P6. Hardening on real files** | Every public file with today's engine, larger assemblies, memory for large parts, the viewer's loose ends | run on 9 and 10 December 2026 ([report](docs/reports/P6.md)). Two of seven items are open ([questions](docs/OPEN_QUESTIONS.md), A11) |

Next: the open points of P6, then items #1 to #7 of the
[engineering roadmap](#engineering-roadmap-22-planned-items), which the owner placed before the
gate on 10 December 2026, and then the review of Phase 1 (Gate 1).

## All phases

### Phase 1: STEP in, distance-field engine, see it

| Item | Content | Status |
|---|---|---|
| P0 | Repository, build, test runner, benchmark harness | done |
| P1 | STEP reader: ISO 10303-21 parsing; AP203, AP214 and AP242 geometry and topology; units; assemblies; topology validation and measured tolerance | done ([report](docs/reports/P1.md)) |
| P2 | B-rep to field: the CPU float64 reference with error bounds | done in its slimmed form, as step 2 ([report](docs/reports/P2.md)) |
| P3 | GPU evaluation: face hierarchy with lower-bound culling, brick cache, GPU matching the CPU within the bound | done ([report](docs/reports/STEP5.md)) |
| P4 | Upload and viewer, the first client of the engine API: face and instance tree, 3D view, sections coloured by distance, click-to-probe, error-bound heat map | built, marks measured ([report](docs/reports/P4.md), [what it must do](docs/specs/P4.md), [runbook](docs/RUNBOOK.md)). The owner's own check is still to come |
| P5 | Freeform faces: trimmed B-spline surfaces with certified bounds; surfaces of revolution and extrusion | done, on the processor ([report](docs/reports/FREEFORM.md)) and on the GPU ([marks and results](docs/specs/FREEFORM_GPU.md)) |
| P6 | Hardening on real files and larger assemblies | run ([report](docs/reports/P6.md)): five of seven items done, one half done, one stopped ([questions](docs/OPEN_QUESTIONS.md), A11) |
| Roadmap #1 to #7 | Contracts and housekeeping, before the gate by the owner's decision of 10 December 2026 ([roadmap](docs/ROADMAP.md)) | planned, next |
| Gate 1 | Review of Phase 1 | after #1 to #7 |

### Phase 2: cuts (after Phase 1 is approved)

| Item | Content |
|---|---|
| C1 | Cusp test and the tool-sweep tests |
| C2 | Guaranteed interval culling for tool sweeps, with a workload of 500,000 cutter locations |
| C3 | Cut playback for 3-axis and 3+2: tools, stock, toolpaths, G-code reading, deviation and gouge display |
| C4 | Simple toolpath generators: raster finishing and Z-level roughing |
| Gate G1 | Thesis check: the GPU against an optimized CPU reference at equal error |

### Phase 3: deeper engine

| Item | Content |
|---|---|
| M4 | Continuous 5-axis swept volumes |
| M5 | Curve tracing as field intersection, and 3D constant engagement |
| M6 | Accessibility and sequencing |
| M7 | CAD modelling layer: parametric editing, sketches, blends, shells, patterns, mass properties, meshing |

### Phase 4: the CAD/CAM product (planned only, built last)

| Item | Content |
|---|---|
| Q1 | CAD application: sketcher, feature tree, parametric editing, assemblies |
| Q2 | CAM application: setups, stock, tool library, operations, simulation, machine models and collision |
| Q3 | Post-processors and G-code output, with simulation of the emitted program |
| Q4 | Drawings (views, sections, dimensions) and 2D import |
| Q5 | Inspection (CMM): planning, probe paths, deviation reports |

The breakdown is proposed in [`docs/PRODUCT_ROADMAP.md`](docs/PRODUCT_ROADMAP.md). Nothing built in
Phases 1 to 3 should need to be thrown away or redesigned for Phase 4.

## Engineering roadmap: 22 planned items

Everything in this section is **Planned / Roadmap (Modelled, not yet measured)**. None of it is
started, and each item gets its pass marks confirmed before it starts. The items sit beside the
plan items above (P, C, M and Q) and say which of them they prepare. The full text, with what is
already built and measured for each item, is in [`docs/ROADMAP.md`](docs/ROADMAP.md).

| Phase | Items |
|---|---|
| **1. Foundations, contracts, repository** (before Gate 1, by the owner's decision of 10 December 2026) | **#1** one provenance record for `Face ID`s, with roles reserved for cuts, blends and tool zones. **#2** a guard for float32 in local frames, tested at +2,000 mm. **#3** directed rounding on the GPU behind a portable trait, and Linux CI. **#4** canonical primitives without seams. **#5** `.shape.json` frozen as a versioned wire format. **#6** certification of the field kept apart from process data and motion. **#7** onboarding: an example with Python, a licence, a script that fetches the public test files |
| **1.5. Live surface, inspection, DFM** (new, between Gate 1 and Phase 2) | **#8** a live surface without a display mesh: direct evaluation (Plan A) measured against a cache of surface witnesses (Plan B). **#9** scan read-outs split by status, and scan coverage per face. **#10** curvature on the winning leaf, and crease checks by `Face ID`. **#11** clearance, wall thickness, corner radius and reach as queries. **#12** sharp edges in export meshes from `Face ID`s |
| **2. CAM for the shop floor** (with C1 to C4) | **#13** a tool twin from the vendor's STEP, spun to `(r, z)`, joined with a presetter's measurement. **#14** G-code certified before cycle start. **#15** cutter offsets for general cutters. **#16** volume, mass and removed stock as integrals with bounds. **#17** tools that do not spin, and cutting force per flute |
| **3. Deeper engine** (before M5 and M7) | **#18** interval gradients that prove a surface free of pinches. **#19** the exact distance through every Boolean cut. **#20** a Python layer that writes shapes |
| **4. Product** (with Q1 to Q5) | **#21** derivatives by parameter, for fitting a model to a scan. **#22** meshes with a certified tolerance, and selective STEP export |

Two items go beyond the current brief, which lists STEP export and cutting-force physics as not
planned: #22 and the second half of #17. They are on the roadmap as given and are asked back before
anything starts ([open questions](docs/OPEN_QUESTIONS.md), C8).

What is ruled out, so that later work does not bring it back, is recorded in
[`docs/DECISIONS.md`](docs/DECISIONS.md), X1 to X8: warping depth images for the live view,
subtracting a raw fluted tool from the stock, sphere tracing made safe by a gradient at one point,
Hessians through the whole tree on the GPU, third derivatives of the field, hole checks by
integrating curvature, voxel integrals with a smoothed step, and neural weights in the kernel.

## Building

Windows with Visual Studio Build Tools 2022 (MSVC, with CMake, Ninja and clang-cl). The script
loads the compiler environment itself:

```powershell
./tools/build.ps1                    # configure, build and run the tests
./tools/build.ps1 -Preset clang-cl   # the second compiler
./tools/build.ps1 -Bench -Format     # also the benchmark harness and the format check
```

The first configure downloads GoogleTest, so it needs network access. See
[`docs/ENVIRONMENT.md`](docs/ENVIRONMENT.md) for the toolchain.

The page of the web viewer is built separately, with Node.js. The steps are in
[`docs/RUNBOOK.md`](docs/RUNBOOK.md).

## Trying it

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

The web viewer: build its page as [`docs/RUNBOOK.md`](docs/RUNBOOK.md) says, double-click
`start_viewer.bat`, and drop a STEP file on the page that opens.

## Repository layout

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

## Documents

- [`docs/PROJECT_BRIEF.md`](docs/PROJECT_BRIEF.md): the brief, with its addendum of 10 December
  2026 on positioning and the roadmap
- [`docs/ROADMAP.md`](docs/ROADMAP.md): the 22 planned engineering items, each with what is built
  and measured today
- [`docs/PRODUCT_ROADMAP.md`](docs/PRODUCT_ROADMAP.md): the breakdown of Phase 4
- [`docs/REFERENCES.md`](docs/REFERENCES.md): prior art, what is adopted from each source and where
  fieldgeom differs
- [`docs/ARCHITECTURE.md`](docs/ARCHITECTURE.md): how the engine is built
- [`docs/specs/`](docs/specs/): specifications and pass criteria per plan item
- [`docs/reports/`](docs/reports/): what each finished plan item measured, starting with P1
- [`docs/RUNBOOK.md`](docs/RUNBOOK.md): how to start the web viewer, and what to try in it
- [`docs/TASKS.md`](docs/TASKS.md): current status
- [`docs/COST_PLAN.md`](docs/COST_PLAN.md): the current order of Phase 1
- [`docs/DECISIONS.md`](docs/DECISIONS.md) and [`docs/OPEN_QUESTIONS.md`](docs/OPEN_QUESTIONS.md)
