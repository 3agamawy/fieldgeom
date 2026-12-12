---
source_file: "README.md"
type: "document"
community: "Community 84"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Community_84
---

# README.md

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [README.md](vscode://file/C:/Users/3agamawy/fieldgeom/README.md) · 624 lines

Recent commits:

- 2026-12-11 · `936a3bb5d` · Documents: the report of the first milestone of Phase 2, the specs of the next two, and the owner's answers
- 2026-12-11 · `7df99710b` · Documents: the report of Phase 1.5, and the steps added to the plan on 2026-12-11
- 2026-12-11 · `0749edafe` · Linux: the build runs on GitHub and passes, with the engine's own length of (x, y)
- 2026-12-11 · `02f3c4630` · README: drop the step 1, step 2 and web viewer sections
- 2026-12-11 · `1777200ea` · Phase 1 up to Gate 1: steps 1 to 7, shapes in Python, viewer sizes, five planned steps
- 2026-12-10 · `98917dd85` · docs: STEP export and cutting force planned, first part of the Python layer moved to Phase 1
- 2026-12-10 · `f8f420666` · docs: one roadmap of phases and steps, new sources in the one list
- 2026-12-10 · `af03dae94` · docs: engineering roadmap of 22 items, where fieldgeom sits, references
- 2026-12-08 · `b870099db` · README: the web viewer, the fingerprint, freeform faces on the GPU, the RTX 5070 run
- 2026-12-08 · `063fe9524` · README: touching and overlapping solids, simulations, Python. A7 kept as a question for P6
- and 12 earlier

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
surfaces of revolution and extrusion) are [[FREEFORM_2|read too]]. So are solids that
touch themselves along an edge, and coil springs whose turns overlap, which count as one body.
`fg simulate` and a Python package [[SIMULATE|run many toolpaths]] against a part and
its fixture. `fg fingerprint` writes a part's field as an
[[FINGERPRINT_4|equation and a short code]] that stay the same when the part is moved
or turned.

**The web viewer** runs on your own computer: drop a STEP file on the page, turn the solid, click
it for the distance and its error bound, cut it open, and lay an STL scan of the same part over it.
It is built and its marks are measured ([[reportsP4|report]]). The owner's own check is
still to come. [[RUNBOOK|How to start it and what to try]].

**Freeform faces on the GPU** are built since 9 December 2026: near such a face the GPU gives the
whole answer itself. On the middle one of 11 public parts it gave 158 times as many answers a
second as 8 processor threads, and none of 600,000 checked answers was wrong
([[FREEFORM_GPU|marks and results]]). A solid whose surface passes through itself
still goes to the processor.

**Hardening on real files (P6)** ran on 9 and 10 December 2026 ([[reportsP6|report]]): five
of its seven items are done, one is half done and one was stopped without a fix
([[docsOPEN_QUESTIONS|what is open]], A11). Steps #1 to #7 of Phase 1 and the first part of #20
were built on 10 December 2026 ([[reportsSTEPS_1_TO_7|report]]). Phase 1 now waits for the owner's
review (Gate 1).

**Where it is going:** what is new here and how it compares, and the
roadmap: every phase and every step in one sequence, what is done and
what is still to come.

**Speed:** [[RACE|measured against Open CASCADE and CadQuery]]. To compare your own
GPU with ours, run the [[speedtestREADME|speed test]]. It needs only Windows and an NVIDIA driver.
On an RTX 5070 the GPU's part of a simulation ran 4.7 times as fast as on the GTX 1080 this is
developed on, with the same answers. The whole job ran 4.1 times as fast, with that computer's
processor slowed to about the speed of ours
([[FORMULA_17|both runs]]).

##### Where fieldgeom sits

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
(Modelled, not yet measured)** means not built: a figure there is arithmetic or an estimate. Step
names such as P4 and #8 are those of the roadmap.

###### What is new: four points

**1. A field that says what it knows: certified distances apart from lower bounds.** In a field
built from `min` and `max` the surface is exact, but the value away from it need not be the
distance. Outside the opening of a cut, for example above a drilled hole, `max(A, -B)` is only a
lower bound. A picture does not show that. A tool offset, a clearance or a measured deviation is
wrong by it. In fieldgeom the status (certified, bound-only or unknown) is part of every answer,
with an error bound, on the processor and on the GPU.

