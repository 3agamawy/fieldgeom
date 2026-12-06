---
source_file: "docs/reports/P2.md"
type: "document"
community: "Web Stack Licences"
location: "L1"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Web_Stack_Licences
---

# reports/P2.md

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [docs/reports/P2.md](vscode://file/C:/Users/3agamawy/fieldgeom/docs/reports/P2.md) · 175 lines

Recent commits:

- 2026-12-05 · `b718c76` · docs: step 2b as built, and its part of the report
- 2026-12-05 · `04ba23d` · docs: step 2a as built, and its report

### Full text

#### P2 report, part 2a: an imported file as a field, `fg probe`, slices in `fg view`

Date: 2026-12-05. Branch `plan/early-viewer-gate`. Every number below was measured on that day on
this machine (Windows 10, MSVC and clang-cl, RelWithDebInfo), at the full test tier unless a line
says otherwise. Criteria are those of `specs/P2.md`. Real files were available: 96 public files
under `samples/` (33 NIST, 58 SolidCraft, 4 STEPcode, 1 of our own). Your own files were run as
well, and nothing about them is written here (`DECISIONS.md`, U16).

Part 2b (the shape file, criteria 23 and 24) is at the end of this report. Part 2c (the feature
layer, 25 to 29) follows and is added when it is done.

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
<!-- context:end -->

## Connections
- [[P2 pass criteria (22 checks)]] - `references` [EXTRACTED]
- [[P2 report, part 2a an imported file as a field, `fg probe`, slices in `fg view`]] - `contains` [EXTRACTED]
- [[Part 2a is done an imported file is a field; fg probe answers at a point, fg view shows slices, assemblies are placed]] - `references` [EXTRACTED]
- [[Part 2b fields without STEP, the shape file]] - `contains` [EXTRACTED]
- [[What exists after part 2a the field of an imported solid and of a file, jobs, queries, fg probe, slices in fg view]] - `references` [EXTRACTED]
- [[Where the tests of part 2a are weaker than the spec asked, and what is not built]] - `references` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Web_Stack_Licences