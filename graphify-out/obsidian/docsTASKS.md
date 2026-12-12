---
source_file: "docs/TASKS.md"
type: "document"
community: "Community 73"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Community_73
---

# docs/TASKS.md

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [docs/TASKS.md](vscode://file/C:/Users/3agamawy/fieldgeom/docs/TASKS.md) · 504 lines

Recent commits:

- 2026-12-11 · `936a3bb5d` · Documents: the report of the first milestone of Phase 2, the specs of the next two, and the owner's answers
- 2026-12-11 · `7df99710b` · Documents: the report of Phase 1.5, and the steps added to the plan on 2026-12-11
- 2026-12-11 · `0749edafe` · Linux: the build runs on GitHub and passes, with the engine's own length of (x, y)
- 2026-12-11 · `1777200ea` · Phase 1 up to Gate 1: steps 1 to 7, shapes in Python, viewer sizes, five planned steps
- 2026-12-10 · `98917dd85` · docs: STEP export and cutting force planned, first part of the Python layer moved to Phase 1
- 2026-12-10 · `f8f420666` · docs: one roadmap of phases and steps, new sources in the one list
- 2026-12-10 · `af03dae94` · docs: engineering roadmap of 22 items, where fieldgeom sits, references
- 2026-12-10 · `96a9aa885` · docs: the reports of P6 and of the viewer's marks (P4)
- 2026-12-10 · `49b538ba9` · docs: decisions G52 to G55, and the options of P6 items 1 and 4
- 2026-12-09 · `d2d05e375` · gentle: allow up to 10 GB, still never more than free memory less 3 GB
- and 43 earlier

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

**Current state (2026-12-11, later): Phase 2 is started on your order (U57), and its first
milestone is built: #31, #32, #33 and C1. I stopped at the end of the milestone, as your order
says. You answered the same day (U59): its marks are accepted, it is committed and pushed, and
milestone 2, C2, is started with marks 168 to 175 (`specs/C2.md`).** Your message reached me
from its item 4 on: items 1 to 3 did not arrive, and your "yes" to resending them came without
their text. The marks, 146 to 167, are in `specs/PHASE_2_M1.md`, and what was measured
is in `reports/PHASE_2_M1.md`. I wrote the marks before each step, as for Phase 1.5, and you
accepted them as written. All of it is the float64 reference on the processor: no sweep runs on the
GPU yet (that is C2), the layer for limits of memory and time is tested with a stand-in for the
GPU and is not in the service, and the page was not touched. All 626 tests pass with MSVC and
with clang-cl, the format check passes, and both compilers give the same bits for the cusp. The
spec of C3 is written
with draft marks (`specs/C3.md`). The order of Phase 2 is yours, and confirmed: milestone 2
is C2; milestone 3 is the four steps below, then C3, C4, #15, #16, #29 and #30; then I stop
before Gate G1, #13 and #14.
Tools are nominal until then. The Linux run on GitHub for the push of Phase 1.5 ended in
success. Milestone 1 of Phase 2 was pushed on your word on 2026-12-11, and its Linux run is
read after that push. **The same day you added four
steps for design with AI at the start of milestone 3 (U58), planned only:** requirements as code
(#34), derivatives of a check by each size (#21, first part), fillet, chamfer and shell as exact
features (#35), and an authoring vocabulary the models already know (#20, second part).

**Before that, 2026-12-11: Phase 1.5 is built, all ten steps, #8 to #12 and #23 to #27, on
your order of that day (U51). It was pushed that day on your word ("git push"), with everything
below.** Marks
94 to 141 are in `specs/PHASE_1_5.md`, the results in `reports/PHASE_1_5.md`. I wrote the marks
before each step, as your order asks, and they wait for your review. I read your order as GATE 1
passed, and said so. All 604 tests pass with MSVC and with clang-cl, the format check passes, and
the page's unit tests and its test in a browser pass. After the push the Linux run on GitHub
ended in success, on `main` and on the work branch (commit 7df99710b). **Later the same day, after you looked at the three ways on a part of
your own (U52, U53):** the points are drawn by their pieces (marks 142 and 143), the direct
picture takes the cut (marks 144 and 145), and the page's left side and its readout of a click
are arranged as you said. Mark 143 passes on the plate and not on the thin wire of the spring.
A code for each feature is step #28, planned for later. The page starts with the points, by your
word (U54). Two steps are added at the end of Phase 2, planned only: a trigonometry of the
engine's own (#29) and one panel for designs and imported parts (#30) (U55). Three engineering
and safety steps are added to Phase 2, planned only: stock state (#31), frames (#32) and GPU
limits (#33) (U56). The three ways to form the surface are all there, selectable in the engine, the service
and the page (U41): nothing of today's triangle path changed.

**Before that, the same day:** steps #1 to #7 and the first part of #20 are built and pushed
(`reports/STEPS_1_TO_7.md`). Marks 60 to 93 pass. Mark 74, the Linux build, ran on GitHub on
2026-12-11 and passes after its fixes: 551 of 551 tests. Your answers of 2026-12-11: the record
stays 64 bits for now (U46), and the licence is dropped (U45). **You added two steps to Phase 1.5**
(U47): #23, round features recognised on an imported part, and #24, edits of a recognised feature
as field operations with undo. **At your word (U48), the viewer's panel got the sizes of a design
under a click** (`reports/VIEWER_FIXES.md`, last section). **You put steps #25 to #27 into Phase
1.5** (U49): the viewer's other missing controls, a parameter change evaluated in place, and a
mark on results that an edit made stale.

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
  waits for the owner at GATE 1"). The same day you ordered Phase 1.5 built, which I read as the
  gate passed (U51). The review itself is still yours to give
- [!] Phase 1.5: your review of marks 94 to 145 (`specs/PHASE_1_5.md`, `reports/PHASE_1_5.md`).
  It was pushed on your word on 2026-12-11, and you ordered Phase 2 the same day (U57)
- [x] Phase 2, milestone 1: marks 146 to 167 accepted as written on 2026-12-11, and your word to
  commit and push it given (U59)
- [!] Items 1 to 3 of your order for Phase 2: the message reached me from item 4 on (U57), and
  your "yes" to resending them came without their text (U59). I carry on without them
- [x] My readings of that order (U57): confirmed on 2026-12-11 (U59): the order of the steps,
  #17 after #14, a stop after each milestone, marks written by me and reviewed by you
- [x] Before C2 (milestone 2): answered on 2026-12-11 (U59). The marks are 168 to 175, the
  workload is a shallow dome, 10,000 points are checked with every move asked, times are for the
  GTX 1080 here, and no target for time is set
- [x] Before C3 (milestone 3): answered on 2026-12-11 (U59). B10: arcs, tool axis, smooth curves
  and the surface of each stretch are kept, and nothing in the format assumes G-code. The first
  G-code is that of the Mazatrol 640M of your Variaxis. No number for a gouge is fixed: every
  overcut is reported, the limit is an input of each job
- [!] Before C3, still open: whether work offsets and a tool table are read in C3, and where the
  tools of a program come from until #13 (`specs/C3.md`)
- [x] The record of a swept cut fits the 64 bits: 1,048,576 moves of one cut, 4,096 stages of one
  tool, 262,144 cuts. 64 bits stay, on your word of 2026-12-11 (U59)
- [!] #32: the travel and the rotary axes of your machine. The documents you pointed me to name
  the machine and hold no figure for the travel (U59). To be read from the control's stroke
  limits or the maker's data sheet, and shown to you before C3. #33: how much memory and how
  long a job may take, for each kind of job: not answered, they stay inputs of a job
- [!] Before #34: which kinds of requirement are built first. You put it off on 2026-12-11,
  because their limits vary with material, tooling and conditions (U59)
- [!] Step #8, the targets (B17): how fast an edit must reach the picture, how much memory is too
  much, and which of the three paths the page starts with. All three stay either way (U41)
- [!] Whether the engine gets a trigonometry of its own, so that every part has the same bits on
  Linux and Windows (`OPEN_QUESTIONS.md`, B17, step #3)
- [!] Two items of P6 and the drawing of flat faces (A11)
- [x] Your word to commit and push steps #1 to #7 and the first part of #20: given on 2026-12-11
  ("push everything"). The Linux build of step #3 ran on GitHub after that push and passes after
  its fixes, 551 of 551 tests
- [x] The width of the provenance record (U43): answered on 2026-12-11, 64 bits stay for now (U46)
- [x] The licence (C9): dropped by you on 2026-12-11 (U45)
- [!] Steps #23 and #24 (U47), built on 2026-12-11. Of the five questions of
  `specs/STEPS_23_24.md`, four are open: where the true list of features of the public files
  comes from, the values for precision and recall, whether an edit that reaches a neighbour is
  refused (today it is applied and reported), and how an edited part is saved (not built). The
  width of the record is answered: 64 bits (U46)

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
    of the GPU compiler was found and fixed (G61). Mark 74, the Linux build and its workflow, ran
    on GitHub on 2026-12-11: 551 of 551 tests after its fixes (G66, G67)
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
  **Reached on 2026-12-11.** What waits for you is at the end of `reports/STEPS_1_TO_7.md`. The
  same day you ordered Phase 1.5 built, which I read as the gate passed (U51)

##### Phase 1.5: live surface, inspection, DFM (after GATE 1, before Phase 2)

Added by you on 2026-12-10, and #23 to #27 on 2026-12-11. **Built on 2026-12-11 on your order**
(U51): `reports/PHASE_1_5.md`. The marks, 94 to 141 (`specs/PHASE_1_5.md`), wait for your review.
Pushed on 2026-12-11 on your word. The Linux run on GitHub for that push ended in success.

- [x] #8. Three surface paths side by side: today's checked triangles (kept as they are, U41),
  Plan A (`Engine::view_direct`) and Plan B (`Engine::witnesses`), each a request of the service
  and a position of the page's switch. Marks 94 to 100 pass, marks 101 and 102 are measured with
  `fg_surface_paths`. Open with you: the targets (B17)
- [x] #9. Scan read-outs by status, and scan coverage per face: marks 103 to 106 pass
- [x] #10. Curvature on the winning leaf, and crease checks by Face ID: marks 107 to 111 pass
- [x] #11. Relations between bodies, and DFM queries (`fg dfm`): marks 112 to 117 pass. Reach
  along rays in a cone is in the code and has no test yet
- [x] #12. Sharp edges in export meshes from Face IDs (`fg mesh`): marks 118 to 121 pass
- [x] #23. Round features recognised on an imported part: holes, bores and cones, told from
  bosses by the side the material lies on, each `recognized`, `ambiguous` or `unsupported`. Added
  by you on 2026-12-11 (U47). Marks 122 to 125. No test part yet for a bore next to a rim and a
  ring of holes, and no true feature lists for the public files
- [x] #24. Edits of a recognised feature as field operations, with undo: resize, move, remove,
  with states, bound honesty near the cut, and `PatchId` records that tell edited faces from
  untouched ones. Added by you on 2026-12-11 (U47). Marks 126 to 130 pass. An edited import is
  not saved yet
- [x] #25. Viewer and service surface for the engine controls that exist: named parameters and a
  change of one, the sizes behind a clicked face, declared features with state, reason and remedy,
  undo and redo, the full 64-bit `PatchId`, the fingerprint check, datums and notes. Heavy sweeps
  and bulk point batches stay out of the page. Added by you on 2026-12-11 (U49). Marks 131 to 134
- [x] #26. Warm re-evaluation in place when a parameter changes, without a cold reload from disk.
  Added by you on 2026-12-11 (U49). Marks 135 to 137: 0.0011 s through the service against
  0.053 s for the file opened cold
- [x] #27. A "dirty, re-check needed" mark on earlier comparisons, overlays and checks after an
  edit, until they are run again. Added by you on 2026-12-11 (U49). Marks 138 to 141 pass

##### Phase 2: cuts, and CAM for the shop floor (started on 2026-12-11 on your order, U57)

C1 to C4 and Gate G1 are the brief's steps. #13 to #17 were added by you on 2026-12-10. #29 and
#30 were added by you on 2026-12-11 (U55), and #31, #32 and #33 the same day as engineering and
safety items (U56). The fourth item of that word is #16. The order is yours, in four milestones
with a stop and a report after each (U57). Tools are nominal until milestone 4.

**Milestone 1: specs and foundations. Built on 2026-12-11** (`specs/PHASE_2_M1.md`,
`reports/PHASE_2_M1.md`). On the float64 reference on the processor.

- [x] Specs: `specs/PHASE_2_M1.md` (marks 146 to 167), `specs/C1.md` confirmed and annotated,
  `specs/C2.md` and `specs/C3.md` with draft marks. You accepted marks 146 to 167 on 2026-12-11
  (U59)
- [x] #31. Stock state during sweeps and cuts: marks 153 to 158. The stock is a starting shape
  minus its sweeps, with a state after every move. In the material an answer is the true
  distance. In the air it is a lower bound, and exact only with a witness
- [x] #32. Frames of several bodies: marks 159 to 163. Transforms as enclosures in float64 from
  machine zero over fixture and stock to a tilted work frame. Mixed frames are refused by name
- [x] #33. Limits of memory and time: marks 164 to 167, as a layer over any evaluator, tested
  with a stand-in for the GPU
  - [ ] under the GPU evaluator of sweeps (with C2), and in the jobs of the service
- [x] C1. Cusp test and sweep tests: marks 146 to 152. The cusp height is enclosed with a
  half-width of 4.7e-10 mm, against a mark of 1 nm
  - [ ] the cusp on the float32 path of the GPU, 50 nm: with C2

**Milestone 2: culling at scale. Started on 2026-12-11** (`specs/C2.md`, marks 168 to 175,
accepted by you as written, U59).

- [ ] C2. Guaranteed culling for sweeps, 500,000 cutter locations over a shallow dome, the
  float64 reference first and then the GPU

**Milestone 3: design with AI, then playback, G-code and the early CAM steps.** The first four
were added by you on 2026-12-11 (U58). I report when they are built, before C3 starts.

- [ ] #34. Requirements as code: a design carries its requirements, and one call answers each
  with yes, no or cannot say, also over many versions at once. **For you before it starts:**
  where requirements are written (a file of their own, or a new version of the shape format),
  and which kinds come first
- [ ] #21, first part. The derivative of a distance and of each check by each named size, carried
  forward through the tree, also as intervals over a range of sizes. Moved up from Phase 4
- [ ] #35. Fillet, chamfer and shell as exact features of a design, on straight and circular
  edges. A slice of M7 moved up from Phase 3
- [ ] #20, second part. A second way to write a design, in the style language models write most,
  over the same shape file. With it: how fast a first draft is, measured here and with a B-rep
  library as the baseline. **For you before it starts:** which baseline
- [ ] C3. Cut playback, 3-axis and 3+2 (`specs/C3.md`). **Reminder for you before it starts:**
  what the toolpath format keeps (`OPEN_QUESTIONS.md`, B10)
- [ ] C4. Simple toolpath generators
- [ ] #15. Cutter offsets by support functions
- [ ] #16. Integrals with bounds, and cutter engagement from 1D rays and arcs. Named again by you
  on 2026-12-11 (U56)
- [ ] #29. A trigonometry of the engine's own, so that every operating system gives the same bits
  and the same fingerprint. Added by you on 2026-12-11 (U55). Fingerprints of parts with cones
  change once. The proof needs a run on Linux
- [ ] #30. One panel for both kinds of part: an imported part lists the sizes of its recognised
  round features as a design does. Added by you on 2026-12-11 (U55)

**Milestone 4: the gate, and the measured tool. I stop and report before it.**

- [ ] Gate G1. Thesis check. You confirm the gate at that stop (U57)
- [ ] #13. Calibrated tool twin with two envelopes. Needs two files of yours (B17)
- [ ] #14. G-code certifier before cycle start
- [ ] #17. Tools that do not spin, and force per flute. Not named in your order of milestones: it
  stands after #14. The force half is confirmed by you (U39). Its pass marks will need
  measurements from a real machine

##### Phase 3: deeper engine

M4 to M7 are the brief's steps, in the brief's order. #18 to #20 were added by you on 2026-12-10.

- [ ] M4. Continuous 5-axis swept volumes
- [ ] #18. Interval gradients
- [ ] #19. Exact distance through Boolean cuts. Partly there for designs (`reports/DESIGNS.md`)
- [ ] M5. Curve tracing and 3D constant engagement
- [ ] M6. Accessibility and sequencing
- [ ] M7. CAD modelling layer. Fillet, chamfer and shell on straight and circular edges stand
  earlier, as #35 in Phase 2 (U58)
- [ ] #20, the rest. Python authoring layer: sub-assemblies, constraints, bindings to processes.
  Its first part is in Phase 1, and its second part in Phase 2 after #35 (U58)
- [ ] #28. A code for each feature, shown with the record under a click: on a design from the
  node of the feature, on an import from its faces. Added by you on 2026-12-11 as a step for
  later (U53). The notes of the conversation are in `ROADMAP.md`, #28.

##### Phase 4: the product

Plan only, in `docs/PRODUCT_ROADMAP.md`, until you approve it after Phase 3. **Reminder for you
when Q3 is planned:** driving our own controllers and 3D printers without G-code
(`OPEN_QUESTIONS.md`, C6). #21 and #22 were added by you on 2026-12-10.

- [ ] Q1. CAD application
- [ ] Q2. CAM application
- [ ] Q3. Post-processors and G-code output
- [ ] Q4. Drawings and 2D import
- [ ] Q5. Inspection (CMM)
- [ ] #21, the rest. Boundary integrals by the Reynolds transport theorem, and inverse fitting
  from scans. Its first part, the derivative of a check by a size, is in Phase 2 after #34 (U58)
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

#graphify/document #graphify/EXTRACTED #community/Community_73