- *Implemented & Measured:* the float64 reference encloses every value in outward-rounded
  intervals, and its largest error bound on the test models is 1.87e-12 mm. On the GPU the largest
  stated error on five public parts is 0.00065 mm, and 0 of 2,000,000 checked points are wrong
  ([[reportsSTEP4|step 4]]). A bound becomes a certified distance only through a witness
  check ([[docsARCHITECTURE|architecture]], section 6.2). For parts designed here the distance
  is exact at all 6,000 test points of four designs, where the plain formula was exact at 4,412 to
  5,938 ([[DESIGNS|designs]]). Rounding with a chosen direction is behind one
  header for the processor and the GPU: of 1,000,000 seeded ranges per operation and number type,
  none fails to hold the exact result on either (#3, [[reportsSTEPS_1_TO_7|report]]).
- *Planned / Roadmap (Modelled, not yet measured):* the engine's GPU kernels using that header,
  with interval gradients (#18) and the exact distance through every Boolean cut, offsets
  included (#19), and scan read-outs split by status (#9).

**2. The face survives the field.** Turning a B-rep into a function `f(x, y, z) = 0` normally
dissolves its faces into anonymous points. With them go GD&T datums, scan coverage per face, and
the answer to which move gouged which face. In fieldgeom every answer carries a `Face ID`
(`PatchId` in the code): the node, the face of the STEP file and the assembly occurrence.

- *Implemented & Measured:* the face named is the nearest one at between 2,480 and 100,000 points
  per test model, and 37,391 occurrences are right in each assembly file (step 2, criterion 12,
  [[reportsP2|report]]). Features name their faces by role, and a name survives the feature
  being rebuilt. The `Face ID` is one provenance record of 64 bits,
  `(surface_role, op_id, parent_a, parent_b)`: 100,000 seeded records come back with the same
  bits, and the processor and the GPU name the same record at 46,000 points (#1, [[reportsSTEPS_1_TO_7|report]]).
- *Implemented & Measured, Phase 2, first milestone:* a surface that a tool cut names the move
  that cut it and the zone of the tool, in the same 64 bits. At 400 of 400 points under a cut
  surface the record names the nearest pass, and a shank that reaches the material is named as
  the shank ([[reportsPHASE_2_M1|report]]).
- *Planned / Roadmap (Modelled, not yet measured):* the roles that the record holds back and does
  not give out yet: the blends of M7, and of the zones of a tool assembly `NON_CENTER_CORE`,
  `NECK_RELIEF` and `HOLDER_TAPER`. Matching faces between two exports of one part is not built.

**3. STEP goes straight into the field, with no voxels and no triangles in between.** A STEP file
is usually tessellated first, which adds chord error, or sampled onto a grid of distances, which
loses sharp edges below the grid and fills the GPU's memory. fieldgeom evaluates the faces as the
file states them: planes, cylinders, cones, spheres and tori inside their trimmed boundaries, and
freeform faces as Bezier patches. The GPU's bricks hold lists of that geometry, not sampled
distances.

- *Implemented & Measured:* 1,595 public STEP files load and none fails. At 3,442,897 points no
  side disagrees with an independent ray count. Against brute force no distance lies outside its
  bound, at 2,664,000 points on the reference and 2,225,415 on the GPU's bricks
  ([[reportsP6|P6]]). Against Open CASCADE, 19 of 26,956,671 points disagree, each an
  error of Open CASCADE's ([[reportsP2|step 2]]). Limits today: 23 kinds of entity are not
  supported and are reported, and a solid whose surface passes through itself, or one that does
  not fit the GPU's memory, is answered by the processor in whole or in part. A part 2,000 mm
  from the origin gives the same answers: 0 of 46,000 points outside the bound, and the GPU's
  bound no wider there (#2). A solid whose file writes its seams elsewhere gives the same answers
  and the same code: 0 of 80,000 answers and 0 of 240 codes differ (#4, [[reportsSTEPS_1_TO_7|report]]).
- *Planned / Roadmap (Modelled, not yet measured):* the equation text of a solid from a file
  without the file's seam edges.

**4. One kernel of equations for viewing, editing, measuring and checking.** The usual split is an
exact kernel on the processor and a throwaway triangle mesh for the screen. Here the same certified
equations and `Face ID`s are meant to drive the live view, parameter edits such as dragging a hole
until it breaks through the edge of a plate, cuts, the comparison of a scan with its CAD model, DFM
checks and the verification of CAM programs on the shop floor. With a deterministic shape file
under Python authoring, the engine can also referee designs written by programs and AI agents: it
returns bounds on clearance, wall thickness and tolerances, not geometry that nobody checked.

- *Implemented & Measured:* one engine answers the command line, Python and the web viewer. A click
  in the viewer is a ray through the field, and the worst of 2,000 lands 3.3e-8 mm off
  ([[reportsP4|P4]]). A step of 0.1 mm in an STL scan shows as 0.1 mm, within 0.001 mm. A
  parameter edit is a command, after which the engine works out what became of every feature, for
  example a hole that now breaks out. From Python, 837 versions of a design a second are simulated
  against a fixture, with 100 tool motions each, on a simple block, and 209 on a milled test part
  ([[SIMULATE|simulations]]). The same shape always gives the same bytes in its
  file, and the file is frozen as version 1 with a published schema (#5). A design is written in
  Python as functions and saved as that file: 17 files rebuilt that way give the bytes the engine
  writes (#20, first part, [[reportsSTEPS_1_TO_7|report]]).
- *Implemented & Measured, Phase 1.5* ([[reportsPHASE_1_5|report]], 11 December 2026; its pass marks still wait for the
  owner's review). The surface is formed in three ways that can be chosen side by side: today's
  checked triangles, a direct view straight from the field, and kept surface points that are
  filled again only where an edit changed something (#8). On a hole dragged across the edge of
  a plate, the time from the edit to the picture is 0.039 s for the triangles, 0.013 s for the
  direct view and 0.015 s for the points, on a GTX 1080 at 160 x 120 pixels. Against rays of the
  float64 reference the direct view has 0 wrong pixels there and on a public torsion spring. Each
  point is drawn as its own piece of the surface, cut where its face ends: on the plate no gap is
  drawn closed, on the thin wire of the spring 188 to 265 pixels a picture still are. The direct
  view follows the page's cut. A size changed in the page is
  evaluated in place: 0.0011 s through the service, against 0.053 s for the same file opened cold
  (#26), and earlier results are marked stale until they are run again (#27). A scan is read by
  status, with the share of every face it covers (#9). Curvature, wall thickness, corner radius
  against a tool, reach and clearance are queries of the engine (#10, #11). Round holes, bosses
  and cones of an imported STEP part are recognised by the side the material is on, and a
  recognised one is resized, moved or removed with undo, as an operation on the field: the STEP
  file is never written (#23, #24).
- *Implemented & Measured, Phase 2, first milestone* ([[reportsPHASE_2_M1|report]],
  11 December 2026; its pass marks were accepted by the owner that day; on the float64 reference on the
  processor only, nothing of it on the GPU yet). The first cut. A tool is a stack of round stages
  in `(r, z)`: ball, flat and bull ends, with shank and holder as further stages. The stock is a
  starting shape minus what the tool swept, with a state after every move. A ball end of radius
  2 mm leaves a ridge between two passes 0.1 mm apart whose height has a closed form,
  0.000625097686779504 mm: the engine encloses it with a half-width of 4.7e-10 mm, by a search
  over boxes and not by sampling (C1). In the material an answer is the true distance. In the
  air it is a lower bound, and it is called exact only where a point of the surface was found
  that near: of 600 points, 452 were exact and 148 a lower bound, and none said more than is
  true (#31). The same setup 1,000,000 mm from machine zero, turned and tilted, gives the answers
  of the one at machine zero within its stated bounds, and a point of one frame asked of a field
  of another is refused by name (#32). A batch that does not fit its memory is answered in tiles
  with the bits of the whole run, and a planted fault is reported and no wrong answer leaves
  (#33, as a layer that is not yet under the GPU).
- *Not there yet:* no path is chosen as the page's first, and the targets for edit time and
  memory are open. Cuts are straight moves on the processor: no G-code is read, nothing is
  played back, and no sweep runs on the GPU. The triangle picture of a STEP part is the slow side: 839 ms, against 11 ms
  for Open CASCADE ([[RACE|race]]). An edited import cannot be saved yet.
- *Planned / Roadmap (Modelled, not yet measured):* calibrated tools and certified G-code (#13,
  #14), and the rest of authoring in Python: features, datums, profiles and revolves (#20).

###### Implemented & Measured, in one table

| What | Measured | Conditions | Report |
|---|---|---|---|
| Error bound of the float64 reference | 1.87e-12 mm at most | the test models | [[reportsP2\|P2]] |
| Error stated on the GPU | 0.00065 mm at most, 0 of 2,000,000 checked points wrong | five public parts, GTX 1080 | [[reportsSTEP4\|step 4]] |
| Inside or outside, against an independent ray count | 0 disagreements | 1,588 public STEP files at step 2, then 3,442,897 points on 1,595 files in P6 | [[reportsP2\|P2]], [[reportsP6\|P6]] |
| Inside or outside, against Open CASCADE 7.9.3 | 19 disagreements in 26,956,671 points, each an error of Open CASCADE's | 1,490 files of the BenchCAD edit set | [[reportsP2\|P2]] |
| Distances against brute force | 0 outside their bound | 2,664,000 points on the reference and 2,225,415 on the bricks, 1,493 files | [[reportsP6\|P6]] |
| A part made ready, and 10,000 distances | 27 ms on the GPU, from STEP. Open CASCADE 7.9: 3,420 ms | average of 8 designs, i7-8700K and GTX 1080. Open CASCADE was called from Python over 8 processes, and it is not made for many single distances | [[RACE\|race]] |
| The picture of the same parts | 839 ms. Open CASCADE: 11 ms | the same run. The picture is fieldgeom's weak side | [[RACE\|race]] |
| Answers near freeform faces, GPU against 8 threads | 158 times as many a second, 0 of 600,000 checked wrong | the middle one of 11 public parts | [[FREEFORM_GPU\|marks and results]] |
| From an edit to the picture, three ways | triangles 0.040 s, direct view 0.015 s, kept points 0.005 s | a hole dragged across the edge of a plate, mean of 7 steps, 160 x 120 pixels, GTX 1080 | [[reportsPHASE_1_5\|Phase 1.5]] |
| Wrong pixels against rays of the float64 reference | direct view 0. Triangles 0 to 2 a picture. Kept points 160 to 565 a picture, drawn over the outline | 15 pictures of the plate and of a public torsion spring, 19,200 pixels each | [[reportsPHASE_1_5\|Phase 1.5]] |
| A size changed in place, through the service | 0.0011 s. The same file opened cold: 0.053 s | two sizes of a milled test part; the bits of the cold file at 2,000 points | [[reportsPHASE_1_5\|Phase 1.5]] |
| An edit of an imported hole, as a field operation | 0 of 4,000 answers outside their bound, 0 certified and wrong | a hole resized, moved and removed on a generated STEP part | [[reportsPHASE_1_5\|Phase 1.5]] |
| The height of a cusp, against its closed form | enclosed in [0.000625097192824, 0.000625098124146] mm. The closed form, 0.000625097686780 mm, is inside. Half-width 4.7e-10 mm | a ball end of radius 2 mm, 41 passes 0.1 mm apart on a cube of 20 mm. The float64 reference, a search of 3,532 boxes | [[reportsPHASE_2_M1\|Phase 2, milestone 1]] |
| What an answer on a cut stock claims | in the material: within 4.3e-14 mm of an independent reference at 1,500 points. In the air: 452 exact with a witness, 148 a lower bound, 0 saying more than is true in 25,104 tries | a cube of 40 mm cut by a bull nose and a ball end, 7 moves. The float64 reference | [[reportsPHASE_2_M1\|Phase 2, milestone 1]] |
| A setup far from machine zero, turned and tilted | the answers of the setup at machine zero within the stated bounds, at 1,000 to 1,000,000 mm. Widest bound at 1,000,000 mm: 7.7e-9 mm | 1,500 points, a fixture turned 30 degrees and a work frame tilted 20 degrees. The float64 reference | [[reportsPHASE_2_M1\|Phase 2, milestone 1]] |
| Tests | 626 of 626 with MSVC and with clang-cl. On Linux the suite of Phase 1.5 passed on GitHub; the first milestone of Phase 2 has not run there yet | after the first milestone of Phase 2 | [[reportsPHASE_2_M1\|Phase 2, milestone 1]] |

###### Next to other systems

| System | Kind | Strong at | What it leaves open for measuring and CAM, as far as we know |
|---|---|---|---|
| Open CASCADE, Parasolid | classical B-rep kernels | exact STEP topology and tolerances, with the face identity that GD&T and CAM refer to | queries on one or a few processor cores, Booleans that can fail, a separate tessellation for the display |
| libfive, MPR, Fidget (Keeter) | implicit compilers | fast interval evaluation with pruned tapes: SIMD and a JIT on the processor, or the GPU | one anonymous function `f(x, y, z)`: no STEP reader, no face on an answer, nothing that tells an exact distance from a lower bound |
| nTop | commercial implicit engineering | implicit modelling for many design variants: Booleans, fillets and large changes of parameters without repair. Its [platform page](https://www.ntop.com/platform/) lists STEP and Parasolid among its exports, besides STL, 3MF and meshes | that page names no bound on a query and no identity of imported CAD faces. Not examined further |
| omega-core and unit gradient fields (Gradient Control Laboratories) | geometry as code, differentiable fields | programmatic authoring, differential geometry on fields, applications built on surface fields (LOOP, VEER). Its README names a certified interval evaluator | made for synthesis, differentiability and authoring by AI. Its README names no STEP or B-rep import and no face identity |
| NeRF, 2D Gaussian splatting, neural SDFs | learned fields | rendering in real time on a GPU | statistical fits: no certified tolerance, edges blurred, no faces |
| **fieldgeom, Implemented & Measured** | a field engine with identity and bounds | batches on the GPU with a stated bound and a status on every answer, STEP read without baking, a face on every answer, one kernel for probing, cuts, scan maps and simulations | the picture is a mesh and slow, cuts are straight moves on the processor only, and the largest parts do not fit the GPU's memory in one piece |
| **fieldgeom, Planned / Roadmap** | | cuts on the GPU with culling at scale, playback of G-code, toolpaths, calibrated tools, certified G-code | not built: [[ROADMAP\|the roadmap]] |

Only Open CASCADE was run here: in tests, and in the speed comparison above. The other rows are our
reading of public material, not a review. For libfive and nTop the review that the brief asks for
before any claim of a difference is still owed ([[docsOPEN_QUESTIONS|open questions]], D3). What
was checked, and when, is in [[REFERENCES_1|docs/REFERENCES.md]].

###### Credit and scope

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
adopted from it and where fieldgeom differs, is in [[REFERENCES_1|docs/REFERENCES.md]].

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
- **Measured and planned are kept apart.** A number in these documents comes from a test or a
  benchmark that was run, and names its report. What is only planned is labelled as planned.

##### Roadmap: phases and steps

This is the whole plan in one sequence: five phases, and in each phase the steps in the order they
are built. Steps with a letter (P, C, M, Q) and the gates are the original plan of the
[[docsPROJECT_BRIEF|brief]]. Steps with a number were added by the owner: #1 to #22 on
10 December 2026, and #23 to #35 on 11 December 2026. Both kinds are steps of the same plan, and each stands in the phase it belongs
to. Every step gets its pass marks confirmed before it starts and ends with a report of what was
measured. The plan in full, with what is built and measured for each step, is in
[[ROADMAP|`docs/ROADMAP.md`]].

**Where it stands:** Phase 1 is built: P1 to P6, steps #1 to #7 and the first part of #20
([[reportsSTEPS_1_TO_7|report]]). Open in Phase 1: two items
of P6 ([[docsOPEN_QUESTIONS|questions]], A11). The Linux build runs on GitHub since 2026-12-11.
Phase 1.5 is built too, all ten steps ([[reportsPHASE_1_5|report]], 11 December 2026): the owner ordered them in one go,
and their pass marks wait for the owner's review. Phase 2 was ordered on 11 December 2026, in four
milestones. Its first milestone is built: steps #31, #32 and #33 and C1
([[reportsPHASE_2_M1|report]]), on the float64 reference on the processor. The owner
accepted its pass marks the same day. The second milestone, culling that changes no answer for
500,000 cutter locations ([[C2|spec]]), is started: nothing of it is measured yet.
Nothing of Phases 3 and 4 is started.

###### Phase 1: STEP in, distance-field engine, see it

Load a STEP model, convert it to the engine's distance-field representation, and see, probe and
check the result. The steps are in the order they were built. Five of them were counted as
build steps 1 to 5 ([[docsCOST_PLAN|`docs/COST_PLAN.md`]]), which is where the names of the
reports STEP3 to STEP5 come from.

| Step | What it delivers | Status |
|---|---|---|
| **P0** | **Foundation.** Repository, build, test runner, benchmark harness | done |
| **P1** | **STEP reader, with a first view** (build step 1). ISO 10303-21 parsing; AP203, AP214 and AP242 geometry and topology; units; assemblies; topology validation and measured tolerance. `fg inspect` reports a STEP file's units, parts and assembly tree, faces and edges by kind, whether each solid is a valid closed shell, its real tolerance, and everything unsupported. `fg view model.step` writes a self-contained HTML page with a 3D outline of the model's edges beside that report | done ([[reportsP1\|report]]) |
| **Gate S1** | Hard stop. The views and sample files are checked before P2 starts | passed |
| **P2** | **B-rep to field, with slices** (build step 2). The CPU float64 reference with error bounds. `fg probe` gives distance, inside/outside, face and instance id, and error bound at any point. The view gains slices through the field. Added to it: the shape file, the feature layer and edges on B-spline curves | done, in its slimmed form ([[reportsP2\|report]]) |
| **View** | **Finish the view** (build step 3). Legend, layout, and speed on the largest file. Added to it: a shaded 3D surface for shape files, traced from the field and checked against it, that a slice cuts open | done ([[STEP3\|report]]) |
| **P3** | **GPU speed check** (build step 4). GPU against CPU at equal error bound on an imported part's field | done ([[reportsSTEP4\|report]]) |
| **P3** | **The engine on the GPU** (build step 5). Face hierarchy with lower-bound culling, brick cache, the GPU matching the CPU within the bound. Whole scenes, designs by their formula, simulations of a tool against part and fixture from Python | done ([[STEP5\|GPU]], [[FORMULA_17\|formula]], [[DESIGNS\|designed parts exact]], [[SIMULATE\|simulations]]) |
| **P5** | **Freeform faces, on the processor.** Trimmed B-spline surfaces with certified bounds; surfaces of revolution and extrusion | done ([[FREEFORM_2\|report]]) |
| **P4** | **The web viewer,** the first client of the engine API: face and instance tree, 3D view, sections coloured by distance, click-to-probe, error-bound heat map. Open a STEP file in the browser, see it as a solid, probe it with a click, cut it open, compare an STL scan with it | built, marks measured ([[reportsP4\|report]], [[specsP4\|what it must do]], [[RUNBOOK\|how to start it]]). The owner's own check is still to come |
| **P5** | **Freeform faces, on the GPU.** Near a freeform face the GPU gives the whole answer itself (distance, nearest face, side) and no longer asks the processor | done ([[FREEFORM_GPU\|marks and results]]). Solids whose surface passes through itself stay on the processor |
| **P6** | **Hardening on real files.** Every public file with today's engine, larger assemblies, memory for large parts, the viewer's loose ends | run on 9 and 10 December 2026 ([[reportsP6\|report]]): five of seven items done, one half done, one stopped ([[docsOPEN_QUESTIONS\|questions]], A11) |
| **#1** | **One provenance record for `Face ID`s.** A record of fixed size, `(surface_role, op_id, parent_a, parent_b)`, in place of today's face and instance numbers, with roles reserved for cuts, blends and the zones of a tool | done ([[reportsSTEPS_1_TO_7\|report]]). One record of 64 bits on every answer |
| **#2** | **A guard for float32 in local frames.** A point is moved into the frame of its brick or of its primitive before any float32 coordinate is squared. Tested with a part moved by +2,000 mm | done ([[reportsSTEPS_1_TO_7\|report]]): 0 of 46,000 points outside the bound. The engine needed no change |
| **#3** | **Directed rounding on the GPU, and Linux CI.** Rounding with a chosen direction behind one portable trait, and a headless Linux build that runs in CI | built ([[reportsSTEPS_1_TO_7\|report]]). The trait is measured on the processor and on the GPU. The Linux build runs on GitHub since 2026-12-11: 551 of 551 tests, with two stored results held to bits of their own there |
| **#4** | **Canonical primitives without seams,** defined by what does not depend on a coordinate system | done ([[reportsSTEPS_1_TO_7\|report]]). The answers had no seam. The equation text of a design had one, and it is fixed |
| **#5** | **`.shape.json` frozen as a wire format:** flat, versioned, with a published schema | done ([[reportsSTEPS_1_TO_7\|report]], [[SHAPE_FORMAT\|the format]], its schema (`docs/specs/shape_v1.schema.json`)). 30 of 30 shape files are valid, 62 of 62 bad files are refused |
| **#20, first part** | **Shapes written in Python.** Boxes, cylinders and the other basic shapes, joined and cut, with named parameters, saved as `.shape.json`. Moved up by the owner on 2026-12-10, so that the format of #5 is tried by a real user before the review | done ([[reportsSTEPS_1_TO_7\|report]]). 17 files rebuilt from Python give the bytes the engine writes. Features and datums from Python stay in Phase 3 |
| **#6** | **Certification of the field kept apart** from process data and from machine motion | done ([[reportsSTEPS_1_TO_7\|report]]). The build check refuses a process or motion term in the geometry modules, and 0 of 24,000 answers change when the node ids change |
| **#7** | **Onboarding.** A small shape file with a Python example, a script that fetches the public test files, a licence | done without the licence ([[reportsSTEPS_1_TO_7\|report]]): the example above is run by a test, and the script got 1,596 of 1,596 public files with the right SHA-256. There is no licence file: the owner dropped that part ([[docsOPEN_QUESTIONS\|questions]], C9) |
| **Gate 1** | The owner's review of Phase 1. Nothing of the later phases starts before it | reached on 10 December 2026. On 11 December 2026 the owner ordered Phase 1.5 built, which is read as the gate passed |

###### Phase 1.5: live surface, inspection, DFM

Added on 10 December 2026. It sits between Gate 1 and Phase 2. Steps #23 to #27 were added on
11 December 2026. **All ten steps were built on 11 December 2026** ([[reportsPHASE_1_5|report]]), on the owner's order.
The pass marks, 94 to 141, are in the [[specsPHASE_1_5|spec]] and wait for the owner's
review. The Linux run on GitHub for this phase ended in success on 11 December 2026.

| Step | What it delivers | Status |
|---|---|---|
| **#8** | **Three ways to form the surface, side by side.** Measured on the same parts, turns of the camera, parameter edits and error tolerances, on the same GPU. **Today's path (built and measured):** triangles drawn from the field and checked against it, kept as they are. **Plan A (built):** the field evaluated directly for every view, with empty space skipped and ranges and rays taken from the field's own equations. **Plan B (built):** a cache of 3D surface points with normal, `Face ID`, bound, status and footprint, refilled only where an edit or a newly seen region changed something | built ([[reportsPHASE_1_5\|report]]): all three are requests of one engine and a switch in the page. On a dragged hole, from the edit to the picture: 0.040 s for the triangles, 0.015 s direct, 0.005 s for the points. On a public torsion spring the first picture takes 2.48 s, 0.14 s and 0.12 s. Against the reference's rays the direct view has 0 wrong pixels, the triangles 1 to 2 in some pictures, and the points draw 160 to 565 pixels a picture over the outline. A public coil spring was not measured: its triangles were not finished after 24 minutes. None is removed, and the targets are open with the owner |
| **#9** | **Scan read-outs by status.** Certified deviations are kept apart from lower bounds, and a second pass reports how much of every face the scan covers | built ([[reportsPHASE_1_5\|report]]): certified numbers come from certified samples only. On a scan of a test part with one boss left out, the 2 faces of the boss are at 0% and flagged, every other face at 99% or more |
| **#10** | **Curvature and creases.** Principal curvatures in closed form on the face that wins, and the angle between two faces wherever the `Face ID` changes | built ([[reportsPHASE_1_5\|report]]): closed forms within 1.9e-16 of the radii the test shapes were made with, second derivatives of one freeform face within 1.2e-8, and every concave edge of a test pocket at 90 degrees. Never a Hessian through the tree on the GPU |
| **#11** | **Relations between bodies, and DFM queries.** Clearance and interference of part and fixture, wall thickness, the radius of internal corners against an endmill, what a setup can reach | built ([[reportsPHASE_1_5\|report]]), geometry only: a gap of 0.75 mm between plate and block is answered as [0.700608, 0.75], a tray's 2 mm wall and 1.5 mm floor are found, a tool of radius 4 is refused at exactly the four 3 mm corners of a pocket, and undercut faces are at 0% reach from above |
| **#12** | **Sharp edges in export meshes.** Where a mesh is asked for, a vertex on a crease comes from the faces that meet there, by `Face ID` | built ([[reportsPHASE_1_5\|report]]): `fg mesh` puts 780 corners on the edges of a test box and 8 on its corners, with 0 open sides. A crease of 5 degrees between two faces stays sharp, and a tight round of one face gets no edge. The display mesh is untouched |
| **#23** | **Round features recognised on an imported part.** Holes, bores and conical features such as countersinks are found on the faces of a STEP part, in the engine and not in the viewer. A hole is told from a boss, a pin or a spigot by the side the material lies on, not by its round rims. Every answer is `recognized`, `ambiguous` or `unsupported`, with its reason | built ([[reportsPHASE_1_5\|report]]): on a generated test part 8 of the 8 clean round features are recognized and 3 walls are `unsupported` with their reason. No boss or half of a split wall is taken for a hole. Not counted yet: precision and recall on the public files, which have no true feature lists here |
| **#24** | **Edits of a recognised feature, with undo.** A new size, a new place, or removal, done as operations on the field: the STEP file and its faces are never changed, and no B-rep kernel is built. After each edit every feature has a state (`ok`, `changed`, `broken`, or `ambiguous` with the boundary it reaches), certified distances are kept apart from lower bounds near the cut, and the `Face ID` record tells edited faces from untouched ones | built ([[reportsPHASE_1_5\|report]]): at 4,000 points near each edit, 0 answers outside their bound and 0 certified and wrong; untouched faces keep their record bit for bit; five edits undone and redone give the earlier bits. An edited import cannot be saved yet |
| **#25** | **The engine's controls in the viewer.** What the engine can already do with one open model is reached through the service and shown in the page: named sizes and a change of one, the sizes of the shape behind a clicked face, declared features with their state, reason and remedy, undo and redo, the full 64-bit `Face ID` record, the fingerprint check beside the code and the equation, datums and design notes. Heavy sweeps over many versions, full tool sweeps against a fixture and bulk point batches stay in the command line, Python or background jobs | built ([[reportsPHASE_1_5\|report]]): for the same file the service gives what the engine and the command line give, and three edits undone and redone through it give the same bits at 600 points |
| **#26** | **A parameter change evaluated in place.** A loaded model is evaluated again when a parameter changes, with what is loaded kept warm: no cold reload from disk, and no reload of the page | built ([[reportsPHASE_1_5\|report]]): 0.0011 s through the service against 0.053 s for the file opened cold, with the bits of the cold file at 2,000 points and, on the GPU, 0 of 4,000 points outside the bound |
| **#27** | **A "dirty, re-check needed" mark after edits.** After a parameter or a feature is edited, earlier comparisons, overlays and checks, such as a scan overlay or a clearance check, are marked stale until they are run again | built ([[reportsPHASE_1_5\|report]]): after an edit 3 of 3 earlier results are marked and none is shown as current. After an undo they stay marked until they are run again |

###### Phase 2: cuts, and CAM for the shop floor

Started on 11 December 2026 on the owner's order, in four milestones with a stop and a report
after each. Until the last milestone tools are nominal: ball, flat and bull ends as stacks of
round stages whose numbers are intervals, so that a tool measured on a presetter plugs in later.

| Step | What it delivers | Status |
|---|---|---|
| | **Milestone 1: specs and foundations** | **built** ([[specsPHASE_2_M1\|marks]], [[reportsPHASE_2_M1\|report]]) |
| **#31** | **Stock state during sweeps and cuts.** How the stock is held, and which answers are exact and which are only a lower bound, said with every answer. Added on 11 December 2026 | built: a state after every move, and in the air an answer is exact only with a witness |
| **#32** | **Frames of several bodies.** Explicit transforms and precision rules from machine zero over fixture and stock to the tool, so large coordinates lose no precision and frames are never mixed. Added on 11 December 2026 | built: transforms as enclosures in float64, mixed frames refused by name |
| **#33** | **Limits of memory and time.** A large part or a heavy sweep that does not fit is tiled or falls back to the processor, and says so. It never fails silently. Added on 11 December 2026 | built as a layer over any evaluator, tested with a stand-in for the GPU. Not yet under the GPU or in the service |
| **C1** | Cusp test and the tool-sweep tests | built on the float64 reference ([[specsC1\|spec]]). Its mark for the GPU moves to C2 |
| | **Milestone 2: culling at scale** | **planned** |
| **C2** | Guaranteed interval culling for tool sweeps, with a workload of 500,000 cutter locations, on the float64 reference and then on the GPU | planned ([[C2\|spec]]) |
| | **Milestone 3: design with AI, then playback, G-code and the early CAM steps** | **planned** |
| **#34** | **Requirements as code.** A design carries what is asked of it (a wall at least so thick, an opening that stays open, a clearance, reach for a tool), and one call of the engine answers each with yes, no or cannot say, also over many versions at once. Added on 11 December 2026 | planned |
| **#21, first part** | **Derivatives of a check by each named size,** carried forward through the tree as the gradient in space is today, so that a search over designs is steered and whole ranges of sizes are proven at once. Moved up from Phase 4 on 11 December 2026 | planned |
| **#35** | **Fillet, chamfer and shell as exact features.** A rounded edge is a piece of a cylinder, a torus or a ball, so distances stay exact and certified. A slice of M7, moved up on 11 December 2026 | planned |
| **#20, second part** | **An authoring vocabulary the models already know,** over the same shape file, with a measurement of how fast a first draft is against an established B-rep library. Moved up from Phase 3 on 11 December 2026 | planned |
| **C3** | Cut playback for 3-axis and 3+2: tools, stock, toolpaths, G-code reading, deviation and gouge display | planned ([[C3\|spec]]) |
| **C4** | Simple toolpath generators: raster finishing and Z-level roughing | planned |
| **#15** | **Cutter offsets for general cutters** (flat, bull-nose, barrel, tapered) in closed form, each location then checked against the field of the part | planned |
| **#16** | **Integrals with bounds.** Volume, mass, inertia and removed stock, each as an interval | planned |
| **#29** | **A trigonometry of the engine's own,** so that every operating system gives the same bits and the same fingerprint. Today two stored results have bits of their own on Linux. Added on 11 December 2026 | planned |
| **#30** | **One panel for both kinds of part.** An imported part lists the sizes of its recognised round features the way a design lists its named sizes. Added on 11 December 2026 | planned |
| | **Milestone 4: the gate, and the measured tool** | **planned. The work stops and reports before it** |
| **Gate G1** | Thesis check: the GPU against an optimised CPU reference at equal error | planned |
| **#13** | **A calibrated tool twin.** A tool and its holder from the vendor's STEP file, spun to `(r, z)` as two envelopes, one for what cuts and one for what does not, and joined with a presetter's measurement and its runout | planned |
| **#14** | **G-code certified before cycle start.** The calibrated tool is swept over stock and fixture before the program runs, and every finding names the zone of the tool and the move | planned |
| **#17** | **Tools that do not spin** (probes, broaches, the oriented retract of a boring bar), **and cutting force per flute** | planned, after #14 |

###### Phase 3: deeper engine

| Step | What it delivers | Status |
|---|---|---|
| **M4** | Continuous 5-axis swept volumes | planned |
| **#18** | **Interval gradients** that prove a piece of surface smooth and in one sheet: no hidden pinch, no missed tunnel | planned |
| **#19** | **The exact distance through every Boolean cut,** not only a lower bound | planned. Exact today for parts designed here without offsets ([[DESIGNS\|report]]) |
| **M5** | Curve tracing as field intersection, and 3D constant engagement | planned |
| **M6** | Accessibility and sequencing | planned |
| **M7** | CAD modelling layer: parametric editing, sketches, blends, shells, patterns, mass properties, meshing. Fillet, chamfer and shell on straight and circular edges stand earlier, as #35 in Phase 2 | planned |
| **#20, the rest** | **The full Python layer:** reusable sub-assemblies, constraints on parameters, bindings to processes. Its first part runs in Phase 1, after #5, and its second part in Phase 2, after #35 | planned |
| **#28** | **A code for each feature.** The record under a click also shows a short code for the feature, made the way the code of a whole part is made: on a design from the node of the feature, on an imported part from its faces. For matching a new revision of a file, proving that an edit changed one feature only, finding equal features, and keeping results for what did not change. Added on 11 December 2026, for later | planned |

###### Phase 4: the CAD/CAM product (built last)

Plan only. The breakdown is proposed in [[docsPRODUCT_ROADMAP|`docs/PRODUCT_ROADMAP.md`]].
Nothing built in Phases 1 to 3 should need to be thrown away or redesigned for Phase 4.

| Step | What it delivers | Status |
|---|---|---|
| **Q1** | CAD application: sketcher, feature tree, parametric editing, assemblies | planned |
| **Q2** | CAM application: setups, stock, tool library, operations, simulation, machine models and collision | planned |
| **Q3** | Post-processors and G-code output, with simulation of the emitted program | planned |
| **Q4** | Drawings (views, sections, dimensions) and 2D import | planned |
| **Q5** | Inspection (CMM): planning, probe paths, deviation reports | planned |
| **#21, the rest** | **Derivatives by parameter in integrals and fits,** for fitting a model to a scan (Q5) and for optimising mass, wall thickness and toolpaths (Q2). Its first part, the derivative of a check by a size, runs in Phase 2 after #34 | planned |
| **#22** | **Meshes with a certified tolerance, and selective STEP export** of the faces that have an exact form | planned |

###### Notes to the plan

- **Order.** In Phase 1 the order is the one that was built. In the later phases it follows what
  each step needs, and it is confirmed with the owner when the phase starts.
- **Measured and planned.** "Done" and "built" mean **Implemented & Measured**: the linked report
  holds the numbers. "Planned" means **Planned / Roadmap (Modelled, not yet measured)**.
- **Two steps changed the brief.** The brief listed STEP export and cutting-force physics as not
  planned. The owner confirmed both on 10 December 2026
  ([[docsDECISIONS|`docs/DECISIONS.md`]], U39): STEP export in #22, and cutting force, wall
  deflection and chatter in #17, are planned, each in its phase. A B-rep modelling kernel stays
  ruled out: the outlines of the faces are worked out only while a file is written.
- **Ruled out,** so that later work does not bring it back
  ([[docsDECISIONS|`docs/DECISIONS.md`]], X1 to X8): warping depth images for the live view,
  subtracting a raw fluted tool from the stock, sphere tracing made safe by a gradient at one
  point, Hessians through the whole tree on the GPU, third derivatives of the field, hole checks by
  integrating curvature, voxel integrals with a smoothed step, and neural weights in the kernel.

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

###### A shape file, and Python

A design is a small text file, `name.shape.json`. This one is a block with a drilled hole. Sizes
are in millimetres, and a round size is a diameter. The format is frozen as version 1:
[[SHAPE_FORMAT|`docs/specs/SHAPE_FORMAT.md`]].

<!-- readme-example: block.shape.json -->
```json
{
  "schema_version": 1,
  "units": "mm",
  "root": 3,
  "params": [
    {"id": 1, "name": "hole_diameter", "value": 10}
  ],
  "nodes": [
    {"id": 1, "kind": "box", "name": "block", "args": [40, 30, 12]},
    {"id": 2, "kind": "cylinder", "name": "drill", "args": [{"param": 1}, 20]},
    {"id": 3, "kind": "difference", "name": "block with hole", "inputs": [1, 2]}
  ]
}
```

Save it as `block.shape.json`. After a build the Python module is in `build/default/python`: put
that folder on `PYTHONPATH`. It needs Python 3 with numpy and nothing else. The example loads the
file, measures it, simulates a tool and saves a new shape. A test runs this text as it stands
(`python/test_readme.py`).

<!-- readme-example: python -->
```python
import numpy as np
import fieldgeom as fg
from fieldgeom import shapes

engine = fg.Engine()

# Load the file above and measure it. A distance is negative inside the material, and each one
# comes with how far off it can be.
part = engine.load("block.shape.json")
points = np.array([[0, 0, 0], [15, 0, 0], [15, 0, 20]])
distance, bound, exact = engine.distances(part, points)
print(distance)  # about [5, -5, 14]: in the hole, in the material, above the part

# Simulate: a ball-nose tool goes straight down into the hole. Does it stay clear of the part?
tool = fg.ball_nose(radius=3, length=45)
tip = np.zeros((1, 40, 3))  # one motion, 40 places of the tip
tip[0, :, 2] = np.linspace(30, -6, 40)
result = engine.simulate(part, fg.Motions(tool, tip))
print(result.clear(0.5))  # [[ True]]: at least 0.5 mm clear all the way down

# Write a shape in Python and save it as a shape file.
d = shapes.Design()
hole = d.param("hole_diameter", 8)
plate = d.box(60, 40, 10, name="plate")
drill = d.cylinder(hole, 20, name="drill")
d.save("plate.shape.json", plate - drill.move(-20, 0, 0) - drill.move(20, 0, 0))
print(engine.load("plate.shape.json").sizes)  # {'hole_diameter': 8.0}
```

The public STEP files that the measurements ran on are not in this repository.
`tools/fetch_test_corpora.ps1` fetches them from their own sources into `samples/` and checks
each one against its SHA-256 (`tools/test_corpora.sha256`).

The code of a part, and the equation of its field:

```powershell
./build/default/apps/fg.exe fingerprint tests/data/step/bracket.stp --equation
```

The web viewer: build its page as [[RUNBOOK|`docs/RUNBOOK.md`]] says, double-click
`start_viewer.bat`, and drop a STEP file on the page that opens.

##### Repository layout

| Path | Contents |
|---|---|
| `include/fieldgeom/`, `src/` | the C++20 library: core types, B-rep data model and checks, importers, STEP reader, inspection report, face-set fields, field graph and shape file, feature layer, evaluator, STL reader, surface meshing, ray casting, the GPU backend, tool shapes and their sweeps, stock and frames, engine API |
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
| `docs/interactives/` | the interactive pages, [all fourteen on one page](https://3agamawy.github.io/fieldgeom/interactives/): the seven shown above and seven more (the face-set leaf, step 2, test results), and their pictures |
| `research/references/` | the list of the papers the design draws on, each with a link to where it can be read; the PDF files themselves are not in the repository |

##### Documents

- [[docsPROJECT_BRIEF|`docs/PROJECT_BRIEF.md`]]: the brief, with its addendum of 10 December
  2026 on positioning and the steps added to the plan
- [[ROADMAP|`docs/ROADMAP.md`]]: the roadmap in full, every phase and step, each with what
  is built and measured today
- [[docsPRODUCT_ROADMAP|`docs/PRODUCT_ROADMAP.md`]]: the breakdown of Phase 4
- [[REFERENCES_1|`docs/REFERENCES.md`]]: prior art, what is adopted from each source and where
  fieldgeom differs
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
- [[FORMULA_17]] - `references` [EXTRACTED]
- [[FREEFORM_2]] - `references` [EXTRACTED]
- [[Phase 1 build plan in the current order (steps 1 to 4, Gate S1)]] - `references` [EXTRACTED]
- [[RACE]] - `references` [EXTRACTED]
- [[ROADMAP]] - `references` [EXTRACTED]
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

#graphify/document #graphify/EXTRACTED #community/Community_84