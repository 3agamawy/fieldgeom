---
source_file: "docs/TASKS.md"
type: "document"
community: "Community 84"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Community_84
---

# docs/TASKS.md

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [docs/TASKS.md](vscode://file/C:/Users/3agamawy/fieldgeom/docs/TASKS.md) · 382 lines

Recent commits:

- 2026-12-11 · `1777200ea` · Phase 1 up to Gate 1: steps 1 to 7, shapes in Python, viewer sizes, five planned steps
- 2026-12-10 · `98917dd85` · docs: STEP export and cutting force planned, first part of the Python layer moved to Phase 1
- 2026-12-10 · `f8f420666` · docs: one roadmap of phases and steps, new sources in the one list
- 2026-12-10 · `af03dae94` · docs: engineering roadmap of 22 items, where fieldgeom sits, references
- 2026-12-10 · `96a9aa885` · docs: the reports of P6 and of the viewer's marks (P4)
- 2026-12-10 · `49b538ba9` · docs: decisions G52 to G55, and the options of P6 items 1 and 4
- 2026-12-09 · `d2d05e375` · gentle: allow up to 10 GB, still never more than free memory less 3 GB
- 2026-12-09 · `f8ccd8241` · Docs: the viewer fixes' report, task list, runbook and P4 spec
- 2026-12-08 · `bfaa854ab` · docs: P4 web viewer, what it must do and its pass marks
- 2026-12-08 · `063fe9524` · README: touching and overlapping solids, simulations, Python. A7 kept as a question for P6
- and 40 earlier

### Full text

#### Task list

Status of the work authorized by `PROJECT_BRIEF.md` (version 2, STEP first).
Legend: `[x]` done, `[~]` in progress, `[ ]` not started, `[!]` blocked or needs the user.

**Current state (2026-12-03): step 1 is done. Stopped at GATE S1 (hard).** P1 passes its twelve
criteria (`reports/P1.md`), and `fg view` has written a page for each of the 37 public files under
`out/view/` (start at `out/view/index.html`). Nothing of step 2 has been started, and nothing will
be until you say explicitly to start step 2.

**2026-12-04:** your first two STEP files are in `samples/step/`. Both were read without an error,
and their views are among the pages under `out/view/` (39 files now). They are private and secret:
the files and everything made from them stay on this computer only (`DECISIONS.md`, U16; `samples/`
and `out/` are ignored by git). Still stopped at GATE S1.

**2026-12-04, from your check of the views:** on the index page a file that holds no solid is now
called "no solid" instead of "failed" (`DECISIONS.md`, U17). "Partly" means that the solid is
complete and that other content of the file was reported and not converted. Neither is a failed
test: all 184 tests pass with both compilers. Still stopped at GATE S1.

**Current state (2026-12-05): GATE S1 is open and step 2 has started** (`DECISIONS.md`, U18 to
U20). The agreed scope is in `specs/P2.md`, and you confirmed pass criteria 23 to 29 the same day
(U21). The paragraphs above that say "stopped at GATE S1" are history.

**2026-12-05, later: part 2a is done** (`reports/P2.md`). An imported file is now a field: `fg
probe` answers at a point, `fg view` shows slices through the field, and assemblies are placed.
Criteria 1 to 18 and 20 to 22 pass. The Python bindings (19) are not built, as `COST_PLAN.md` says.
The check against real files found two defects, both fixed with a test (`DECISIONS.md`, F5 and
F6).

**2026-12-05, later still: part 2b is done** (`reports/P2.md`, "Part 2b"). A shape can be written
as a file without any STEP: `fg probe` and `fg view` take a shape file as they take a STEP file.
Criteria 23 and 24 pass on both compilers.

**2026-12-05, last: part 2c is done** (`reports/P2.md`, "Part 2c"). A shape file can say what its
geometry is: features with named faces, datums, and a state for every feature that is worked out
from the field after every edit. Edits are commands with undo. `fg features` shows it, and `--set`
tries an edit by hand. Criteria 25 to 29 pass on both compilers. **Stopped here for your go on part
2d**, the B-spline edge curves, which have their own gate (`DECISIONS.md`, U20).

**2026-12-06: part 2d is done** (`reports/P2.md`, "Part 2d"; you started it that day,
`DECISIONS.md`, U22). A face whose edges are B-spline curves, hyperbolas or parabolas is evaluated
like any other, on all five surfaces. Criteria 30 to 35 pass on both compilers. On the 1,588
public files the certified points went from 81.8% to 90.3%, and no file lost one. The public
files found two defects, both fixed with a test (`DECISIONS.md`, E9 and E13). Then the outside
check against Open CASCADE ran (A5) and two fixes followed (E16, E17).

**2026-12-06, later: step 3 is built** (`reports/STEP3.md`). Shape files are drawn as a shaded part.
After your first use the controls of the slice changed (`DECISIONS.md`, V5 and V6): a "Field"
button, a "Cross-section" button whose cut no longer follows the camera, and a left column that
scrolls as one piece. You gave your go on step 4 the same day. The targets of criterion 38 are open.

**2026-12-07: step 4, the GPU speed check, is measured** (`reports/STEP4.md`). Correct and precise:
pass. Speed with everything counted: 1.9x to 3.6x on scattered points and 1.7x to 27.8x on slices,
against all 12 threads.

**2026-12-07, later: step 5, the engine on the GPU** (`DECISIONS.md`, U25; `reports/STEP5.md`).
Stage 1 is built: preparing a part takes 0.26 to 1.6 s on the GPU (7 to 63 s before). **Stopped here
to show you that number, as agreed, before stage 2.**

**2026-12-10: P6 has ended and is on GitHub** (`reports/P6.md`). Its items 2 and 3 are open
(`OPEN_QUESTIONS.md`, A11). The viewer has switches that show and hide parts and faces. Next is your
review of Phase 1 (GATE 1). **The same day you added 22 steps to the plan** (`ROADMAP.md`;
`DECISIONS.md`, U34 and U35), with the approaches that are ruled out (X1 to X8) and the sources they
draw on (`REFERENCES.md`). None of the 22 is started. **Your answers of that day:** steps #1 to #7
run before GATE 1 (U36), the first part of #20 runs with them, after #5 (U40), the licence is set aside (U37), and the nine sources you named are to be
read (`OPEN_QUESTIONS.md`, D4): seven are read, and two could not be fetched by a program
(`refs/MISSING.md`). **And your word that the roadmap is the project's one plan, not a part beside
it** (U38): the 22 steps now stand in the phase lists below, each in its place, and `ROADMAP.md`
holds every phase and step, the brief's and the added ones. Nothing that was in the plan before is
dropped. **And your "yes to both"** (U39) to the two points that went against the brief
(`OPEN_QUESTIONS.md`, C8): STEP export (step #22, Phase 4) and cutting force, wall deflection and
chatter (second half of step #17, Phase 2) are planned, and brief section 6 is changed to say so.

- [x] Confirm pass criteria 23 to 29
- [x] 2a. P2 slimmed, with slices (`reports/P2.md`)
- [x] 2b. Fields without STEP (`reports/P2.md`, "Part 2b")
- [x] 2c. Feature layer (`reports/P2.md`, "Part 2c")
- [x] Confirm pass criteria 30 to 35
- [x] 2d. Edges on B-spline curves, hyperbolas and parabolas (`reports/P2.md`, "Part 2d")
- [x] Pass criteria 36 to 39 for step 3 (`specs/P2.md`, section 13)
- [x] Step 3: finish the view. Started and built on 2026-12-06 (`DECISIONS.md`, U23; report:
  `reports/STEP3.md`). Criteria 36, 37 and 39 pass
- [!] Criterion 38: the speed on the largest file is measured. You set the targets
- [x] Step 4, the GPU speed check (`specs/STEP4.md`, `reports/STEP4.md`). Marks 40 and 41 pass
- [x] Step 5, stage 1: preparing a part on the GPU
- [x] Step 5, stage 2: simulations scored on the GPU, almost no leftover points (`reports/STEP5.md`)
- [x] Step 5, stage 3: `fg view` and `fg probe` use the GPU, with every solid of a file
      (`reports/STEP5.md`)
- [x] The fingerprint of a part (U30, U31): `fg fingerprint` gives its field equation and a code.
  All four marks pass (`reports/FINGERPRINT.md`)
- [x] A part designed here as one formula, in `fg fingerprint` and `fg view` (U32)
- [x] Review of step 5, all three stages, on 2026-12-07 (`reports/STEP5.md`, "Review"). The
  numbers hold against the logs. One stated error was too small by a file's gap and is corrected
  (`DECISIONS.md`, G31), two gaps in the tests are closed, four sentences said more than was
  measured

Next, in this order. You said "that is fine" to the three on 2026-12-07. The pass marks of each
are confirmed with you before it starts, and each ends with a stop to show the result:

- [x] 1. Parts designed here: exact distances, and on the GPU (`reports/DESIGNS.md`).
  A fixture that the engine makes is such a design, never a STEP solid (B14). Through a table of
  faces, edges and corners worked out from the formula (U33)
  - [x] A test file with gaps: `box_displaced_vertex.stp` now goes through the GPU tests, which
    fail at all 5,000 points when the old mistake (G31) is put back
- [x] 2. Small changes, with a fixture: only what changed is prepared again. With it, simulations
  that an AI can call, with an engine that stays loaded (B15). All three marks passed on 2026-12-08
  (`reports/SIMULATE.md`), and the three of the last 1% too (`reports/FORMULA.md`)
  - [x] First, agreed on 2026-12-07: the raw formula of a design runs on the GPU and answers what it
    is certain of. Measured against the table: ready in under 1 ms, 0 wrong (`reports/FORMULA.md`)
  - [x] The engine asks the formula first. The table is only made where exact distances are needed
    and the formula is not certain (`reports/RACE.md`)
  - [x] The last 1% of the distances without the table, and the two weak spots: `milled_part` is
    slower by its formula, and `18-hole-features` has many unsure places
  - [x] Simulations as a job of the engine, from Python and as `fg simulate`
  - [x] Look at this with it: where surfaces that touch leave a doubt, give up only the area around
    that spot and keep the rest of the table, instead of refusing all of it
- [x] 3. Freeform faces, on the processor (2026-12-08, `reports/FREEFORM.md`). The three marks are
  passed, the third one after the next item
- [x] Solids that touch themselves, outlines written the wrong way round, and coils that overlap
  (2026-12-08, `OPEN_QUESTIONS.md`, A7 and A10). Points without a side on the BenchCAD edit set: from
  4.96% to 0.20%

Proposed in the review, not agreed:

- [ ] An engine without a GPU answers from the bricks on the processor (B16). No date
- [ ] Speed: what the measurements point to (`reports/STEP5.md`, "Where the time goes")
- [ ] A time limit for the second look on the GPU

Set aside on 2026-12-07, for later (details: `OPEN_QUESTIONS.md`, B13):

- [ ] Memory for the largest parts, and a real test on several GPUs
- [ ] One identity for a part, whether it was designed here or came as STEP. Due before the CAD layer
- [ ] The one formula for STEP files, worked out from the faces
- [x] A fillet that Open CASCADE writes with its outline the wrong way round: corrected with a
  warning since 2026-12-08, on your word (`DECISIONS.md`, G45)

**Order and scope follow `COST_PLAN.md`:** step 1 (P1 plus the edge view), then the hard GATE S1,
where you check the views and `samples/step/` before anything of step 2 starts. Where it differs
from the Phase 1 list below, `COST_PLAN.md` wins.

**Current state (2026-12-11): steps #1 to #7 and the first part of #20 are built. Stopped at GATE
1.** Marks 60 to 93 pass, except mark 74, the Linux build, which is written and has never run
(`reports/STEPS_1_TO_7.md`). All 549 tests pass with both compilers. The three ways to form the
surface are kept as they are for step #8 (U41): the surface code changed in two lines, for the
record of step #1. Your answers of 2026-12-11: the record stays 64 bits for now (U46), and the
licence is dropped (U45). Nothing of these steps is committed or pushed. Nothing of Phase 1.5 is
started, and nothing will be until you approve Phase 1. **On 2026-12-11 you added two steps to
Phase 1.5** (U47): #23, round features recognised on an imported part, and #24, edits of a
recognised feature as field operations with undo. Both are planned. Their draft pass marks and
five questions for you are in `specs/STEPS_23_24.md`. **The same day, at your word (U48), the viewer's panel
got the sizes of a design under a click** (`reports/VIEWER_FIXES.md`, last section): service tests 16 of 16
with both compilers. Changing a size from the page is not built: **you put it into the plan the same
day, as steps #25 to #27 of Phase 1.5** (U49), with the viewer's other missing controls, a
parameter change evaluated in place, and a mark on results that an edit made stale. All three are
planned.

##### Waiting on you

- [x] GATE S1: step 2 started on 2026-12-05
- [x] Open CASCADE in tests only (A5): run on 2026-12-06 on the BenchCAD edit set, 19
  disagreements in 26,956,671 points, all Open CASCADE's (`reports/P2.md`, "After part 2d")
- [x] Loose bounds on the mid-plane of the cross-hole model (A9): fixed 2026-12-06 (E16)
- [x] "Certified" with the side open, up to 39.5 mm: fixed 2026-12-06 (E17)
- [x] For later, by your word of 2026-12-08: run the check for a surface that passes through itself on
  every solid, and not only on those with freeform faces (A7)? Decided on 2026-12-09: every solid,
  the old way kept as `--overlap-check freeform` (P6, item 4)
- [x] 62 BenchCAD files that our reader refused as not closed (A10): 61 are read since 2026-12-08
- [~] Real STEP files in `samples/step/` (question A1). Two of yours arrived on 2026-12-04 and read
  without an error. Still wanted: a part with freeform surfaces
- [!] Which CAD systems and exporters your customers use (A2). Your two files name one system
- [x] CUDA (B1): approved and unpacked on 2026-12-06
- [x] Node.js (B2): approved and unpacked to `D:\node-v26.14.0` on 2026-12-08
- [!] GATE 1: your review of Phase 1, reached on 2026-12-11 (`reports/STEPS_1_TO_7.md`, "What
  waits for the owner at GATE 1")
- [!] Two items of P6 and the drawing of flat faces (A11)
- [!] Your word to commit and push steps #1 to #7 and the first part of #20. The Linux build of
  step #3 runs for the first time on GitHub after that push
- [x] The width of the provenance record (U43): answered on 2026-12-11, 64 bits stay for now (U46)
- [x] The licence (C9): dropped by you on 2026-12-11 (U45)
- [!] Steps #23 and #24 (U47): the draft pass marks, and five questions: where the true list of
  features comes from, the values for precision and recall, what happens to an edit that reaches
  a neighbour, how an edited part is saved, and the width of the record (`specs/STEPS_23_24.md`).
  Not needed before GATE 1

None of these blocks P1 or P2.

##### Brief section 0: first actions

- [x] 0a. Brief placed and verified, earlier versions archived, `CLAUDE.md` updated
- [x] 0b. `docs/ENVIRONMENT.md`: Node and npm are not installed. Nothing was installed
- [x] 0c. `.gitignore` covers `docs/refs/*.pdf` and `samples/`. `samples/step/` is empty
- [x] 0d. Reading (brief section 11): Hasegawa and Kabaldin read; Barbier and Hart retrieved and
  read; five papers still missing after one retry (four since 2026-12-04, when Saye 2015 was
  found); three of the eleven priority papers re-read in
  depth, the rest reviewed through notes; nine papers added
- [x] 0e. Documents of section 9 revised

##### Brief section 9: deliverables

- [x] 1. `docs/ARCHITECTURE.md`: face-set leaf, engine and app split, service, jobs, commands,
  project model, importers, web stack, where the GPU runs, product readiness
- [x] 2. `docs/PRODUCT_ROADMAP.md`
- [x] 3. `docs/specs/P1.md`, `docs/specs/P2.md`, `docs/specs/C1.md` (the old M1 text), test plan
- [x] 4. `docs/TASKS.md`, `docs/DECISIONS.md`, `docs/OPEN_QUESTIONS.md`

##### Phase 1: STEP in, SDF engine, see it

- [x] P0. Repository, build, test runner, benchmark harness (was M0)
- [x] P1. STEP reader (`specs/P1.md`). Report: `reports/P1.md`
  - [x] P1.0 Verify the public format sources and the terms of public sample files. Entity table
    checked against four public schema files: 135 entities, no mismatch
  - [x] P1.1 Core additions (vectors, frames, diagnostics, job context), B-rep data model, byte
    sources. The importer interface itself comes with the reader (P1.6)
  - [x] P1.2 Exchange-file parser, tests first
  - [x] P1.3 Damaged-input and random-corruption tests
  - [x] P1.4 Test-file generator and the generated models (38 files)
  - [x] P1.5 Units and contexts
  - [x] P1.6 Geometry and topology into `brep::Model`. B-spline edge curves are read as data for
    drawing and measuring. B-spline surfaces wait for P5
  - [x] P1.7 Validation and measured tolerance
  - [x] P1.8 Assemblies
  - [x] P1.9 Census, accounting, diagnostics
  - [x] P1.10 Engine facade, importer registry, import as a job
  - [x] P1.11 `fg inspect` and its stored reports, with bounding boxes in mm
  - [x] P1.12 Real files: the 37 public files and, since 2026-12-04, two of yours
  - [x] P1.13 `fg view`: 3D edge outline beside the inspect report (`COST_PLAN.md`, "The view")
- [!] GATE S1 (hard). You check the views and `samples/step/`. Step 2 starts only when you say so
- [~] P2. B-rep to field, CPU float64 reference (`specs/P2.md`), slimmed per `COST_PLAN.md`, with
  the slice layers of the view
  - [x] 2a. Kernels, face sets, sign, tolerance, bound-only faces, hierarchy, assemblies as one
    scene, jobs for loading and evaluating, `fg probe`, slices in `fg view`, determinism, real
    files. Report: `reports/P2.md`
  - [x] 2b. Fields without STEP: the shape file (criteria 23 and 24)
  - [x] 2c. Feature layer (criteria 25 to 29)
  - [ ] Python bindings (criterion 19): deferred until you say go
- [x] P3. GPU evaluation: bricks, whole scenes, designs by their formula, simulations
  (`reports/STEP5.md`, `reports/SIMULATE.md`). Open: several GPUs, and memory for the largest parts
- [~] P4. The web viewer (`specs/P4.md`), started 2026-12-08
  - [x] The eleven fixes from your test of the viewer (`plans/VIEWER_FIXES.md`), run unattended on
    the night of 2026-12-08 to 2026-12-09, and pushed on 2026-12-09. Results and what was not
    verified: `reports/VIEWER_FIXES.md`
  - [x] From that night: the bar without the GPU, the test assembly's points, F6 (P6, item 7). The
    questions about your own files are in the private notes
  - [x] The marks, with what was measured (`reports/P4.md`)
  - [ ] Your own check of the viewer
- [~] Right after P4, by your word of 2026-12-08: freeform faces on the GPU. First a trial of about $5
  that measures the gain, then the search itself, then solids that run through themselves. Guess: $20
  to $45 together. The trial and the search are done (2026-12-09, `specs/FREEFORM_GPU.md`, marks F1
  to F7). Open: solids that run through themselves, which stay on the processor
- [x] P5. Freeform faces, on the processor (`reports/FREEFORM.md`) and, since 2026-12-09, on the GPU
  (`specs/FREEFORM_GPU.md`)
- [~] P6. Hardening on real files (`plans/P6.md`, `reports/P6.md`), run unattended on 2026-12-09 and
  2026-12-10, and pushed on 2026-12-10. Items 1 and 4 to 7 done, item 2 stopped
  - [~] Memory for large parts (item 3): buffers grow where they are, and building takes half the GPU
    memory it took. Open: building the bricks a part of space at a time, with finer cells
  - [!] Freeform points left to the processor (item 2): stopped. The mark holds on the public parts
    (0.0526% left, 2% allowed) and is missed on one part of yours. It waits for your decision on
    how much more to spend (`OPEN_QUESTIONS.md`, A11)
  - [ ] Your answers to the questions at the top of `reports/P6.md`
  - Checked again on 2026-12-10, before step #1: both open items wait on a decision of yours
    (A11), so neither was taken further. Nothing of P6 with clear pass marks is left undone
- Steps #1 to #7, added by you on 2026-12-10. They run before the gate by your word of the same day
  (U36), and in one go to the gate by your word of 2026-12-10 (U42). The pass marks of each are
  written before it starts (`specs/STEPS_1_TO_7.md`), the results after it
  (`reports/STEPS_1_TO_7.md`)
  - [x] #1. Face ID and tool-role provenance record. Built on 2026-12-10: one record of 64 bits,
    `(surface_role, op_id, parent_a, parent_b)`, on every answer and in every client. Marks 60 to
    65 pass (`reports/STEPS_1_TO_7.md`). For your review at the gate: the widths, which bring
    limits that were not there before (`DECISIONS.md`, U43)
  - [x] #2. Local-frame float32 precision guard, with the test at +2,000 mm. Checked on
    2026-12-10: 0 of 46,000 points outside their bound, and nothing of the engine had to change.
    Marks 66 to 69a pass
  - [x] #3. Directed rounding behind a trait (`IntervalMath`), and Linux CI. Built on 2026-12-10:
    one header rounds outward for float32 and float64, by one float on the processor and by
    directed rounding on the GPU, and the build check refuses rounding anywhere else. Marks 70 to
    73 pass: 0 wrong ranges in 9.5 million on the processor and as many on the GPU, after a fault
    of the GPU compiler was found and fixed (G61). Mark 74, the Linux build and its workflow, is
    written and not run: there is no Linux here, so its first run is on GitHub after a push
  - [x] #4. Seam-free canonical primitives. Checked on 2026-12-10: marks 75 to 77 pass. The
    answers had no seam: 0 of 56,000 reference answers and 0 of 14,000 GPU answers differ when a
    primitive is moved or turned onto itself. The equation text of a design had one, and it is
    fixed: 400 of 1,100 writings gave another text before, 0 after (G62). For files: 0 of 240
    codes differ with the seams written elsewhere. The equation text of a file still lists the
    file's seam edges ([[reportsSTEPS_1_TO_7|report]])
  - [x] #5. `.shape.json` frozen as a versioned wire format. Built on 2026-12-10: the first
    member is `schema_version`, 1, and the earlier spelling is still read. Marks 78 to 82 pass:
    30 of 30 shape files are valid against the published schema, 62 of 62 bad files are refused
    with the stated code, 20 of 20 files read and written give the same bytes. The promise of the
    format waits for you at GATE 1 (U44)
  - [x] #20, first part. Shapes written in Python and saved as `.shape.json`. Moved here by you
    on 2026-12-10 (U40), so that the format of #5 is tried before the gate. Built on 2026-12-10:
    `python/fieldgeom/shapes.py`, marks 83 to 87 pass. 17 files rebuilt from Python give the bytes
    the engine writes, the engine reads them bit for bit at 12,000 points, and 20 mistakes are
    refused with a message. The rest of #20 stays in Phase 3
  - [x] #6. Field certification kept apart from process data and motion. Built on 2026-12-10:
    marks 88 to 90 pass. The build check refuses a process or motion header or term in 13 geometry
    modules, two planted faults are refused, and 0 of 24,000 answers change when the node ids
    change, on the reference and on the GPU. No engine code had to change
  - [x] #7. Onboarding: an example with Python, a script that fetches the public test files, and a
    licence. Built on 2026-12-10 without the licence, which you dropped on 2026-12-11 (U45, C9): marks
    91 to 93 pass. The README's example is run by a test as it stands, and the fetch script got
    1,596 of 1,596 public files with the right SHA-256. No `LICENSE` file was added
- [!] GATE 1. Stop for your review of Phase 1. It comes after P6, after #1 to #7 and after the first part of #20.
  **Reached on 2026-12-11: stopped here.** What waits for you is at the end of
  `reports/STEPS_1_TO_7.md`

##### Phase 1.5: live surface, inspection, DFM (after GATE 1, before Phase 2)

Added by you on 2026-12-10, and #23 to #27 on 2026-12-11. None is started. Each stays planned
until GATE 1 is passed and its pass marks are confirmed.

- [ ] #8. Three surface paths side by side: today's checked triangles (kept as they are, U41),
  Plan A and Plan B. Open with you: on which GPU, and the
  pass mark (B17)
- [ ] #9. Scan read-outs by status, and scan coverage per face
- [ ] #10. Curvature on the winning leaf, and crease checks by Face ID
- [ ] #11. Relations between bodies, and DFM queries
- [ ] #12. Sharp edges in export meshes from Face IDs
- [ ] #23. Round features recognised on an imported part: holes, bores and cones, told from
  bosses by the side the material lies on, each `recognized`, `ambiguous` or `unsupported`. Added
  by you on 2026-12-11 (U47). Draft pass marks: `specs/STEPS_23_24.md`, not confirmed
- [ ] #24. Edits of a recognised feature as field operations, with undo: resize, move, remove,
  with states, bound honesty near the cut, and `PatchId` records that tell edited faces from
  untouched ones. Added by you on 2026-12-11 (U47). Draft pass marks: `specs/STEPS_23_24.md`, not
  confirmed
- [ ] #25. Viewer and service surface for the engine controls that exist: named parameters and a
  change of one, the sizes behind a clicked face, declared features with state, reason and remedy,
  undo and redo, the full 64-bit `PatchId`, the fingerprint check, datums and notes. Heavy sweeps
  and bulk point batches stay out of the page. Added by you on 2026-12-11 (U49). Built of it: the
  sizes behind a clicked face of a design (U48)
- [ ] #26. Warm re-evaluation in place when a parameter changes, without a cold reload from disk.
  Added by you on 2026-12-11 (U49)
- [ ] #27. A "dirty, re-check needed" mark on earlier comparisons, overlays and checks after an
  edit, until they are run again. Added by you on 2026-12-11 (U49)

##### Phase 2: cuts, and CAM for the shop floor (only after you approve Phase 1)

C1 to C4 and Gate G1 are the brief's steps. #13 to #17 were added by you on 2026-12-10 and stand
where they are needed. The order is confirmed with you when the phase starts.

- [ ] C1. Cusp test and sweep tests (`specs/C1.md`). Criteria confirmed with you first
- [ ] C2. Guaranteed culling for sweeps, 500,000-move workload
- [ ] C3. Cut playback, 3-axis and 3+2. **Reminder for you before it starts:** what the toolpath
  format keeps (`OPEN_QUESTIONS.md`, B10)
- [ ] #13. Calibrated tool twin with two envelopes. Needs two files of yours (B17)
- [ ] #14. G-code certifier before cycle start
- [ ] C4. Simple toolpath generators
- [ ] #15. Cutter offsets by support functions
- [ ] #16. Integrals with bounds
- [ ] #17. Tools that do not spin, and force per flute. The force half is confirmed by you (U39).
  Its pass marks will need measurements from a real machine
- [ ] Gate G1. Thesis check. The brief places it after C4. Whether it runs there or at the end of
  the phase is open with you (B17)

##### Phase 3: deeper engine

M4 to M7 are the brief's steps, in the brief's order. #18 to #20 were added by you on 2026-12-10.

- [ ] M4. Continuous 5-axis swept volumes
- [ ] #18. Interval gradients
- [ ] #19. Exact distance through Boolean cuts. Partly there for designs (`reports/DESIGNS.md`)
- [ ] M5. Curve tracing and 3D constant engagement
- [ ] M6. Accessibility and sequencing
- [ ] M7. CAD modeling layer
- [ ] #20, the rest. Python authoring layer: sub-assemblies, constraints, bindings to processes.
  Its first part is in Phase 1

##### Phase 4: the product

Plan only, in `docs/PRODUCT_ROADMAP.md`, until you approve it after Phase 3. **Reminder for you
when Q3 is planned:** driving our own controllers and 3D printers without G-code
(`OPEN_QUESTIONS.md`, C6). #21 and #22 were added by you on 2026-12-10.

- [ ] Q1. CAD application
- [ ] Q2. CAM application
- [ ] Q3. Post-processors and G-code output
- [ ] Q4. Drawings and 2D import
- [ ] Q5. Inspection (CMM)
- [ ] #21. Derivatives by parameter, and boundary integrals
- [ ] #22. Meshes with a certified tolerance, and selective STEP export. The export is confirmed by
  you (U39)
<!-- context:end -->

## Connections
- [[CLAUDE]] - `references` [EXTRACTED]
- [[Current state step 1 is done, stopped at GATE S1]] - `references` [EXTRACTED]
- [[Phase 1 STEP in, SDF engine, see it]] - `references` [EXTRACTED]
- [[Phase 2 cuts (only after Phase 1 is approved)]] - `references` [EXTRACTED]
- [[Phase 3 deeper engine_1]] - `references` [EXTRACTED]
- [[Phase 4 the CADCAM product, built last_1]] - `references` [EXTRACTED]
- [[README]] - `references` [EXTRACTED]
- [[ROADMAP]] - `references` [EXTRACTED]
- [[Waiting on the user GATE S1, A3, A5, real files, CAD systems, CUDA, Node.js]] - `references` [EXTRACTED]
- [[docsCOST_PLAN]] - `references` [EXTRACTED]
- [[docsPROJECT_BRIEF]] - `references` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Community_84