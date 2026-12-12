---
source_file: "docs/reports/STEPS_1_TO_7.md"
type: "document"
community: "Community 143"
location: "L1"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Community_143
---

# reports/STEPS_1_TO_7.md

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [docs/reports/STEPS_1_TO_7.md](vscode://file/C:/Users/3agamawy/fieldgeom/docs/reports/STEPS_1_TO_7.md) · 288 lines

Recent commits:

- 2026-12-11 · `7df99710b` · Documents: the report of Phase 1.5, and the steps added to the plan on 2026-12-11
- 2026-12-11 · `0749edafe` · Linux: the build runs on GitHub and passes, with the engine's own length of (x, y)
- 2026-12-11 · `1777200ea` · Phase 1 up to Gate 1: steps 1 to 7, shapes in Python, viewer sizes, five planned steps

### Full text

#### Steps #1 to #7 and the first part of #20: results

The marks are in [[specsSTEPS_1_TO_7|specs/STEPS_1_TO_7.md]]. Every number below was measured
on the development computer (i7-8700K, GTX 1080), through `tools/gentle.ps1`, on the days given.
Before the first step the whole suite passed with MSVC: 504 of 504 tests.

##### #1. The provenance record: built on 2026-12-10

**Implemented & Measured.** `PatchId` is one record of 64 bits,
`(surface_role, op_id, parent_a, parent_b)` in 8, 20, 18 and 18 bits
(`include/fieldgeom/core/patch_id.h`; `DECISIONS.md`, U43). It is formed in one function,
`compile::patch_of`.

| # | Mark | Result |
|---|---|---|
| 60 | Layout | **pass.** Size 8, alignment 8, every field's place and width and every role's value are pinned by `PatchId.TheLayoutIsPinned` and `EveryRoleKeepsItsValueAndItsName` |
| 61 | Round trip | **pass.** 100,000 seeded tuples and the extremes of every field come back, as bits and as text. A tuple outside the limits is refused |
| 62 | Same bits everywhere | **pass.** A record of each of the 11 roles goes through the text form and the JSON of the service and comes back with the same bits. The reference and the GPU path name the same record wherever they name the same face (the tests of step #2 below compare them at 46,000 points) |
| 63 | Limits | **pass.** A node id of 1,048,575 compiles and 1,048,576 is refused; 262,143 placements compile and 262,144 are refused, both with `identity.limit` |
| 64 | No regression | **pass.** MSVC: 515 of 515 tests, the 504 from before and 11 new. clang-cl ran with step #2: 520 of 520. The drawn surface of the seven examples in `tests/data/shape` has the same SHA-256 as before the change, with both compilers (`SurfaceGolden`) |
| 65 | Clients | **pass.** `fg probe` prints the record and `--json` carries it as `"provenance"`, and so do `fg simulate`, the service's face description and Python (`Result.patch`, `distances(..., faces=True)`). The viewer's page builds, its type check passes and 15 of 15 of its tests pass, with one optional type added and nothing else changed |

**What was not changed, on purpose.** The GPU's own structures and the bricks keep the compact
pair (`solid`, `face`) they had, and the host turns it into the record. The algorithm that forms
the surface is untouched: `src/mesh/surface.cpp` changed in one line, the key it sorts patches by.
After this report, on 2026-12-11, the owner asked for the sizes of a design in the viewer's panel
(`DECISIONS.md`, U48). That change is apart from steps #1 to #7. It adds to `apps/service/face.cpp`
and to the page, and leaves the forming of the surface as it is (`reports/VIEWER_FIXES.md`, last
section).
`FeatureFace` and the roles of cuts, tools and blends are reserved and not given out.

**New limits, for your review at GATE 1 (U43).** A node id up to 1,048,575, a face number up to
262,142, and 262,143 placements. Before, the record was 16 bytes and had no such limits. The
engine's own limit on placed solids is 200,000, below the record's. A record of 16 bytes would lift
them all, at twice the size.

##### #2. Float32 and a part far from the origin: checked on 2026-12-10

**Implemented & Measured.** Nothing of the engine had to change. A point reaches the GPU in
float64 and becomes float32 only in the frame of its brick (`brep/brick_kernel.h`, `lookup`) or of
its design (`prim/formula.h`, `Point`). The step adds the proof: `tests/far_from_origin_test.cpp`,
2,000 seeded points per part, the part at the origin against the same part 2,000 mm away along x,
y and z.

| Moved how | Parts | Points | Outside the bound (66) | Unlike the origin (67) | Another face, equally near |
|---|---|---|---|---|---|
| Written there: every point of the STEP text shifted | 8 solids: planes, quadrics, a torus, B-spline edges, freeform faces | 16,000 | 0 | 0 | 81, each found there by the reference |
| Placed: a `Transform` above it | the same 8, and 3 assemblies | 22,000 | 0 | 0 | 0 |
| Placed | 4 designs | 8,000 | 0 | 0 | 68, each found there |

- **Mark 68, the widening.** Wherever the GPU answers, its largest stated bound is the same at
  the origin and at 2,000 mm, for every part: between 0.000034 and 0.00078 mm. The bricks and the
  formulas work from their own centre. The float64 reference widens for a solid that is written
  there, from between 7e-13 and 3e-12 mm to 8e-11 mm, and so it does for a design, whose faces are
  worked out where it stands. For a placed solid it does not (1.6e-12 to 1.7e-12 mm). Two solids
  have larger bounds for other reasons, the same at both places: 0.00003 mm where a B-spline edge
  is fitted, and bound-only answers near one freeform face. The terms in the code:
  `64 * 2.3e-16 * (1 + reach)` and `64 * 2.3e-16 * norm(p)` in the reference
  (`src/brep/face_set_build.cpp`, `face_set.cpp`), and
  `10 * far * (orthonormality_error + 4e-16)` for a placed solid on the GPU
  (`brep/brick_scene.h`).
- **Mark 69, nothing is rounded early.** Two points 0.0001 mm apart that are one number in
  float32: the GPU's answers differ by 0.0000999 mm for a box (written there and placed) and by
  0.0000992 mm for a design. The reference gives 0.0001.
- **Mark 69a, the check can fail.** With the far points rounded to float32 first, 1,202 of 2,000
  answers leave their bound.
- Points the GPU left to the processor are the same at the origin and far: 247 of 2,000 for one
  freeform solid, 72 for each assembly, and all 2,000 for the design with a plane, a scale and an
  offset, which the GPU's formulas do not hold.

**Both compilers, steps #1 and #2 together.** MSVC: 520 of 520 tests. clang-cl: 520 of 520. The
format check passes on every C++ source file.

##### #3. Directed rounding behind one trait, and a Linux build: built on 2026-12-10

**Implemented & Measured.** `include/fieldgeom/core/interval_math.h` is the one place that rounds
outward, for float32 and float64 (`DECISIONS.md`, G60). `core/interval.h`, on which every bound of
the reference rests, calls it and gives the same bits as before.

| # | Mark | Result |
|---|---|---|
| 70 | One header | **pass.** `add`, `sub`, `mul`, `div`, `sqrt`, each a range `[lo, hi]`. The build check refuses a rounding call in any other file of the engine, and a second check plants one and sees it refused (`layering.sees_rounding`) |
| 71 | The fallback is right | **pass.** 1,000,000 seeded ranges per operation and type: 0 that do not hold the exact result, 0 with an end more than one float from the correctly rounded one. For division about 188,000 of them have a divisor across zero and give the whole line; for the root about 51,000 lie below zero and give nothing. The other 4.76 million in each type are checked against the exact result |
| 72 | The GPU is right | **pass,** after one fault was found and fixed. The same ranges on the GTX 1080: 0 that do not hold the exact result, 0 ends that are not the correctly rounded one, 0 ranges that reach outside the processor's |
| 73 | Nothing else moved | **pass.** The engine's interval gives the bits it gave before, and every earlier test passes on both compilers (below) |
| 74 | Linux | **pass, since 2026-12-11.** The preset `linux-clang` and `.github/workflows/linux.yml` build with Clang on Ubuntu without a GPU and run the tests on GitHub: 551 of 551. There is no Linux on this computer, so every run is there. What the first runs found is below |

**The first Linux runs of mark 74, 2026-12-11.** The build failed three times on things the
Windows compilers accept: a missing `<iterator>`, a JSON member without a name, a span of a STEP
value without a named type, and a header of `fg` called `features.h`, which hid the C library's
own. Then the tests ran, and the surfaces had other bits than on Windows. The cause was the C
library's function for the length of (x, y), which is not rounded alike everywhere. The engine now
takes `hypot2` of `core/vec.h`, a square root of a sum of squares, which IEEE 754 fixes: on
Windows the bits are those from before, measured on 1,800,000 pairs, and the stored digests pass
unchanged. The build check refuses the library's function from now on, and a planted fault shows
that it does (`DECISIONS.md`, G66). Two stored results still differ on Linux, for one cone each:
the Windows library's `tan` is one bit off the correctly rounded value for one, and its
`sin(atan(-1))` for the other. On Linux 24 of 25 models and 6 of 7 surfaces are held to the
Windows bits, and one model and one surface to Linux bits of their own (G67). A test of the
memory for bricks asked for GPU memory on a build without a GPU, and no longer does.

**The fault of mark 72.** The first run on the GPU gave a wrong range for every division whose
divisor holds zero: 187,142 of 1,000,000 in float64, 188,193 in float32. The GPU compiler had
dropped that branch without a word, because it asked the standard library for infinity, and such a
function is not marked for the GPU (`DECISIONS.md`, G61). The header now holds its own constants.
The engine's answers never went through this code: its GPU kernels do not use intervals yet.

**`tools/build.ps1` is unchanged.** The Linux preset is hidden on Windows.

**Both compilers, after step #3.** MSVC: 527 of 527 tests. clang-cl: 527 of 527. The format check
passes on all 213 C++ source files.

##### #4. Primitives without a seam: checked and fixed on 2026-12-10

**Implemented & Measured.** The answers had no seam: nothing had to change in the kernels. The
equation text of a design had one, and it is fixed (`DECISIONS.md`, G62). The test is
`tests/seam_free_test.cpp`, six checks. Numbers are from the GTX 1080 and the float64 reference.

| # | Mark | Result |
|---|---|---|
| 75 | Moved and turned | **pass.** Reference: each of the 7 primitives under 200 motions, 100 that put it elsewhere (up to 1,000 mm away) and 100 that turn it onto itself; 4,000 points each way. 0 answers unlike, 0 on the other side, 0 with another face, in 56,000 points. Largest difference: 0.00000000000039 mm put elsewhere, 0.000000000000036 mm turned onto itself. GPU: 2,000 points per primitive. 0 unlike, 0 on the other side, 0 with a wider bound than the 0.001 mm allowed, 0 faces that are not there. Another face that is equally near: 41 for the cone, on its two rims, 0 for the other six. Largest difference from the reference 0.00025 mm (the plane, 1,000 mm away), widest bound 0.00081 mm |
| 76 | One description | **pass,** after one fault was found and fixed. One design with every kind of shape, written in 3 ways and put in other places, and each primitive alone: 1,100 writings and places, 0 with another code, 0 with another equation. Before the fix 400 of the 1,100 had another equation, and 0 another code. The answers of the rewritten design: 10,000 points, 0 unlike and 0 on the other side, for the reference (largest difference 0.000000000000076 mm) and for the GPU against its own answers for the first writing (largest difference 0.00006 mm) |
| 77 | STEP seams | **pass.** 16 files with round faces, each with every seam elsewhere 5 times and then in another frame as well. 0 of 240 codes differ. 2,500 points per file each way: 0 unlike, 0 on the other side, 0 faces that are not there. Largest difference 0.000000000000014 mm with the seams elsewhere, 0.000000000077 mm in another frame. Another face that is equally near: 52 and 872 for the piece of a torus, 24 for the bracket in another frame, 0 for the rest. Two pairs of files for one solid, with a seam edge and without: the same code, and 4,000 points each with a difference of 0 mm |

**The fault of mark 76.** A round shape whose axis leans was written through its own x and y
directions, and those turn when the shape is turned about its axis. A box turned a quarter with two
sizes changed over, and a cone written from its other end, also gave another text. The points and
the code were the same each time: only the text followed the writing. Shapes along the axes keep the
text they had before.

**What the equation of a file still follows.** The equation of a solid from a STEP file lists the
file's edges, and a seam edge is one of them. It is the same text when the solid is only moved: 0 of
80 differ. With the seams written elsewhere it differs for 4 of the 16 files, all 5 times each (two
whole spheres, a sphere with a flat, a whole torus). The code and the answers do not differ for
them. This is stated, not fixed (G62).

**Two faces equally near.** Outside an edge that sticks out, both faces are at the same distance,
and rounding picks one. The test accepts another face only when the reference finds it within
0.005 mm of the nearest point (G63).

**The GPU can be surer than the reference.** At 7 of 10,000 points of the design the GPU gave a
certified distance where the reference gives a bound only, up to 0.44 mm apart, and the reference's
bound holds for each. That is the exact distance for designs on the GPU, built in step 5. So the
GPU's answers for a rewritten design are held against the GPU's answers for the first writing.

**A build check, new.** No module that answers a point calls an inverse trigonometric function
(`tools/check_layering.cmake`): 0 such calls today in core, graph, prim, compile, eval, query and
gpu. In brep three files read the angles a file gives, when a face is set up, checked or drawn, and
only those may. A planted call is refused (`layering.sees_angles`).

**Both compilers, after step #4.** MSVC: 536 of 536 tests. clang-cl: 536 of 536. The format check
passes on all 214 C++ source files.

##### #5. The shape file, version 1, frozen: built on 2026-12-10

**Implemented & Measured.** The first member of a shape file is `schema_version`, 1. The schema is
`docs/specs/shape_v1.schema.json`, and what the version promises is in `docs/specs/SHAPE_FORMAT.md`
(`DECISIONS.md`, U44). The tests are `tests/shape_v1_test.cpp` and the ctest `shape.schema`.

| # | Mark | Result |
|---|---|---|
| 78 | A published schema | **pass.** 30 of 30 shape files of the repository are valid against it (7 in `tests/data/shape`, 13 in `tests/data/oracle`, 10 in `speedtest/parts`), and 8 of 8 good cases. The checker is `tools/check_shape_schema.py`, plain Python with no package, run as a test |
| 79 | The version | **pass.** The writer puts `schema_version` first. A file with the earlier spelling reads as the same shape. Version 2 is refused, and the message names version 1. A file with both spellings is refused |
| 80 | Strict | **pass.** 62 bad files, one fault each: the reader refuses every one with the code its name states, and reads none of it. The schema refuses 53 of them. The other 9 hold faults a schema cannot follow (an id used twice, a reference that leads nowhere, a loop), and it finds them valid, as planned. `profiles`, `revolves`, `profile2d`, `revolve` and `sweep` are refused as reserved, with the name in the message |
| 81 | The same bytes | **pass.** 20 of 20 files of `tests/data` read and written give the same bytes. The 10 files of `speedtest/parts` written twice give the same bytes |
| 82 | The promise | **written.** `SHAPE_FORMAT.md`: what version 1 is, what the reader does with another version, and what may never change inside version 1 |

**What changed in the engine.** The reader takes `schema_version` or the earlier
`fieldgeom_shape`, and refuses both together. It reads version 1 and no other. It checks every
node, also one that the shape does not use: before, a faulty node outside the shape was read
without a word. Reserved names have their own code, `shape.reserved`. The writer writes
`schema_version`.

**The stored files were rewritten once.** The 20 files of `tests/data/shape` and
`tests/data/oracle` now hold the new key. 16 changed in that key alone. 4 had been written by hand
and are in the writer's own form now: `15.0` became `15`, an empty parameter list is written, a
face number of 1 is left out. Each of the 20 has the same fingerprint code before and after.

**Not changed, on purpose.** The 10 files of `speedtest/parts` keep the earlier spelling: the
programs in `speedtest/bin` were built before the freeze and read only that. No expression, no
condition and no loop entered the format: a file holds numbers and references only.

**The older check of damaged files, with the stricter reader.** Of 20,000 copies of one shape file
with one random damage each, 19,650 are refused with a reason and 350 read as a whole shape, 199
of them a different one, such as another number. Before the step: 19,645, 355 and 211.

##### #20, first part. Shapes written in Python: built on 2026-12-10

**Implemented & Measured.** `python/fieldgeom/shapes.py`: a `Design` with the seven basic shapes
(plane, sphere, box, cylinder, capsule, cone, torus), `move`, `turn`, `place`, `scale` and
`offset`, `union`, `intersection`, `difference` and `complement` (also as `|`, `&`, `-` and `~`), named
parameters, and `save`. It writes the file itself, in plain Python, and needs neither the engine
nor numpy. The test is `python/test_shapes.py` (ctest `python.shapes`).

| # | Mark | Result |
|---|---|---|
| 83 | The same file | **pass.** Two example scripts (`python/examples`) give the bytes of the stored files. 17 files of `tests/data` rebuilt node by node through the same functions give the same bytes. 3 files with feature records are left out, as the mark says |
| 84 | Repeatable | **pass.** One script run 3 times in new processes, each with another hash seed: the same bytes |
| 85 | The engine reads it | **pass.** 12,000 points, each asked twice: the distances, bounds and faces of the file from Python are those of the hand-written file, bit for bit |
| 86 | Parameters | **pass.** A hole of 10 mm and of 12.5 mm: the wall is 5 and 6.25 mm from the axis. The parameter changed by name in the engine gives, at 2,000 points, the distances of the file written anew, bit for bit. A rod along z turned a quarter about x lies along y: three distances are right within their bounds |
| 87 | Mistakes are said | **pass.** 20 mistakes, each refused in Python with a message, and no file written: a wrong number of sizes, an input that is no shape, a parameter name used twice, arithmetic on a parameter, a size that is no number among them |

Each of 24 texts written from Python is valid against the schema of step #5.

**Where the format lives.** The Python module writes the file itself, so the format is written in
two places: the engine's writer and this module. What keeps them one format is the test: the same
bytes for 17 files, and the published schema for every text (`DECISIONS.md`, G64).

**Not in this part.** Features, datums, imported solids, profiles and revolves: the rest of step
#20, in Phase 3.

##### #6. The field apart from process data and motion: built on 2026-12-10

**Implemented & Measured.** No engine code changed: the field already held geometry alone. The
step adds the rule to the build check and the proof to the tests (`tools/check_layering.cmake`,
`tests/field_apart_test.cpp`; `DECISIONS.md`, G65).

| # | Mark | Result |
|---|---|---|
| 88 | A build check | **pass.** The module names `process` and `motion` are held for Phase 2. No geometry module may include a header of either, and none may hold one of their terms (a feed rate, a spindle speed, a velocity, an acceleration, a jerk, a toolpath, G-code, a dwell, a time step), in code or in a comment. Geometry here is 13 modules: `core`, `graph`, `prim`, `brep`, `gpu`, `compile`, `eval`, `query`, `feature`, `mesh`, `boundary`, `io`, `step`. Today's sources pass. Two planted faults are each refused (`layering.sees_process`, `layering.sees_terms`) |
| 89 | `op_id` is not read | **pass.** 6 designs, each rebuilt with other node ids, in two orders: at 24,000 points 0 have another value, bound, direction or status, bit for bit, on the reference, and 0 of 24,000 on the GPU. The record names the same face of the same node under its new id at every point: 23,955 records differ, and 45 name a node that kept its id by chance |
| 90 | What an answer holds | **pass.** A test pins the five members of an answer: value, bound, direction, record, status, in 56 bytes. A sixth member does not compile |

**What "motion" means here.** The shape of a tool and the places it takes are geometry, and those
words are free. A speed, an acceleration and anything with time in it are not.

##### #7. Onboarding: built on 2026-12-10

| # | Mark | Result |
|---|---|---|
| 91 | An example that runs | **pass.** The README shows a shape file and a Python example that loads it, measures three points, simulates a tool down the hole, and saves a new shape with the helper of #20. A test runs the README's own text (`python/test_readme.py`, ctest `python.readme`): the distances are 5, -5 and 14 mm within the stated bound, the tool stays clear, the saved file loads with its parameter, and the shape file in the README is the stored example to the byte |
| 92 | The public files | **pass.** `tools/fetch_test_corpora.ps1` fetches the public STEP files from their own sources and keeps a file only when its SHA-256 is the one in `tools/test_corpora.sha256`. Run on 2026-12-10 into an empty folder: 1,596 of 1,596 files fetched and matched (1,496 BenchCAD, 33 NIST, 63 SolidCraft, 4 STEPcode). The copies this project measured with: 1,596 of 1,596 match as well. Nothing is redistributed: the repository holds hashes and addresses only |
| 93 | No licence | **pass.** No `LICENSE` file and no licence statement was added (`OPEN_QUESTIONS.md`, C9) |

**What the script does by default.** It fetches NIST, STEPcode and SolidCraft. BenchCAD, 1,496
files, comes only when asked for (`-Sets benchcad`). `-CheckOnly` checks what is there and fetches
nothing. Each owner's terms are named in the script's header, and the script changes none of
them.

##### Both compilers, on the final tree: 2026-12-11

| Run | Result |
|---|---|
| MSVC, full suite, after #5 alone | 544 of 544 tests |
| clang-cl, full suite, with #5, #20, #6 and #7 | 549 of 549 tests |
| MSVC, full suite, with #5, #20, #6 and #7 | 549 of 549 tests |
| Format check | passes on all 214 C++ source files |

The rule was a full run on both compilers after each step. For steps #1 to #4 that is what was
done. For #5 the MSVC run finished and the clang-cl run was stopped part-way, when the owner asked
for the web viewer. The steps after it add tests, Python and a build check and change no engine
source, so their own tests were run on MSVC one by one, and then both compilers ran once on the
final tree. The suite went from 504 tests before step #1 to 549.

**On the GPU** (GTX 1080), in these steps: the record of step #1 named alike by the processor and
the GPU at 46,000 points; 0 of 46,000 answers outside their bound 2,000 mm from the origin (#2); 0
wrong ranges in 9.5 million for the rounding header (#3); 0 of 14,000 answers unlike when a
primitive is moved or turned onto itself, and 0 of 10,000 for a rewritten design (#4); 0 of 24,000
answers changed by other node ids (#6).

##### What waits for the owner at GATE 1

- **The review of Phase 1 itself.** Nothing of Phase 1.5 starts before it. Later the same day, on
  2026-12-11, the owner ordered Phase 1.5 built. That order is read as this gate passed
  (`DECISIONS.md`, U51; `reports/PHASE_1_5.md`). The review itself is still the owner's to give.
- **Two items of P6 and the drawing of flat faces** (`OPEN_QUESTIONS.md`, A11).
- **The Linux build of step #3** ran on GitHub on 2026-12-11 and passes, 551 of 551 tests. Open
  with it: whether the engine gets a trigonometry of its own, so that the two results with Linux
  bits of their own have the same bits everywhere (`OPEN_QUESTIONS.md`, section B).
- **Nothing of these steps is committed or pushed.** That waits for the owner's word.
- **Answered on 2026-12-11:** the record of step #1 stays 64 bits for now (U46), and the licence
  is dropped (U45). The promise of the shape format (U44) was explained, and no change was asked.
- **Smaller things:** one explainer page still shows the earlier spelling of the version member,
  which still reads (`docs/interactives/w12-step2.html`). Two of the nine sources could not be
  fetched by a program (`refs/MISSING.md`). The order of the added steps in Phases 2 to 4 is a
  proposal (B17).

##### Every file changed or added in these steps

**Changed, 54 files:** `CMakePresets.json`, `README.md`, `apps/fg/probe.cpp`, `apps/fg/simulate.cpp`, `apps/fg/view_slices.cpp`, `apps/service/face.cpp`, `apps/web/src/data.ts`, `bench/face_work.cpp`, `cmake/FgCuda.cmake`, `docs/ARCHITECTURE.md`, `docs/DECISIONS.md`, `docs/OPEN_QUESTIONS.md`, `docs/ROADMAP.md`, `docs/TASKS.md`, `include/fieldgeom/api/scene.h`, `include/fieldgeom/brep/face_set.h`, `include/fieldgeom/compile/program.h`, `include/fieldgeom/core/interval.h`, `include/fieldgeom/eval/evaluator.h`, `include/fieldgeom/graph/graph.h`, `include/fieldgeom/graph/shape.h`, `python/CMakeLists.txt`, `python/fieldgeom/__init__.py`, `python/native.cpp`, `python/test_fieldgeom.py`, `src/api/formula_evaluator.cpp`, `src/api/gpu_evaluator.cpp`, `src/api/scene.cpp`, `src/api/simulator.cpp`, `src/brep/face_set.cpp`, `src/brep/face_set_build.cpp`, `src/brep/fingerprint_text.cpp`, `src/brep/patch_pieces.cpp`, `src/compile/compile.cpp`, `src/eval/reference.cpp`, `src/feature/check.cpp`, `src/gpu/brick_engine.cu`, `src/gpu/brick_engine_none.cpp`, `src/graph/fingerprint.cpp`, `src/graph/graph.cpp`, `src/graph/shape.cpp`, `src/mesh/faces.cpp`, `src/mesh/surface.cpp`, `tests/CMakeLists.txt`, `tests/api_test.cpp`, `tests/assembly_test.cpp`, `tests/cli_test.cpp`, `tests/determinism_test.cpp`, `tests/eval_test.cpp`, `tests/feature_test.cpp`, `tests/service_test.cpp`, `tests/shape_test.cpp`, `tests/solid_leaf_test.cpp`, `tools/check_layering.cmake`.

**Changed, the 20 stored shape files** (rewritten once with the new key, step #5): every
`.shape.json` in `tests/data/shape` and `tests/data/oracle`.

**Added, 27 files:** `.github/workflows/linux.yml`, `docs/reports/STEPS_1_TO_7.md`, `docs/specs/SHAPE_FORMAT.md`, `docs/specs/STEPS_1_TO_7.md`, `docs/specs/shape_v1.schema.json`, `include/fieldgeom/core/interval_math.h`, `include/fieldgeom/core/patch_id.h`, `include/fieldgeom/gpu/interval_probe.h`, `python/examples/block_with_hole.py`, `python/examples/one_of_everything.py`, `python/fieldgeom/shapes.py`, `python/test_readme.py`, `python/test_shapes.py`, `tests/data/layering/angles/src/prim/planted.cpp`, `tests/data/layering/process/src/eval/planted.cpp`, `tests/data/layering/rounding/src/brep/planted.cpp`, `tests/data/layering/terms/src/eval/planted.cpp`, `tests/far_from_origin_test.cpp`, `tests/field_apart_test.cpp`, `tests/interval_math_test.cpp`, `tests/patch_id_test.cpp`, `tests/seam_free_test.cpp`, `tests/shape_v1_test.cpp`, `tests/surface_golden_test.cpp`, `tools/check_shape_schema.py`, `tools/fetch_test_corpora.ps1`, `tools/test_corpora.sha256`.

**Added, the 70 case files of step #5:** `tests/data/shape_cases/good` (8),
`tests/data/shape_cases/refused` (53) and `tests/data/shape_cases/refused_by_reader` (9).
<!-- context:end -->

## Connections
- [[ROADMAP]] - `references` [EXTRACTED]
- [[Steps 1 to 7 and the first part of 20 results]] - `contains` [EXTRACTED]
- [[specsSTEPS_1_TO_7]] - `references` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Community_143