---
source_file: "docs/specs/STEPS_1_TO_7.md"
type: "document"
community: "Community 143"
location: "L1"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Community_143
---

# specs/STEPS_1_TO_7.md

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [docs/specs/STEPS_1_TO_7.md](vscode://file/C:/Users/3agamawy/fieldgeom/docs/specs/STEPS_1_TO_7.md) · 143 lines

Recent commits:

- 2026-12-11 · `1777200ea` · Phase 1 up to Gate 1: steps 1 to 7, shapes in Python, viewer sizes, five planned steps

### Full text

#### Steps #1 to #7 and the first part of #20: pass marks

The last steps of Phase 1 before GATE 1 ([[ROADMAP|ROADMAP.md]]; `DECISIONS.md`, U36 and
U40). The owner gave the go for all of them on 2026-12-10, with the instruction to write the pass
marks here before each step starts (`DECISIONS.md`, U42). Results: `reports/STEPS_1_TO_7.md`.

Rules for every step:

- The float64 reference on the processor comes first. An answer of the GPU must lie within its
  stated bound of it.
- The way the surface is formed is not altered (`DECISIONS.md`, U41). `src/mesh/surface.cpp`,
  `apps/service` and `apps/web` change only as far as step #1 needs for the type of the record.
- After each step the whole suite runs with MSVC and with clang-cl, and the format check runs.

##### #1. The provenance record

**What changes.** `PatchId` was three numbers in 16 bytes: `node` (64 bits), `face` (32) and
`instance` (32). It becomes one record of 64 bits, the tuple
`(surface_role, op_id, parent_a, parent_b)`, defined once in `include/fieldgeom/core/patch_id.h`.

| Field | Bits | Largest value | For a face of today |
|---|---|---|---|
| `surface_role` | 63 to 56 (8) | 255 | what kind of surface it is, see below |
| `op_id` | 55 to 36 (20) | 1,048,575 | the node that owns the surface (`node` before) |
| `parent_a` | 35 to 18 (18) | 262,143 | the node's own face number (`face` before), up to 262,142. The largest value says that the answer names no face, as 4,294,967,295 did before |
| `parent_b` | 17 to 0 (18) | 262,143 | the placement, an index into the program's instances (`instance` before) |

All bits zero means "no surface". Read as one whole number, records sort by role, then `op_id`,
then `parent_a`, then `parent_b`. In text and in JSON a record is 16 hexadecimal digits, because
a JSON number cannot hold 64 bits in every reader.

**Roles.** Values are fixed from now on. A value that is not listed is refused when read.

| Value | Name | State |
|---|---|---|
| 0 | `None` | no surface |
| 1 | `ImportedFace` | **in answers today:** a face of an imported STEP solid, in one occurrence |
| 2 | `PrimitiveFace` | **in answers today:** a face of a shape designed here (box, cylinder and so on) |
| 3 | `FeatureFace` | reserved for the feature layer of step 2c: a named face of a feature, `op_id` the feature. Not given out by the evaluator, which does not read features (step #6). A face of a feature is found from the leaf's record by name, as before |
| 16 | `SweptCut` | reserved, Phase 2 |
| 17 to 21 | `CuttingFlute`, `NonCenterCore`, `NeckRelief`, `Shank`, `HolderTaper` | reserved, the zones of a tool assembly (step #13) |
| 32 | `Blend` | reserved, M7 |

What the three numbers mean for a reserved role is fixed in that role's own step. The widths are
fixed now.

**The limits are new, and they are checked.** Before, a node id could be any 64-bit number and a
face or an occurrence any 32-bit number. Now a shape whose surfaces cannot all be named is refused
when it is compiled, with the diagnostic `identity.limit` that says which number is too large. It
is never cut short silently. The largest use in the tests is 37,391 occurrences, a seventh of the
limit.

**Where the record is formed.** In one function, `compile::patch_of`, from the leaf and its face
number. The reference, the GPU path, the formula path and the simulator all call it. On the GPU
itself the identity stays the compact pair it was (`solid`, `face`, 8 bytes in `brick::Answer`):
the device structures and the bricks are not changed, and the pair is turned into the record on
the host.

| # | Mark | Pass |
|---|---|---|
| 60 | Layout | A test pins the size (8 bytes), the alignment (8), the position and width of every field and the value of every role. It fails when any of them changes |
| 61 | Round trip | For 100,000 seeded tuples within the limits, and for the extremes of every field, packing and unpacking give the same tuple back, and so does the text form. A tuple outside the limits is refused, never cut short |
| 62 | Same bits everywhere | On the test models, at every point where the reference and the GPU path both answer with the same value's face, the two records are the same bits. A record of every role, the reserved ones included, goes through the text form and the service's JSON and comes back with the same bits |
| 63 | Limits | A shape with a leaf node id of 1,048,576, and one with 262,144 placed copies, are refused with `identity.limit`. One at the limit compiles |
| 64 | No regression | The whole suite passes with both compilers: face identity at 2,480 to 100,000 points per test model, 37,391 occurrences, the feature tests (a name survives a rebuild), and the surface tests. The surface of every test model in `tests/data/shape` has the same triangles, in the same order, as before the change |
| 65 | Clients | `fg probe --json`, the service's face description and the Python results carry the record. The page of the viewer builds and its tests pass with the type added and nothing else changed |

**Not in this step.** No role but 1 and 2 appears in an answer. Nothing is built for cuts, tools
or blends. Matching faces across a re-import stays as it was (`ARCHITECTURE.md`, section 9).

##### #2. Float32 and a part far from the origin

**What is checked, and what may change.** A point of the world reaches the GPU in float64. It is
moved into the frame of its brick, or of the design's own centre, in float64, and only then becomes
float32 (`brep/brick_kernel.h`, `prim/formula.h`). The step proves that this holds everywhere, at
+2,000 mm, and puts right whatever the test finds. The rounding of the move is a stated part of
the bound.

The same part is moved in two ways. **Placed:** a `Transform` above the solid moves it by
(+2,000, +2,000, +2,000) mm. **Written there:** every Cartesian point of the STEP text is shifted
by that much, so the solid's own numbers are large.

| # | Mark | Pass |
|---|---|---|
| 66 | Within the bound | Imported solids with planes, quadrics, B-spline edges and freeform faces, an assembly, and a design, each moved both ways where that applies. At every test point the GPU's answer lies within its stated bound of the float64 reference at the same moved point. One miss fails |
| 67 | The same as at the origin | Against the unmoved part at the unmoved point: the same status, the two values differ by no more than the two bounds together, and where both are certain of the side, the side is the same. The record names the same node and face, and the same occurrence under a one-to-one renaming (a `Transform` above a part renumbers its occurrences). Where two faces are equally near either may be named: the one that is named has to be found there by the reference of the unmoved part. For a part written at 2,000 mm the file's own numbers are rounded, and 8 steps of float64 there (1.8e-12 mm) are allowed for it |
| 68 | The widening is stated | The largest stated bound at +2,000 mm is reported beside the largest at the origin, per part. The move's own rounding is a term of the bound in the code, with the arithmetic that gives it |
| 69 | Nothing is rounded early | Two points 0.0001 mm apart at 2,000 mm give two different answers, each right. (In float32 the two points would be the same number: neighbours are 0.00012 mm apart there) |
| 69a | The check can fail | The far points rounded to float32 before the GPU sees them: answers leave their bound, and the test counts them |

##### #3. Directed rounding behind one trait, and a Linux build

| # | Mark | Pass |
|---|---|---|
| 70 | One header | `core/interval_math.h` gives `add`, `sub`, `mul`, `div` and `sqrt`, each returning a range `[lo, hi]` that contains the exact result, for float32 and float64. On the GPU it uses CUDA's directed-rounding functions. Elsewhere it rounds to nearest and steps one unit in the last place outward with `nextafter`. No other file calls a directed-rounding function, and a build check says so |
| 71 | The fallback is right | For 1,000,000 seeded pairs per operation and type, special values included: the range contains the exact result (checked with error-free sums and products, never with a wider type alone), and each end is at most one unit in the last place from the correctly rounded one |
| 72 | The GPU is right | The same seeded inputs on the GPU: the range contains the exact result, and it lies inside the fallback's range. Each end is the correctly rounded one |
| 73 | Nothing else moved | The GPU's answers against the float64 reference: 0 points outside their bound, in the whole suite. The same bits with MSVC and clang-cl where they were the same before |
| 74 | Linux | A preset without a GPU for Clang on Linux, and a workflow that builds it and runs the unit tests. `tools/build.ps1` is unchanged. **It cannot be run on this computer** (no Linux here): the first run is on the service after a push, and the report says so until then |

##### #4. Primitives without a seam

| # | Mark | Pass |
|---|---|---|
| 75 | Moved and turned | Each of the seven primitives, under 200 seeded rigid motions, turns about its own axis of symmetry among them: at the moved points the answers are those of the unmoved shape within the bounds, with the same side and the same face. Where two faces are equally near, on an edge and outside an edge that sticks out, the GPU may name either: the face it names has to be there, found by the reference within 0.005 mm of the nearest point. A build check refuses an inverse trigonometric function in every module that answers a point, and a planted one is seen |
| 76 | One description | The fingerprint and the equation (`fg fingerprint --equation`) of a design do not change when the design is moved or turned, nor when a shape with an axis of symmetry is turned about that axis |
| 77 | STEP seams | The same solid written with its seams elsewhere and in another frame gives the same answers within the bounds and the same fingerprint code, with the face rule of mark 75. The equation text of a solid from a file lists the file's own edges, seam edges among them: it has to be the same when the solid is only moved, and where a seam is written elsewhere the difference is counted and reported |

##### #5. `.shape.json`, version 1, frozen

| # | Mark | Pass |
|---|---|---|
| 78 | A published schema | `docs/specs/shape_v1.schema.json` describes version 1. Every shape file of the repository is valid against it (`tests/data/shape`, `tests/data/oracle`, `speedtest/parts`), and so is every good case of `tests/data/shape_cases`. The check is `tools/check_shape_schema.py`, run as a test |
| 79 | The version | The first member is `schema_version`, 1. A file with the earlier spelling, `fieldgeom_shape`, still reads as the same shape. Any other version is refused with a message that names the version this engine reads |
| 80 | Strict | Unknown members, unknown kinds, a string where a number belongs, and anything like an expression or a condition are refused, by the reader and by the schema. The members `profiles` and `revolves` and the kinds `profile2d`, `revolve` and `sweep` are refused as reserved, by name. One set of bad files, `tests/data/shape_cases`, is read by both: the reader refuses each with the code its name states, a node that is not used included, and the schema refuses each one whose fault a schema can see |
| 81 | The same bytes | Reading a canonical file and writing it gives the same bytes, for every shape file of `tests/data`, and writing twice gives the same bytes. The ten files of `speedtest/parts` keep the earlier spelling, because the programs of `speedtest/bin` were built before the freeze and read only that: for them, writing twice gives the same bytes |
| 82 | The promise | `docs/specs/SHAPE_FORMAT.md` says what version 1 is, what an engine does with a later version, and what may never change inside version 1 |

##### #20, first part. Shapes written in Python

| # | Mark | Pass |
|---|---|---|
| 83 | The same file | Two example shapes written again as Python scripts (`python/examples`), and every other shape file of `tests/data` without feature records rebuilt node by node through the same functions, give the bytes of the files the engine writes for them. Feature records are not written from Python in this part |
| 84 | Repeatable | The same script gives the same bytes on every run |
| 85 | The engine reads it | A shape saved from Python loads in the engine, and its distances at seeded points are those of the hand-written file, bit for bit |
| 86 | Parameters | A named parameter changed in the script changes the shape as its meaning says, measured through the engine |
| 87 | Mistakes are said | A shape the format cannot hold (a wrong number of sizes, an input that is not a shape, a name used twice for a parameter) is refused in Python with a message, before a file is written |

##### #6. The field apart from process data and motion

| # | Mark | Pass |
|---|---|---|
| 88 | A build check | The layering check refuses a process or motion term, or a header of a process or motion module, in the geometry modules (`core`, `graph`, `prim`, `brep`, `gpu`, `compile`, `eval`, `query`, `feature`, `mesh`, `boundary`, `io`, `step`). A test plants one and sees the check fail |
| 89 | `op_id` is not read | Two designs that differ only in their node ids give the same value, bound, gradient and status at every test point, bit for bit. Only the record differs |
| 90 | What an answer holds | A test pins the members of an answer: value, bound, gradient, record, status. Nothing about a tool, a tolerance of a scan, a speed or a time |

##### #7. Onboarding

| # | Mark | Pass |
|---|---|---|
| 91 | An example that runs | The README shows a small shape file and a Python example that loads, measures, simulates and saves a shape. A test runs the README's own text |
| 92 | The public files | `tools/fetch_test_corpora.ps1` fetches the public STEP files from their own sources and checks each against a SHA-256 in the repository. It redistributes nothing. Run here on the sets that can be fetched, with the count of files that matched |
| 93 | No licence | No `LICENSE` file and no licence statement is added (`OPEN_QUESTIONS.md`, C9) |
<!-- context:end -->

## Connections
- [[ROADMAP]] - `references` [EXTRACTED]
- [[Steps 1 to 7 and the first part of 20 pass marks]] - `contains` [EXTRACTED]
- [[reportsSTEPS_1_TO_7]] - `references` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Community_143