---
source_file: "docs/reports/P2.md"
type: "document"
community: "Community 229"
location: "L1"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Community_229
---

# reports/P2.md

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [docs/reports/P2.md](vscode://file/C:/Users/3agamawy/fieldgeom/docs/reports/P2.md) · 531 lines

Recent commits:

- 2026-12-08 · `4fe5492f3` · Report on freeform faces, and what is left without a side
- 2026-12-06 · `bc613362d` · docs: the outside check against Open CASCADE and two fixes (E16, E17)
- 2026-12-06 · `b1a776440` · docs: part 2d as built, its report and decisions E1 to E15
- 2026-12-05 · `536867b9f` · docs: step 2c as built, and its part of the report
- 2026-12-05 · `b718c762d` · docs: step 2b as built, and its part of the report
- 2026-12-05 · `04ba23d09` · docs: step 2a as built, and its report

### Full text

#### P2 report, part 2a: an imported file as a field, `fg probe`, slices in `fg view`

Date: 2026-12-05. Branch `plan/early-viewer-gate`. Every number below was measured on that day on
this machine (Windows 10, MSVC and clang-cl, RelWithDebInfo), at the full test tier unless a line
says otherwise. Criteria are those of `specs/P2.md`. Real files were available: 96 public files
under `samples/` (33 NIST, 58 SolidCraft, 4 STEPcode, 1 of our own). Your own files were run as
well, and nothing about them is written here (`DECISIONS.md`, U16).

Part 2b (the shape file, criteria 23 and 24), part 2c (the feature layer, criteria 25 to 29) and
part 2d (edges on B-spline curves, hyperbolas and parabolas, criteria 30 to 35) follow at the end
of this report.

##### What exists

- **The field of an imported solid** (`src/brep`, `src/prim`): exact distance to planes, cylinders,
  cones, spheres and tori trimmed by lines, circles and ellipses, with the sign, the nearest face,
  the closest point and an error bound.
- **The field of a file** (`fg::api::Scene`): one graph for the whole import. Assemblies are placed,
  and a part used many times is stored once.
- **Jobs** (`fg::api::Engine`, interface 0.2.0): loading and evaluating a batch run as jobs with
  progress and cancel, on any number of threads.
- **Queries** (`fg::query`): probe, closest point, slice.
- **`fg probe <file> <x> <y> <z>`** and `--points <file>`, as text or JSON.
- **Slices in `fg view`**: planes through the field, drawn in the 3D view with four layers
  (distance with contour lines, nearest face, error bound, status) and a read-out under the pointer.

##### Pass criteria

| # | Criterion | Result |
|---|---|---|
| 1 | Interval operations enclose | pass |
| 2 | Primitive kernels | pass |
| 3 | Lower bound never violated | pass |
| 4 | Declared classes are true | pass |
| 5 | Booleans and offsets | pass |
| 6 | Witness check | pass. Of 20,000 points in random scenes 15,525 are certified and 4,475 bound-only |
| 7 | Sign equals the twin's | pass: 15 models, 100,000 points each, 0 disagreements. On the wedge 26,728 of them get the sign from rays |
| 8 | Distance against closed forms | pass, on the 9 models whose twin is one primitive |
| 9 | Distance against brute force | pass on all 15 |
| 10 | The bound is small (target 1 nm) | pass: largest bound 1.87e-12 mm. The target, 1 nm, is 1e-6 mm |
| 11 | In-trim test against the slow method | pass: 0 disagreements. Between 0 and 106 points per model were too close to a boundary for the slow method and were left out |
| 12 | Face and occurrence identity | pass: the nearest face wherever the test can tell (between 2,480 and 100,000 points per model, none on the wedge and the sphere cap), and 37,391 occurrences in each assembly file |
| 13 | Special positions | pass |
| 14 | Fallback to rays | pass: 100,000 points at the fold of the wedge, 78,372 signed by rays, 0 wrong. Rays against the normal rule: about 20,000 points per model, 0 disagreements, 0 without an answer |
| 15 | File tolerance | pass: curves moved 0.003 mm are measured as 0.003 mm and give a bound of 0.006 mm, which holds |
| 16 | Bound-only faces | pass: with two faces of the bracket as boxes 59,107 of 100,000 points stay certified and 40,893 are unknown. With a B-spline face: 78,883 and 21,117. No certified result is wrong |
| 17 | Hierarchy changes nothing | pass, bit for bit |
| 18 | Assemblies | pass on all three ways a file can place parts: of 40,000 points 37,391 are clear of contacts and certified, 2,609 are at contacts and bound-only, 0 unknown. Widest certified bound 3.55e-12 mm |
| 19 | Python equals C++ | **not built.** `COST_PLAN.md` leaves the bindings out of step 2 |
| 20 | Determinism | pass: for 20 models the digest of 1,500 samples and 94 closest points is the same on two runs, with 1 and 4 threads, and from MSVC and clang-cl (`tests/data/determinism/field.txt`). A batch through the engine is also the same with 1, 2 and 5 threads |
| 21 | Build | pass: MSVC and clang-cl without warnings, 306 of 306 tests on each at the full tier (339 s and 302 s), format check clean |
| 22 | Real files | pass: 0 disagreements between the sign and the ray count. The table below |

##### Real files (criterion 22)

Per solid that is closed and bounded, 2,000 seeded points for the sign and, per file, 4,000 for the
shares.

| Folder | Files | Solids (with an answer, all faces exact) | Sign compared | Disagree | Certified | Bound-only | Unknown | Widest certified bound |
|---|---|---|---|---|---|---|---|---|
| nist | 33 | 32 (32, 11) | 44,956 | 0 | 71.8% | 0.0% | 28.2% | 0.0425 mm |
| solidcraft | 58 | 63 (60, 38) | 82,991 | 0 | 67.5% | 1.6% | 30.9% | 1.19 mm |
| stepcode-data | 4 | 10 (10, 2) | 5,176 | 0 | 50.0% | 2.7% | 47.3% | 1.37e-10 mm |
| our own cube | 1 | 1 (1, 1) | 2,000 | 0 | 100.0% | 0.0% | 0.0% | 5.32e-13 mm |

- **"Unknown" is the price of B-spline geometry before P5**: a point whose nearest face may be one
  that is not evaluated yet has no certified answer. It is not an error.
- **A wide certified bound comes from the file, not from the arithmetic.** The bound includes twice
  the largest gap measured between pieces the file joins, so 0.0425 mm means a gap of about 0.02 mm
  in a NIST file. The SolidCraft folder holds regression files that are built with gaps on purpose.
- 91 rays in the NIST folder gave no answer and were not compared. 6 files have no field box (no
  solid, or a solid that has no answer).

**Two defects were found by this check and fixed, each with a test of its own.** At the quick tier
the first run showed 61 disagreements in the SolidCraft folder and none elsewhere:

1. A cone whose side face runs to the tip with no vertex there was answered wrongly and certified
   (60 of the 61, one public file). `DECISIONS.md`, F5.
2. In a file with a 0.3 mm step between two faces, a ray could slip through the step and report
   the wrong side (the remaining 1). `DECISIONS.md`, F6. A limit that remains is in
   `OPEN_QUESTIONS.md`, A6.

##### Reported without a gate

Measured with `fg_bench` (MSVC, one thread, 20,000 seeded points in and around the model's box):

| Model | Time per point | Load | Certified | Widest certified bound |
|---|---|---|---|---|
| bracket | 28.3 microseconds | 1.1 ms | 100% | 1.64e-12 mm |
| assembly (`assembly_nauo.stp`) | 92.5 microseconds | 1.2 ms | 99.8% | 3.11e-12 mm |

Peak memory of the benchmark process: 7.5 MB. This is the float64 reference evaluator, which
computes on intervals. It is the yardstick the GPU must match (P3), not the fast path.

Other measurements: closest point found at 1,999 of 2,000 points (1 not certified). Slices: 11,931
samples in 9 slices of the assembly and 12,423 of the bracket with a B-spline face, each equal to
its probe bit for bit. A page with slices is about 1.4 to 1.9 MB.

##### Where the tests are weaker than the spec asked, and what is not built

- **Sphere and torus faces:** the slow in-trim reference is the Boolean twin, not a winding number.
- **The fold edge (criterion 14)** is tested on a wedge, not on a cylinder lying on a slab. The
  wedge fixture is not checked by the generator against itself.
- **Sign comparisons** leave out points within 1e-9 mm of the twin's surface, and the in-trim
  comparison leaves out points within 0.02 mm of a boundary.
- **Faces on swept surfaces** (revolution, extrusion) are not bounded: their solid has no answer,
  and a diagnostic says so. **A B-spline surface's numbers are not validated** before P5.
- **The closest point** is given only where the witness check certifies it, and `fg probe` gives
  it for a single point only.
- **Queries take the compiled program**, not the scene object the architecture sketched.
- **An assembly of more than 200,000 placed solids is refused.**
- **Slice error bounds** are stored as float32, rounded up.
- **Not verified:** nothing here was compared with another CAD system (question A5 is still open).

##### Seeds

Face sets `0x5eed2b07` (plus the criterion number), assemblies `0x5eeda55e`, determinism
`0x5eed2d20`, benchmark `0x5eedbe7c`. Real files: the seed is in `tests/real_files_test.cpp`.

#### Part 2b: fields without STEP, the shape file

Date: 2026-12-05. Measured on the same machine, MSVC and clang-cl, at the quick test tier (the
shape tests do not grow with the tier). 321 of 321 tests pass on both compilers.

##### What exists

- **The shape file** (`include/fieldgeom/graph/shape.h`): the field graph as JSON in one fixed
  form. Two examples are stored under `tests/data/shape/`: a 40 x 30 x 12 block with a 10 mm hole
  (376 bytes, three nodes and one named parameter) and one node of every kind (1,187 bytes).
- **Our own JSON reader** (`core/json_value`): strict, with the line and column of what it refuses.
- **Loading** (`fg::api::Engine::load`): a shape file is loaded by the same call as a STEP file.
- **`fg probe`** on a shape file names the node whose surface is nearest, by kind and name.
- **`fg view`** on a shape file shows the slices. There are no edges to draw, so the page frames
  the slices, and the read-out under the pointer names the node.

##### Pass criteria

| # | Criterion | Result |
|---|---|---|
| 23 | Shape file: a saved shape reads back as the same shape | pass |
| 24 | Slices: what the picture shows is what the probe says | pass |

**Criterion 23.** Save, load and save again gives the same bytes for both example shapes, and the
stored files are byte for byte what both compilers write. The graph read back probes like the one
built in code: 20,000 seeded points each, 0 samples differ in any bit (19,622 of them certified for
the block, 10,876 for the shape with every kind). 200,000 random float64 numbers written and read
come back with the same bits, and minus zero keeps its sign. 29 kinds of damaged or unknown input
(not JSON, wrong version, wrong units, an unknown member or kind, a missing member, an id used
twice, an input or parameter that is not there, a root that is not there, a shape the graph's own
rules refuse) are each refused with the diagnostic that names the problem.

**Criterion 24.** For the two example shapes, every sample of nine slices equals the probe at its
point in every bit, and the page carries those bits: 9,348 samples for the block and 7,503 for the
shape with every kind. The STEP models of part 2a are still checked by the same test.

##### Reported without a gate

- **Damage that is not noticed.** Of 20,000 copies of a shape file with one random damage each,
  19,645 were refused with a reason and none crashed or was read in part. 355 were read as a whole
  shape, 211 of them as a different shape (a changed digit is another valid number). The file has
  no checksum, on purpose (`DECISIONS.md`, H8).
- **By hand:** `fg probe` at (10, 0, 0) of the block gives -5 mm, certified, error bound 4.4e-15
  mm, nearest surface the cylinder "drill". The page of the block was opened in a headless browser
  and shows the middle slice with the hole.

##### Weaker than asked, and not built

- **A shape file that names an imported solid loads without a field** and says which solid is
  missing: imported data is not stored beside the file yet (`DECISIONS.md`, H7).
- **The page for a shape file has empty model tables.** The tree of the shape is part of 2c.
- **`fg inspect` takes STEP only.**
- **`diff` of two shapes is not built.** Two files can be compared as text.

##### Seeds

Numbers `0x5eed2b23`, probe points `0x5eed2b24`, damaged copies `0x5eed2b25`.

#### Part 2c: the feature layer

Date: 2026-12-05. Measured on the same machine, MSVC and clang-cl. 335 of 335 tests pass on both
compilers at the quick tier. Of the new tests only the outside check grows with the tier, and it
was also run at the full tier. The decisions are `DECISIONS.md`, L1 to L15.

##### What exists

- **Features** (`include/fieldgeom/graph/feature.h`): a record that says what a piece of the graph
  is. It has a kind from a fixed catalogue of 27 (hole, counterbored hole, pocket, slot, boss, rib,
  fillet, chamfer, patterns, and so on), the nodes that make it, named faces ("wall", "floor",
  "entry"), the faces of other features it was placed on, relations and a note. **Datums** are
  named points, axes, planes and frames. Both are stored in the shape file. The example
  `tests/data/shape/block_with_hole_feature.shape.json` is 968 bytes.
- **Commands and undo** (`graph/history.h`): eleven commands, applied all or none, and a history
  with undo and redo.
- **A state for every feature** (`feature/check.h`): ok, changed, broken, not checked, waiting or
  missing, worked out from the field after every edit, with what failed, where, and what to do.
- **Coverage**: every surface of a shape is either in a feature or listed as unrecognised.
- **`fg features <file>`** prints all of it, and **`--set name=value`** on `features` and `probe`
  tries an edit of a parameter without writing the file. `fg probe` names the feature and the face
  name of the nearest surface. `fg features` on the example takes 0.7 s.

##### Pass criteria

| # | Criterion | Result |
|---|---|---|
| 25 | The hole test: the feature layer survives an edit | pass |
| 26 | The hole that is too wide is noticed | pass |
| 27 | Names and status: a reference is never silently moved | pass |
| 28 | Coverage: every surface leads somewhere | pass |
| 29 | Outside check: volumes agree with answers that are not mine | pass |

**Criterion 25.** A 40 x 30 x 12 block minus a 10 mm hole, declared as the hole "H1". At 360 points
on the wall the distance is at most 2.6e-15 mm, inside the bound of each answer (the 20 points on
the x and y axes are exactly on the wall and are held to the bound alone; the others are placed
with a sine and a cosine and are allowed 2e-15 mm more for that), and each answer leads to H1 and
its face "wall". On
the axis the distance is exactly 5. After the command that sets the diameter to 20, the wall is at
radius 10 (at most 5.3e-15 mm off), the feature and its face names are unchanged, the state is ok,
and the old wall is 5 mm from the surface. Of 20,000 seeded points, 17,300 are far from the hole
(decided from the sizes, not from the answers), and none of them differs in any bit between the
two versions. Undo gives the first file back byte for byte, and redo the second.

**Criterion 26.** With the diameter set to 35 in the 30 mm wide block, H1 reports **changed**: "its
face "wall" no longer goes all the way round: it is open on 24 of 72 sides, so it breaks out of
the part", on "face 0 of cylinder #2 "drill"", with the remedy "Make it smaller or move it into the
part, or declare it as what it has become." The same holds at 30.5, 31, 39 and 45 mm. At 60 mm
nothing of the block is left and the state is **broken**. A drill shortened so that it ends inside
the block reports changed as well: its two ends are declared openings and are closed.

**Criterion 27.** On a plate with two holes and a note that refers to three faces: suppressing the
maker of the second hole gives **waiting**, deleting it gives **missing**, and in both cases the
reference to its wall says so and does not move to the other hole. A name that does not exist is
**not found**. H1 was then rebuilt as a counterbored hole from four new nodes in one history entry:
"wall" still resolves, now to the new drill, the state is ok, and the field at the new wall, the
seat and the counterbore wall leads to those face names. One undo takes the whole rebuild back.
Every reference was counted after every step: 16 resolved, 14 by name, 1 waiting, 1 missing, 0 not
found, **0 by a guess**. The resolver has no code that could guess.

**Criterion 28.** Counted independently from the leaves of the compiled shape, every face is in
exactly one of the two lists, and none is in both:

| Model | Faces | In a feature | Unrecognised |
|---|---|---|---|
| the block with a hole (two features) | 9 | 9 | 0 |
| the plate with two holes (four features) | 12 | 12 | 0 |
| `one_of_everything.shape.json` (no features) | 16 | 0 | 16 |
| `box.stp`, one face declared by hand | 6 | 1 | 5 |
| `bracket.stp`, one face declared by hand | 13 | 1 | 12 |
| `assembly_nauo.stp`, one face per solid by hand | 12 | 3 | 9 |
| `bracket_bspline.stp`, one face by hand | 13 | 1 | 12 |
| `cone_bare_apex.stp`, one face by hand | 2 | 1 | 1 |

A feature declared by hand on two flat faces of the imported box is ok. One that asks an imported
face to go all the way round is **not checked** (it cannot be looked at), and one that names a
face the solid does not have is **broken**.

**Criterion 29.** Thirteen reference parts of SolidCraft, each with a volume worked out by hand
there, were built from our primitives, stored as shape files (`tests/data/oracle/`, with their
licence notice) and measured with 1,000,000 seeded points each:

| Part | Their volume, mm3 | Mine, mm3 | Off, in standard errors |
|---|---|---|---|
| 01 box | 24,000.00 | 24,000.00 | 0 (every point is inside) |
| 02 cylinder | 35,342.92 | 35,327.39 | -0.84 |
| 03 box with a through hole | 45,738.05 | 45,747.17 | +0.90 |
| 10 plate with 12 holes | 29,803.54 | 29,821.02 | +2.47 |
| 11 flange with 6 holes | 66,758.84 | 66,752.60 | -0.13 |
| 12 block with two bosses | 21,392.92 | 21,413.52 | +0.92 |
| 13 box joined with a cylinder | 45,571.68 | 45,563.32 | -0.20 |
| 14 box minus a sphere | 42,931.42 | 42,937.05 | +0.32 |
| 15 cube cut by a sphere | 54,454.27 | 54,462.53 | +0.36 |
| 18 counterbore, countersink and blind hole | 33,890.71 | 33,881.36 | -1.10 |
| 38 two cylinders that share a wall | 15,707.96 | 15,715.22 | +0.88 |
| 40 box, sphere and torus | 36,287.43 | 36,370.94 | +1.96 |
| 43 a cut that splits the body | 28,000.00 | 27,985.92 | -1.33 |

All are within four standard errors. The worst is 2.47. No point of the 13,000,000 was left
without an answer, and none was so close to a surface that its side was in doubt.

##### Reported without a gate

- **Bound-only answers at the wall of the hole (asked in the plan for 25):** of 14,777 samples on
  the drill's side face, 10,895 lie on the part, and none of those was answered bound-only.
- **What the files refuse:** 12 kinds of wrong record (an unknown kind, a face name used twice, a
  relation to a feature that is not there, a datum with the wrong count of numbers, and so on) are
  each refused with their diagnostic. 11 kinds of wrong command are refused and change nothing.
- **Sign on two public STEP files (local, not in the repository):** the two cone-band test files
  of SolidCraft have one cap wound against its normal on purpose, and a known volume of 98 pi / 3 =
  102.625 mm3. With 200,000 seeded points through `fg probe`, both give 102.881 mm3, 1.14
  standard errors off, every answer certified: inside is inside.
- **By hand:** `fg features` on the example lists both features as ok, and with `--set
  hole_diameter=35` it prints the changed state with its reason and ends with code 2.

##### Weaker than asked, and not built

- **A narrow break-out can be missed.** The state is worked out by sampling, and an opening is
  seen only when a whole 5 degree sector of the wall shows nothing. Measured on the 30 mm block: a
  hole of 30.2 mm is reported as changed, and holes of 30.01 and 30.05 mm, which do break out, are
  **called ok**. The 35 mm hole of the criterion is far above this limit. Ranges of the field over
  each sector would close it (`DECISIONS.md`, L4).
- **The outside check is a coarse one.** One standard error is 0.02 to 0.12 % of a volume here,
  and four are allowed, so a defect that moves a volume by less than 0.1 to 0.5 % could pass. It
  shows that inside and outside are right, not that surfaces are placed to the micrometre. The
  probes of 2a and of criterion 25 do that.
- **Features in an import are not recognised.** Every face of an import is unrecognised until a
  feature is declared by hand.
- **Commands have no JSON form yet**, and the history keeps no branches (`DECISIONS.md`, L8, L9).
- **Datums are fixed numbers or parameters**, not taken from faces.
- **The view page does not show features.** `fg probe` and `fg features` do. The page's read-out
  still names the node only.
- **Not done from the plan:** the true bounding box on the public files where the box of the edges
  is too small.

##### Seeds

Feature check `0x5eed2c25`, far points of the hole test `0x5eed2c19`, outside check `0x5eed2c29`
plus the number of the part in the list.

#### Part 2d: edges on B-spline curves, hyperbolas and parabolas

Date: 2026-12-06. Measured on the same machine, MSVC and clang-cl. 364 of 364 tests pass on both
compilers at the quick tier, without warnings, with the format check and the layering check. The
tests of this part were also run at the full tier, the curve tests on both compilers. The
decisions are `DECISIONS.md`, E1 to E15. 1,588 public files were available (1,493 of the BenchCAD
edit set, 33 NIST, 58 SolidCraft, 4 STEPcode), all local and none in the repository. Your own
files were run as well, and nothing about them is written here.

##### What exists

- **The curve kernel** (`include/fieldgeom/brep/bezier.h`): an edge on a B-spline curve, a
  hyperbola or a parabola is held as Bezier pieces that say exactly what the file says. The
  nearest point and the crossings with a plane are enclosed with certainty.
- **The reader** takes hyperbolas and parabolas, and gives edges on B-spline curves their range.
- **The face set** evaluates a face with such edges like any other, on all five surfaces: a
  distance with its bound, a side, the nearest face.
- **A torus face of any outline**, not only the rectangle in the two angles that a plain fillet
  is.
- **A reason for every face that is not evaluated**, in words, and where the widest gap of a
  solid is (`brep.gap`).

##### Pass criteria

| # | Criterion | Result |
|---|---|---|
| 30 | The curve kernel | pass, on both compilers with the same numbers |
| 31 | In-trim | pass: 269,621 points, no confident wrong answer, 0 "cannot tell" |
| 32 | Twins | pass: 20 models, 100,000 points each |
| 33 | Real files | pass: 0 disagreements at 3,158,380 points. The table below |
| 34 | Refusals | pass, with one case that is stronger than asked (below) |
| 35 | Same everywhere | pass: the digests MSVC stored are what clang-cl computes |

**Criterion 30.** 1,000 seeded curves: B-spline curves of degree 1 to 11 with and without weights,
and arcs of hyperbolas and parabolas. At 100,000 points the distance interval contained the
distance of a slow dense search every time. The nearest point was strictly inside the curve
78,212 times and certainly at an end 21,746 times. The widest interval was 1.24e-9 mm, on a
rational curve of degree 11. With 100,000 planes: 104,072 crossings were called certain, each
showed its sign change in the dense sampling, and the widest was placed within 4.25e-8 mm. On
20,454 planes (20.45%) at least one place was left unsure, and there the parity of all crossings
equalled the parity the two ends give.

**Criterion 31.** The sixteen exact test models with every edge written once more as a B-spline
curve, and four files written with such edges. On each face 3,600 seeded surface points, around
its loops and well beyond them, are compared with a slow test: winding numbers on planes,
cylinders and cones, the twin on spheres and tori, and the band's two heights on the ball in
three bands. Points within 0.02 mm of a boundary are left out of the slow test, as in criterion
11.

**Criterion 32.** The two models the criterion names, and eighteen more:

| Model | Sign from the features | On the surface | Widest bound | Gap the check measured |
|---|---|---|---|---|
| `cylinder_cross_hole.stp` (two fitted B-spline curves) | 85,136 | 14,864 | 6.16e-5 mm | 1.54e-5 mm |
| `cone_two_cuts.stp` (a hyperbola and a parabola) | 100,000 | 0 | 1.87e-12 mm | 5.0e-15 mm |
| `sphere_bands.stp`, `sphere_bands_split_at_seam.stp` | 100,000 each | 0 | 3.19e-12 mm | 1.14e-12 mm |
| the sixteen exact models as B-spline curves | 100,000 each (wedge: 73,031, the rest from rays) | 0 | 3.15e-11 mm | at most 8.0e-15 mm |

No side differs from the twin's wherever the point is farther from the surface than four times
the measured gap, and every distance agrees with the twin's closed form or its certified
interval. The cross hole shows what a fitted curve costs: its curves miss the true intersection
by 0.015 micrometres, the bound is four times that, and the 14,864 points nearer to the surface
than that get a band round zero and no side.

**Criterion 33.** Per solid 2,000 seeded points for the sign and per file 4,000 for the shares,
as in criterion 22. "Before" is the last full-tier run before part 2d.

| Folder | Files | Solids with all faces exact, before to after | Sign compared | Disagree | Certified, before to after | Widest certified bound where the side is known |
|---|---|---|---|---|---|---|
| benchcad | 1,493 | 1,316 to 1,468 of 1,635 | 2,978,763 | 0 | 85.7% to 91.6% | 0.0199 mm |
| nist | 33 | 11 to 20 of 32 | 63,200 | 0 | 71.8% to 99.3% | 0.101 mm |
| solidcraft | 58 | 38 to 49 of 63 | 105,752 | 0 | 67.5% to 86.8% | 0.6 mm |
| stepcode-data | 4 | 2 to 2 of 10 | 8,665 | 0 | 50.0% to 50.0% | 1.37e-10 mm |
| our own cube | 1 | 1 to 1 | 2,000 | 0 | 100% to 100% | 5.32e-13 mm |

- **Every file that was fully certified still is.** Each of the 1,588 files was probed at the same
  200 seeded points before and after: fully certified files went from 1,248 to 1,399, certified
  points from 81.8% to 90.3%, and no file has fewer certified points than before.
- **Why the remaining faces are not evaluated**, counted for every face: 8,312 because the surface
  is not a plane, cylinder, cone, sphere or torus (P5); 49 because the boundary is not closed, in
  13 files whose loops the reader already reports as open; 6 because an edge reaches too far out
  on its hyperbola; 2 because an edge has no curve, in a regression file made that way. **None is
  left only because an edge is a B-spline curve or a parabola.**
- **The 6 faces with a refused hyperbola edge** are in two files whose hyperbolas have half axes
  of 0.00003 and 0.00005 mm: a cone cut so close to its tip that the curve is all but two straight
  lines. The kernel refuses an arc that runs about a million times its half axis out, and says
  so.

**Criterion 34.** Four files, each the ball in three bands with its upper circle spoiled: a
negative weight, decreasing knots, no control points, and degree 18. Each leaves the two faces at
that circle bound-only with a diagnostic that names the reason, and none of the certified answers
around them is wrong. The same curves put on a block show the stronger case: a curve whose numbers
cannot be trusted has no box, a flat face bounded by it has none either, and then the whole solid
is left unanswered (`face_set.unbounded`) and not only the two faces. A curve of degree 18 with
sound numbers is boxed by its control points, and there only its two faces are bound-only.

**Criterion 35.** The digests of 1,500 samples and 94 closest points of five new models (the
cross hole, the cut cone, the two balls in bands and the ball of degree 18) were written by MSVC
and are what clang-cl computes. The lines the full-tier curve tests print are the same on both.

##### Two defects found by the public files, each fixed with a test

1. **A vertex just before the seam of a closed B-spline curve was read as its start.** Both edges
   of a rim became the whole curve, and 31 points of one SolidCraft regression file had the wrong
   side. `DECISIONS.md`, E9; our own fixture `sphere_bands_split_at_seam.stp`.
2. **Small torus patches stayed unevaluated**: 10 faces of rounded edges in four NIST files.
   `DECISIONS.md`, E13; our own fixture `torus_piece.stp`.

##### Reported without a gate

- **Time of a query** (MSVC, one thread, nothing else running): on the box 10.2 microseconds with
  lines and 44.4 with the same edges as B-spline curves (4.4 times); on the cut cylinder 26.4 and
  102.0 (3.9 times); on the bracket 31.6 and 154.1 (4.9 times).
- **The widest certified bound comes from the files' own gaps.** In one NIST file a fitted edge
  curve misses its sphere by 0.0506 mm where the file states 0.005 mm. An independent
  recomputation from the file's numbers gave 0.050624 mm. The whole solid then has a bound of
  0.101 mm, because a solid has one tolerance (`DECISIONS.md`, E11). The SolidCraft folder holds
  regression files built with gaps on purpose, one of them with a 0.3 mm step.
- **"Certified" with the side open.** Over all certified points the widest bound is 89.8 mm
  (benchcad) and 113 mm (solidcraft). The second was traced: a file of eight solids, one of them
  with a face that is not evaluated, asked at a point far outside. Each solid alone answers
  tightly there, the one solid has no certified answer, and the file as a whole then knows only
  that a surface point is 106 mm away: the value is zero give or take that distance. The
  evaluator that joins the solids was not changed in part 2d. The table gives the bound where the
  side is known, and the test prints both (`DECISIONS.md`, E12). The 89.8 mm was not traced.

##### Weaker than asked, and not built

- **A refused curve can cost the whole solid**, as said under criterion 34.
- **One tolerance for a solid.** One bad edge widens the bound everywhere on its solid. A
  tolerance for each edge is not built.
- **The gap of a fitted curve is measured at sample points**, not proven, as for every other
  edge.
- **The rule that places a point of a torus by its nearest boundary point is my own argument.**
  It is tested against the twins and the slow test, and against the ray count on the public
  files, and has no outside reference.
- **On spheres and tori the slow in-trim reference is the twin**, not a winding number, as in
  part 2a. On the ball in bands it is a closed form, because the twin is a whole sphere and
  cannot tell its three faces apart.
- **A hyperbola that is all but two lines is refused**, as said under criterion 33.
- **Not verified:** nothing here was compared with another CAD system (question A5). Done after
  the part, below.

##### Seeds

Curve kernel `0x2dc0de`, faces with such edges `0x5eed2d31` (plus the criterion number), real
files as before.

#### After part 2d: the outside check, and two fixes

Run on 2026-12-06 (question A5). Open CASCADE 7.9.3, through CadQuery 2.8.0 in the project's own
environment, by a script outside the repo. It never ships and nothing in the repo links it.

##### Against Open CASCADE on the BenchCAD edit set

Every one of the 745 before/after pairs whose two files are at hand (three of the 748 records
lack one). For each pair, 20,000 points from a seeded random cloud in the joint box of both
files, 5% larger on every side. Open CASCADE classifies each point with
`BRepClass3d_SolidClassifier` at 1e-7 mm; points it puts on the surface are not compared. Our
side is `fg probe --points --json`, and a point counts when its side is certain.

| What | Measured |
|---|---|
| Files read, of 1,490 | 1,490: none failed |
| Points compared | 26,956,671 |
| Points without a certain side from us | 2,843,329: 9.5% of all points, or 10.5% when counted against the points compared. Corrected on 2026-12-08: this line said that all of them lie beside faces on B-spline surfaces. 1,240,000 of them belong to 62 files whose solid is not closed (`OPEN_QUESTIONS.md`, A10) |
| Disagreements | 19, in 5 files |

Each disagreement was checked by hand against the part's own geometry, read from the file or from
the benchmark's program text (read, never run). Every one is an error of Open CASCADE's:

- **A torus link with a drilled hole (8 points, 2 files):** the points are 1.8 to 2.9 mm from the
  hole's axis, inside the hole of radius 3.22, so outside the material. Our value there is
  exactly 3.22 minus that distance. Open CASCADE said inside.
- **A spur gear (6 points, the same 3 in both files):** a point-in-polygon test on the gear's
  outline puts two of them 9.4 and 10.4 mm inside it and one 0.645 mm outside, where our value is
  0.6450. In the edited file one point is 1.87 mm from a new hole, and our value is -1.867. Open
  CASCADE said the opposite each time.
- **A torsion spring (5 points, 1 file; the 3 that were kept were checked):** the program puts
  the end leg at x from 16.25 to 18.75, and the points are at x from 20.7 to 20.9, outside it.
  One of our values is exactly x minus 18.75. Open CASCADE said inside.

**The overlap measure (IoU) of each pair**, over the points where both files have a certain side:
on the 639 pairs where we give a side at every point, ours and Open CASCADE's differ by at most
0.0013, and that difference comes from Open CASCADE's errors above. The mean over 691 pairs is
0.6696 for us, 0.6714 for Open CASCADE and 0.6671 for the values recorded with the benchmark.
These are the overlap of each part before and after its edit, not a score of either program, and
on parts with B-spline surfaces ours covers only the points that have a side.

Not checked by this run: distances (Open CASCADE gives a side only), speed, and points where both
programs could be wrong together.

##### Two fixes

1. **Loose bounds where a path meets a curve at a joint between its pieces** (A9, `DECISIONS.md`,
   E16). Before: on the plane z = 0 of `cylinder_cross_hole.stp`, 2,196 of 6,400 points had a
   bound above 0.001 mm, the widest 2.5 mm. After: none, widest 3.08e-5 mm, as on the planes
   z = 0.37 and z = 2.5. The new test asks the three axis planes of all 20 models of the part and
   found the same flaw on models whose arcs are written as B-spline curves (up to 5.3 mm before).
2. **"Certified" with the side open** (`DECISIONS.md`, E17). Before: on the BenchCAD propeller, 3,910
   of 20,000 points were certified, 1,902 of them with a bound above 0.001 mm, the widest 39.5 mm,
   each "0, give or take" the distance to the hub. After: 2,008 are certified, exactly those with
   a side, the widest bound 1.19e-7 mm. The others are now "unknown", as they should be beside a
   surface that is not read yet.

**The public files after both fixes** (criterion 33 again, full tier, same seeds): 0 sign
disagreements in every folder. Certified shares as after part 2d (benchcad 91.6%, nist 99.3%,
stepcode-data 50.0%, our cube 100%), except solidcraft, 86.8% to 86.4%: the answers that were
certified with the side open. The widest bound where the side is known is unchanged in every
folder. The widest of all certified points went from 89.8 to 0.0312 mm (benchcad) and from 113
to 1.19 mm (solidcraft). Such a point can now only be one that its winning surface puts on
itself, within that surface's bound. Which file the 1.19 mm comes from was not traced; the
solidcraft folder holds regression files built with gaps up to 0.3 mm. Both compilers pass 366
of 366 tests.
<!-- context:end -->

## Connections
- [[P2 pass criteria (22 checks)]] - `references` [EXTRACTED]
- [[P2 report, part 2a an imported file as a field, `fg probe`, slices in `fg view`]] - `contains` [EXTRACTED]
- [[Part 2a is done an imported file is a field; fg probe answers at a point, fg view shows slices, assemblies are placed]] - `references` [EXTRACTED]
- [[Part 2b fields without STEP, the shape file]] - `contains` [EXTRACTED]
- [[README]] - `references` [EXTRACTED]
- [[REFERENCES_1]] - `references` [EXTRACTED]
- [[ROADMAP]] - `references` [EXTRACTED]
- [[What exists after part 2a the field of an imported solid and of a file, jobs, queries, fg probe, slices in fg view]] - `references` [EXTRACTED]
- [[Where the tests of part 2a are weaker than the spec asked, and what is not built]] - `references` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Community_229