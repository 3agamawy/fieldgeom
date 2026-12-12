# Roadmap: every phase and step of the plan

**Status on 2026-12-11.** Phase 1 is built: P1 to P6, steps #1 to #7 and the first part of #20
([reports/STEPS_1_TO_7.md](reports/STEPS_1_TO_7.md)). Open in Phase 1: two items of P6 (A11). The
Linux build of #3 ran on GitHub on 2026-12-11, and ran again with success for Phase 1.5 (commit 7df99710b). Phase 1.5 is built too, all ten of its steps, #8 to
#12 and #23 to #27 ([reports/PHASE_1_5.md](reports/PHASE_1_5.md)): the owner ordered them in one go on 2026-12-11, which is read as Gate 1
passed ([DECISIONS.md](DECISIONS.md), U51). Their pass marks, 94 to 141, were written by the writer before each step and
wait for the owner's review. Phase 2 was ordered by the owner on 2026-12-11, in four milestones
([DECISIONS.md](DECISIONS.md), U57). Its first milestone is built: steps #31, #32 and #33 and C1
([reports/PHASE_2_M1.md](reports/PHASE_2_M1.md)). Their pass marks, 146 to 167, were written by
the writer before each step, and the owner accepted them as written on 2026-12-11
([DECISIONS.md](DECISIONS.md), U59). Nothing of that milestone runs on the GPU. The second
milestone, C2, is built too ([reports/PHASE_2_M2.md](reports/PHASE_2_M2.md)): marks 168 to 175
([specs/C2.md](specs/C2.md)) pass. An index of the moves leaves out what cannot matter and
changes no bit of an answer, on a workload of 500,000 cutter locations. A float32 path of a
cut runs on the GPU, and every answer of it lies within its stated bound of the reference.
The third milestone is started: step #34, requirements as code, is built
([reports/STEP_34.md](reports/STEP_34.md)): marks 176 to 185
([specs/STEP_34.md](specs/STEP_34.md)) pass, on the float64 reference. With it the suite has
653 tests, and all pass with MSVC and with clang-cl. Nothing of Phases 3 and 4 is started.

This page is the one plan of the project, in the order it is built. It holds two kinds of steps,
and they are steps of the same plan:

- the steps of the [brief](PROJECT_BRIEF.md), section 5: P0 to P6 (Phase 1), C1 to C4 (Phase 2), M4
  to M7 (Phase 3), Q1 to Q5 (Phase 4), and the gates;
- the 22 steps that the owner added on 2026-12-10, numbered #1 to #22 as the owner gave them
  ([DECISIONS.md](DECISIONS.md), U34 and U38). Each stands in the phase it belongs to. Phase 1.5
  came with them. On 2026-12-11 the owner added five more to Phase 1.5: #23 and #24 (U47), and
  #25, #26 and #27 (U49), and one for later, #28, which stands in Phase 3 (U53). The same day
  the owner added #29 and #30 at the end of Phase 2 (U55), and four engineering and safety items
  to Phase 2 (U56): #31, #32 and #33 are new steps, and the fourth is step #16, which held it
  already. With the order to start Phase 2 the owner gave its sequence, in four milestones (U57).
  The same day the owner added four steps for design with AI at the start of milestone 3 (U58):
  #34 and #35 are new, and with them stand a first part of #21 and a second part of #20, moved
  up from Phases 4 and 3.

Everything the plan held before 2026-12-10 still holds, done or not yet done. The additions take
nothing away. Where they go beyond the brief is listed
[at the end](#where-the-added-steps-go-beyond-the-brief).

For every step: its pass marks are explained and confirmed with the owner before it starts, and it
ends with a report of what was measured.

**Sign convention: NEGATIVE inside (union = min). Units: millimetres.**

Two labels are used on this page and in the [README](../README.md). They are never mixed:

- **Implemented & Measured**: built, with a test or a benchmark that was run. Each figure names its
  report.
- **Planned / Roadmap (Modelled, not yet measured)**: not built. A figure under this label is
  arithmetic or an estimate, and says which.

Related pages: [TASKS.md](TASKS.md) (the same steps as a checklist, with the status day by day),
[COST_PLAN.md](COST_PLAN.md) (the build order of Phase 1), [PRODUCT_ROADMAP.md](PRODUCT_ROADMAP.md)
(the breakdown of Phase 4 and what the earlier phases must leave in place),
[REFERENCES.md](REFERENCES.md) (the prior art each step draws on), and [DECISIONS.md](DECISIONS.md)
(why things are built as they are, and X1 to X9: approaches that are ruled out, so that later work
does not bring them back).

## All steps in order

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
| #3 | Directed rounding behind a trait, and Linux CI | built, 2026-12-10: marks 70 to 73 pass on the processor and on the GPU. The Linux build ran on GitHub on 2026-12-11: 551 of 551 tests (mark 74) |
| #4 | Seam-free canonical primitives | done, 2026-12-10: marks 75 to 77 pass. The answers had no seam. The equation text of a design had one, and it is fixed |
| #5 | `.shape.json` frozen as a wire format | done, 2026-12-10: `schema_version` 1, a published schema, marks 78 to 82 pass. What the format promises waits for the owner at Gate 1 (U44) |
| #20, first part | Shapes written in Python, saved as `.shape.json` | done, 2026-12-10: `python/fieldgeom/shapes.py`, marks 83 to 87 pass. The rest of #20 stays in Phase 3 |
| #6 | Field certification apart from process data and motion | done, 2026-12-10: marks 88 to 90 pass. The build check holds the names `process` and `motion`, and no engine code had to change |
| #7 | Onboarding and reproducibility | done, 2026-12-10, without a licence, which the owner dropped (U45): marks 91 to 93 pass |
| Gate 1 | The owner's review of Phase 1 | reached on 2026-12-10. On 2026-12-11 the owner ordered Phase 1.5 built, which is read as the gate passed (U51) |
| **Phase 1.5** | **Three surface paths side by side, inspection and DFM** | **built, 2026-12-11: marks 94 to 141. The marks wait for the owner's review (U51)** |
| #8 | Three surface paths side by side: today's checked triangles, Plan A and Plan B | built, 2026-12-11: all three are requests of one engine and a switch in the page, marks 94 to 100 pass, and marks 101 and 102 are measured side by side. No path is removed. The targets are open with the owner |
| #9 | Scan read-outs by status, coverage per face | built, 2026-12-11: marks 103 to 106 pass. Certified apart from bound-only, and coverage from each face to the scan, with faces at 0% flagged |
| #10 | Curvature on the winning leaf, crease checks by Face ID | built, 2026-12-11: marks 107 to 111 pass. Closed forms to 1.9e-16, the local evaluation to 1.2e-8, creases by record. Extended by the owner on 2026-12-11 (U60), planned with C3: on a cut surface, the curvature where one pass wins and the crease angle at a ridge |
| #11 | Relations between bodies, DFM queries | built, 2026-12-11: marks 112 to 117 pass. Clearance and interference, wall thickness, corner radius against a tool, reach from a direction. Geometry only |
| #12 | Dual contouring with sharp edges from Face IDs | built, 2026-12-11: marks 118 to 121 pass. `fg mesh` puts its corners on the edges where two records meet. The display mesh is untouched |
| #23 | Round features recognised on an imported part: holes, bores and cones | built, 2026-12-11: marks 122 to 125, with two stated gaps (no test part for a bore next to a rim and a ring of holes; the true feature lists of the public files are open) |
| #24 | Edits of a recognised feature as field operations, with undo: resize, move, remove | built, 2026-12-11: marks 126 to 130 pass. An edit joins a plug on and takes a cutter away. The STEP file is never written |
| #25 | Viewer and service surface for the engine controls that exist: sizes, features with their state, undo and redo, the provenance record, the fingerprint check, datums and notes | built, 2026-12-11: marks 131 to 134 |
| #26 | Warm re-evaluation in place when a parameter changes | built, 2026-12-11: marks 135 to 137. A change of sizes through the service took 0.0011 s against 0.053 s for the same file opened cold |
| #27 | A "dirty, re-check needed" mark on earlier results after an edit | built, 2026-12-11: marks 138 to 141 pass. A result stays marked after an undo (U50) |
| **Phase 2** | **Cuts, and CAM for the shop floor** | **started on 2026-12-11 on the owner's order (U57). Milestones 1 and 2 of 4 are built: marks 146 to 167, accepted by the owner on 2026-12-11 (U59), and marks 168 to 175 of C2. Milestone 3 waits for the owner's word** |
| #31 | Stock state during sweeps and cuts, with exact against lower-bound status kept honest | built, 2026-12-11 (milestone 1): marks 153 to 158 pass. The stock is a starting shape minus its sweeps, with a state after every move. In the air an answer is exact only with a witness |
| #32 | Frames of several bodies: explicit transforms and precision rules from machine zero to the tool | built, 2026-12-11 (milestone 1): marks 159 to 163 pass. A setup 1,000,000 mm from machine zero, turned and tilted, gives the answers of the one at machine zero within its bounds. Mixed frames are refused by name |
| #33 | Limits of memory and time: large parts and heavy sweeps are tiled or fall back, and say so | built as a layer over any evaluator, 2026-12-11 (milestone 1): marks 164 to 167 pass, with a stand-in for the GPU. Since milestone 2 it is around the float32 path of a cut on the GPU (mark 174). Not wired into the service |
| C1 | Cusp test and the tool-sweep tests | built, 2026-12-11 (milestone 1): marks 146 to 152 pass on the float64 reference. The cusp height is enclosed with a half-width of 4.7e-10 mm. The mark for the GPU is met with C2: mark 173, a half-width of 9.5e-7 mm |
| C2 | Guaranteed interval culling for tool sweeps, 500,000 cutter locations | built, 2026-12-11 (milestone 2): marks 168 to 175 pass ([reports/PHASE_2_M2.md](reports/PHASE_2_M2.md)). On 500,000 cutter locations a point takes 93.3 µs on the float64 reference and asks 83.3 of 999,998 entries. The GPU answers 1,000,000 points in 4.53 s on a GTX 1080. The float32 path answers a block less one swept solid: any other stock is answered by the reference |
| #34 | Requirements as code: a design carries its requirements, and one call of the engine answers each with yes, no or cannot say | **built** on 2026-12-11, marks 176 to 185 ([reports/STEP_34.md](reports/STEP_34.md)): seven kinds, from the API, Python, `fg require` and the service. One call on the test plate takes 13.20 s on the float64 reference. No page, nothing on the GPU |
| #34, second part | Three kinds of requirement proven everywhere, from the design's own exact faces: corner radius, feature state, pocket depth. A file can ask for that proof | planned: before the first part of #21 (U62). Marks 186 to 193 are confirmed (U63, [specs/STEP_34.md](specs/STEP_34.md)). Built today: the three kinds proven at points |
| #21, first part | Derivatives of a check by each named size, carried forward through the tree | planned: milestone 3, after #34 (U58). Moved up from Phase 4. Built today: the gradient in space on every answer. No derivative by a size. Since U60 it also covers the numbers of a toolpath: cutter location, stepover, tool radius. First order only (X9) |
| #35 | Fillet, chamfer and shell as exact features of a design | planned: milestone 3 (U58). A slice of M7 moved up. Built today: rounded shapes by `offset`, which are bound-only in most places and slow |
| #20, second part | An authoring vocabulary in the style language models write most, over the same shape file | planned: milestone 3, after #35 (U58). Moved up from Phase 3. Built today: `shapes.py` (#20, first part) |
| C3 | Cut playback, 3-axis and 3+2 | planned: milestone 3. The spec with draft marks is written ([specs/C3.md](specs/C3.md)). B10 was answered on 2026-12-11, and the first G-code is that of the Mazatrol 640M control (U59). Added by the owner the same day (U60): playback with no rebuild of the index, a refresh of only what changed, the gradient on the GPU, and the maps of deviation and scallop height |
| C4 | Simple toolpath generators | planned: milestone 3. The stepover comes from a target cusp height and the curvature of the nominal design surface (#10; U60) |
| #15 | Cutter offsets by support functions | planned: milestone 3 |
| #16 | Integrals with bounds, and cutter engagement from 1D rays and arcs | planned: milestone 3. Named again by the owner on 2026-12-11 (U56). With it since U60: roughness `Ra` and `Rz` along a line and over a patch, with interval bounds, asked when wanted |
| #29 | A trigonometry of the engine's own: the same bits and the same fingerprint on every operating system | planned: milestone 3 (U55). Today: 2 of 32 stored results have bits of their own on Linux |
| #30 | One panel for both kinds of part: an imported part lists the sizes of its recognised features as a design does | planned: milestone 3 (U55). Built today: named sizes on a design, and resize, move and remove on an import, in two panels |
| Gate G1 | Thesis check: the GPU against the processor at equal error | planned. The work stops and reports before milestone 4, where the owner confirms the gate (U57) |
| #13 | Calibrated tool twin with two envelopes | planned: milestone 4, late in the phase by the owner's word (U57). Built today: nominal tools whose numbers are intervals and whose stages name their zone, so that a measured tool is the same thing with wider intervals |
| #14 | G-code certifier before cycle start | planned: milestone 4 |
| #17 | Tools that do not spin, and force per flute | planned. Not named in the owner's order of milestones: it stands after #14 |
| **Phase 3** | **Deeper engine** | **planned** |
| M4 | Continuous 5-axis swept volumes | planned |
| #18 | Interval gradients | planned. Built today: value ranges over boxes |
| #19 | Exact distance through Boolean cuts | planned. Built today: exact for designs without offsets, by a table of faces and edges |
| M5 | Curve tracing as field intersection, and 3D constant engagement | planned |
| M6 | Accessibility and sequencing | planned |
| M7 | CAD modelling layer | planned. Built today: the feature layer of P2. Fillet, chamfer and shell on straight and circular edges stand earlier, as #35 (U58) |
| #20, the rest | Python authoring layer: sub-assemblies, constraints, bindings to processes | planned. Its first part runs in Phase 1, after #5, and its second part in Phase 2, after #35 (U58) |
| #28 | A code for each feature, on designs and on imported parts | planned, for later (U53). Built today: the code of a whole part |
| **Phase 4** | **The CAD/CAM product, built last** | **plan only** |
| Q1 | CAD application | planned |
| Q2 | CAM application | planned |
| Q3 | Post-processors and G-code output | planned |
| Q4 | Drawings and 2D import | planned |
| Q5 | Inspection (CMM) | planned. Built today: a scan compared with the part, in the viewer |
| #21, the rest | Boundary integrals by the Reynolds transport theorem, and inverse fitting from scans | planned. Its first part, derivatives of a check by a size, stands in Phase 2 after #34 (U58). Built today: named parameters, many versions in one call |
| #22 | Meshes with a certified tolerance, selective STEP export | planned. Built today: display meshes checked against the field |

**The order.** In Phase 1 it is the order that was built. In the later phases it follows what each
step needs, and it is confirmed with the owner when the phase starts. For Phase 2 the owner gave
it on 2026-12-11 (U57): four milestones, with a stop and a report after each.

## Phase 1: STEP in, distance-field engine, see it

The first deliverable: upload a STEP model, the engine converts it to its signed-distance
representation on the GPU, and the owner can see it, probe it and check that it is correct. The
steps are in the order they were built. Five of them were counted as build steps 1 to 5
([COST_PLAN.md](COST_PLAN.md)), which is where the names of the reports STEP3 to STEP5 come from.

### P0. Foundation

- **What it is:** repository, build, test runner and benchmark harness.
- **Implemented & Measured:** one build script with two presets, MSVC and clang-cl, both on Windows
  ([DECISIONS.md](DECISIONS.md), T2). The full test suites stood at 504 of 504 with both compilers
  after P6 ([reports/P6.md](reports/P6.md), 2026-12-10).

### P1. STEP reader, with a first view (build step 1)

- **What it is:** our own read-only STEP reader: the exchange file of ISO 10303-21, geometry and
  topology for AP203, AP214 and AP242, units converted to millimetres, assemblies, validation of
  the topology and the measured tolerance. With it `fg inspect`, which reports what a file holds
  and what was not converted, and `fg view`, which writes a page with a 3D outline of the model's
  edges.
- **Implemented & Measured:** its twelve criteria pass ([reports/P1.md](reports/P1.md), 2026-12-03;
  [specs/P1.md](specs/P1.md)). Of 10,000 corrupted copies, none crashed or hung the reader. The entity table was checked against four public schema files: 135 entities, no mismatch
  ([TASKS.md](TASKS.md), P1.0).
- **Left for a later step, as the brief says:** B-spline surfaces and surfaces of revolution and
  extrusion were recognised and reported here, and handled in P5.

### Gate S1

A hard stop after P1: the owner checked the views and the sample files before anything of P2
started. It was opened on 2026-12-05 ([DECISIONS.md](DECISIONS.md), U18 to U20).

### P2. B-rep to field, with slices (build step 2)

- **What it is:** the float64 reference on the processor: core types, outward-rounded intervals,
  primitives, the graph, and the face-set leaf, which gives the signed distance to the trimmed
  faces of an imported solid, with value, gradient, error bound and `PatchId` on every answer. It
  was built in its slimmed form ([COST_PLAN.md](COST_PLAN.md)) and in four parts: 2a, an imported
  file as a field, with `fg probe` and slices in the view; 2b, the shape file, a field without
  STEP; 2c, the feature layer, with named faces, datums and edits as commands with undo; 2d, edges
  on B-spline curves, hyperbolas and parabolas.
- **Implemented & Measured:** criteria 1 to 18 and 20 to 35 pass ([reports/P2.md](reports/P2.md),
  2026-12-05 and 2026-12-06; [specs/P2.md](specs/P2.md)). The largest error bound of the float64
  reference on the test models is 1.87e-12 mm. On the 1,588 public files, part 2d raised the
  certified points from 81.8% to 90.3%. An outside check against Open CASCADE 7.9.3 ran on 1,490
  of the files at 26,956,671 points: 19 disagreements, all of them Open CASCADE's.
- **Open:** criterion 19, the Python bindings, was left out of the slimmed form. A Python package
  came later, with the simulations of P3.

### View. The view, finished (build step 3)

- **What it is:** legend, layout and speed of the page that `fg view` writes, and a shaded 3D
  surface for shape files, traced from the field and checked against it, which a slice cuts open.
- **Implemented & Measured:** criteria 36, 37 and 39 pass ([reports/STEP3.md](reports/STEP3.md),
  2026-12-06).
- **Open:** criterion 38, the speed on the largest file, is measured. Its targets are the owner's
  to set.

### P3. GPU evaluation (build steps 4 and 5)

- **What it is:** a hierarchy over the faces with culling by lower bounds, a brick cache in local
  frames, and the GPU matching the reference on the processor within the stated bound.
- **Implemented & Measured:**
  - The speed check ([reports/STEP4.md](reports/STEP4.md), 2026-12-07): on five public parts the
    largest stated error is 0.00065 mm, the largest difference from the reference 0.00005 mm, and 0
    of 2,000,000 checked points are wrong. With everything counted the GPU was 1.9 to 3.6 times as
    fast as 12 processor threads on scattered points, and 1.7 to 27.8 times on slices.
  - The engine on the GPU ([reports/STEP5.md](reports/STEP5.md), from 2026-12-07): preparing a part
    takes 0.26 to 1.6 s on the GPU, against 7 to 63 s before. `fg view` and `fg probe` use the GPU,
    with every solid of a file.
  - Parts designed here ([reports/DESIGNS.md](reports/DESIGNS.md),
    [reports/FORMULA.md](reports/FORMULA.md)): exact distances, also on the GPU, at 6,000 of 6,000
    test points on four designs.
  - Simulations of a tool against part and fixture, from Python and as `fg simulate`
    ([reports/SIMULATE.md](reports/SIMULATE.md), 2026-12-08): 837 versions of a design a second
    with 100 motions each on a simple block, 209 on a milled test part.
  - The comparison with Open CASCADE and CadQuery is in [reports/RACE.md](reports/RACE.md).
- **Open:** several GPUs, and memory for the largest parts ([OPEN_QUESTIONS.md](OPEN_QUESTIONS.md),
  B13).

### P5. Freeform faces

- **What it is:** faces on trimmed B-spline surfaces, with certified bounds, and on surfaces of
  revolution and of extrusion.
- **Implemented & Measured:**
  - On the processor ([reports/FREEFORM.md](reports/FREEFORM.md), 2026-12-08), its three marks
    pass: no wrong answer against a slow brute-force check, a stated error of at most 0.00035 mm on
    the 89 sound BenchCAD files with freeform faces, and 0.20% of the points of the BenchCAD edit
    set where inside or outside cannot be told.
  - On the GPU ([specs/FREEFORM_GPU.md](specs/FREEFORM_GPU.md), marks F1 to F7, 2026-12-09): near a
    freeform face the GPU gives the whole answer itself. On the middle one of 11 public parts it
    gave 158 times as many answers a second as 8 processor threads, and none of 600,000 checked
    answers was wrong. The widest bound near freeform faces is 0.000334 mm (mark F2).
- **Open:** a solid whose surface passes through itself stays on the processor.

### P4. The web viewer

- **What it is:** upload and viewer, the first client of the engine's service interface. A STEP
  file is dropped on the page and shown as a solid with its face and instance tree. A click probes
  it, a plane cuts it open, and an STL scan of the same part is laid over it. It runs on the
  owner's own computer.
- **Implemented & Measured:** marks 43 to 52 are measured and pass, two of them with a stated
  limit ([reports/P4.md](reports/P4.md), 2026-12-10; [specs/P4.md](specs/P4.md); how to start it:
  [RUNBOOK.md](RUNBOOK.md)). A probe gives the engine's numbers bit for bit at 10,000 points on 4
  test models. Of 2,000 rays the worst lands 3.3e-8 mm off the surface, and none goes through a
  wall. A step of 0.1 mm put into a scan shows as 0.1 mm, within 0.001 mm. On three demo parts the
  outline is there after 0.76 to 0.82 s and the solid after 2.94 to 3.05 s.
- **Open:** the owner's own check, which the brief makes the pass mark of this step.

### P6. Hardening on real files

- **What it is:** every public file through today's engine, which kinds of entity appear and which
  are not supported, larger assemblies, memory for large parts, and the viewer's loose ends
  ([plans/P6.md](plans/P6.md)).
- **Implemented & Measured:** run on 2026-12-09 and 2026-12-10 ([reports/P6.md](reports/P6.md)).
  Items 1, 4, 5, 6 and 7 are done. Item 3 is half done: building takes half the GPU memory it took.
  Item 2 was stopped without a fix. The census covers 1,595 public files. The check for a surface
  that passes through itself now runs on every solid and finds 10, all coil springs whose coils
  overlap. The full suites pass 504 of 504 with both compilers.
- **Open:** items 2 and 3, and the owner's answers to the questions at the top of the report
  ([OPEN_QUESTIONS.md](OPEN_QUESTIONS.md), A11).

The seven steps below were added on 2026-12-10. They are contracts and housekeeping that are cheap
to fix now and costly once more depends on them. The owner decided the same day that they run in
Phase 1, before the Gate 1 review ([DECISIONS.md](DECISIONS.md), U36). All seven, and the first
part of #20, were built on 2026-12-10 ([reports/STEPS_1_TO_7.md](reports/STEPS_1_TO_7.md)). What
each still needs from the owner is in [OPEN_QUESTIONS.md](OPEN_QUESTIONS.md), B17.

### #1. Face ID and tool-role provenance record

- **Goes with:** P3 and P4, then C1 to C3 and M7.
- **Planned / Roadmap (Modelled, not yet measured):** the roles of blends (M7) have their values
  in the record and are not given out yet. Of the zones of a tool assembly, `NON_CENTER_CORE`,
  `NECK_RELIEF` and `HOLDER_TAPER` are held by the record and no test gives them out yet. So later
  phases do not break the binary interface.
- **Implemented & Measured, Phase 2 (2026-12-11):** the role of a swept cut is given out. The
  record of a cut surface is `(swept cut, move, stage of the tool, cut)`, and the zone of the tool
  is the role of that stage: `CUTTING_FLUTE` and `SHANK` are tested (marks 148 and 158,
  [reports/PHASE_2_M1.md](reports/PHASE_2_M1.md)). The 64 bits hold 1,048,576 moves of one cut,
  4,096 stages of one tool and 262,144 cuts, and more is refused by name.
- **Implemented & Measured:** since 2026-12-10 one fixed-size provenance record replaces the flat
  face and instance integers in the answers of the processor and the GPU and in the payloads of
  `fg_service`. It is the tuple `(surface_role, op_id, parent_a, parent_b)` in 8, 20, 18 and 18
  bits: 64 bits, not the 16 bytes first planned (`include/fieldgeom/core/patch_id.h`;
  [DECISIONS.md](DECISIONS.md), U43). The bricks and the GPU's own structures keep their compact
  pair, and the host forms the record. Marks 60 to 65 pass: the layout is pinned, 100,000 seeded
  tuples come back with the same bits, a record of each of the 11 roles goes through the text form
  and the service, and the limits are refused by name
  ([reports/STEPS_1_TO_7.md](reports/STEPS_1_TO_7.md)). Before that step every answer carried `node`, `face` and `instance` in 16 bytes. For an
  imported solid the face is the STEP face and the instance is the assembly occurrence. Ids are
  never given out twice. Step 2 criterion 12, face and occurrence identity, passes: the nearest
  face at between 2,480 and 100,000 points per test model, and 37,391 occurrences in each assembly
  file ([reports/P2.md](reports/P2.md)).
- **How it was checked:** a test pins the size, the alignment and every reserved value. An id of
  every role goes through the text form and the service and comes back with the same bits, and the
  processor and the GPU name the same record at 46,000 points. The drawn surface of the seven
  example shapes has the same SHA-256 as before the change.
- **The widths, answered by the owner on 2026-12-11: 64 bits stay for now** (U46). A node id goes
  up to 1,048,575, a face number to 262,142, and there are at most 262,143 placements. A record of
  16 bytes would lift all three, and would change more than the size: Python holds one whole
  number per answer today. It comes back when the record of a swept cut is designed (C1 to C3).

### #2. Local-frame float32 precision guard

- **Goes with:** P3.
- **Planned / Roadmap (Modelled, not yet measured):** nothing of this step is left.
- **Implemented & Measured:** a query point is moved into the frame of its brick or of its design
  before any float32 coordinate is squared: it reaches the GPU in float64. The translation test of
  2026-12-10 shows it, and the engine needed no change: the same part and the same points, 2,000 mm
  away along x, y and z, give 0 of 46,000 points outside the bound and 0 unlike the origin, and the
  GPU's largest stated bound is the same at both places, between 0.000034 and 0.00078 mm (marks 66
  to 69a, ([reports/STEPS_1_TO_7.md](reports/STEPS_1_TO_7.md))). With the far points rounded to float32 first, 1,202 of 2,000 answers leave their
  bound, so the check can fail. The bricks of an imported solid hold its faces, edges and corners
  relative to the centre of their own cell, and each cell carries an error bound worked out in
  float64 ([ARCHITECTURE.md](ARCHITECTURE.md), section 7.5; [DECISIONS.md](DECISIONS.md), G2 and
  G3). On five public parts the largest stated error is 0.00065 mm, the largest difference from the
  reference 0.00005 mm, and 0 of 2,000,000 checked points are wrong
  ([reports/STEP4.md](reports/STEP4.md)). Near freeform faces the widest bound is 0.000334 mm
  ([specs/FREEFORM_GPU.md](specs/FREEFORM_GPU.md), mark F2). For tool motions the bound is allowed
  to grow with distance, to 0.001 mm at 100 mm (G20).
- **Why it matters (arithmetic, not a measurement):** float32 numbers between 1,024 and 2,048 are
  0.00012 mm apart, and 0.00024 mm apart above 2,048. A point whose three coordinates are rounded
  there, before it is moved into a local frame, is off by up to 0.00011 mm below 2,048 mm and
  0.00021 mm above it. That is a sixth to a third of the 0.00065 mm that the bricks state today.
- **How it was checked:** at +2,000 mm along each axis every answer stays within its stated bound
  of the unmoved answer, no bound understates the difference from the float64 reference, and a
  status changes only where the bound says so (`tests/far_from_origin_test.cpp`).

### #3. Directed rounding behind a trait, and Linux CI

- **Goes with:** P0 and P3.
- **Planned / Roadmap (Modelled, not yet measured):** the engine's own GPU kernels do not use the
  trait yet: interval gradients (#18) and the exact distance through cuts (#19) will. A
  trigonometry of the engine's own, so that every stored result has the same bits on Linux and on
  Windows, is not built: it is a question for the owner ([OPEN_QUESTIONS.md](OPEN_QUESTIONS.md),
  section B).
- **Implemented & Measured:** since 2026-12-10 CUDA's arithmetic with a chosen rounding direction
  (`__fadd_rd`, `__fmul_ru` and the like) is behind one portable header trait, `IntervalMath`
  (`include/fieldgeom/core/interval_math.h`; [DECISIONS.md](DECISIONS.md), G60). Without CUDA it
  falls back to a step of one unit in the last place with `nextafter`. Marks 70 to 73 pass: of
  1,000,000 seeded ranges per operation and type, 0 do not hold the exact result on the processor
  and 0 on the GPU, after one fault of the GPU compiler was found and fixed (G61). The build check
  refuses a rounding call in any other file ([reports/STEPS_1_TO_7.md](reports/STEPS_1_TO_7.md)). On the processor, `Interval` rounds outward
  through that header and never changes the rounding mode (N3). The largest error bound of the
  float64 reference on the test models is 1.87e-12 mm ([reports/P2.md](reports/P2.md)). The bounds
  of the engine's GPU kernels come from one float32 kernel that gives the same bits on the GPU and
  on the processor, with an error budget per cell worked out in float64 (G1, G3, G11), and they
  are tested against the reference. The build has two presets on Windows, MSVC and clang-cl.
  Since 2026-12-11 a third, `linux-clang`, builds with Clang on Ubuntu without a GPU and runs the
  tests on GitHub at every push (mark 74): 551 of 551 pass. The first runs found four things the
  Windows compilers accept and Clang on Linux does not, then one real difference: the C library's
  length of (x, y) is not rounded alike everywhere, and surfaces came out with other bits. The
  engine now takes its own, a square root of a sum of squares (G66). Two stored results still
  differ, because the field takes `tan`, `sin` and `atan` from the C library: 24 of 25 models and 6
  of 7 surfaces are held to the Windows bits on Linux, one model and one surface to Linux bits of
  their own (G67).
- **How it was checked:** on a seeded property test the two implementations of the trait enclose
  the same exact results, and the fallback is never narrower than the true result and at most one
  unit in the last place wider per operation. The Linux job builds without a GPU and runs the
  unit tests (`.github/workflows/linux.yml`, GitHub's own service). Sample files are never in the
  repository, so nothing private can reach it.
- **From the reading of 2026-12-10:** Knoll and others 2009 and Sharp and Jacobson 2022 both leave
  outward rounding out, and both say so. Their ranges are inclusions in exact arithmetic only.
  Ranges computed their way on the GPU count as bounds here only once this step is done
  ([refs/READING_LIST.md](refs/READING_LIST.md)).

### #4. Seam-free, coordinate-invariant canonical primitives

- **Goes with:** P2 and M7.
- **Planned / Roadmap (Modelled, not yet measured):** the equation text of a solid from a STEP file
  without the file's seam edges. Today that text lists every edge of the file, so that it can be
  read back into the same faces (G62).
- **Implemented & Measured:** every canonical primitive is defined by what does not depend on a
  coordinate system: centre, axis, radius, normal. Checked on 2026-12-10, marks 75 to 77
  ([reports/STEPS_1_TO_7.md](reports/STEPS_1_TO_7.md)): each of the seven primitives, put elsewhere and turned onto itself, gives the same
  answers, 0 of 56,000 on the reference and 0 of 14,000 on the GPU unlike. One design written in
  three ways and put in other places has one code and one equation, 0 of 1,100 differ: before the
  step 400 of them gave another equation text, because a round shape that leans was written through
  its own x and y (G62). Sixteen files with round faces, their seams written elsewhere: 0 of 240
  codes differ, and 0 of 80,000 answers. A build check refuses an inverse trigonometric function in
  every module that answers a point. Before that step: the kernels compare angles through sines and cosines taken from
  coordinates and never through inverse trigonometric functions
  ([ARCHITECTURE.md](ARCHITECTURE.md), section 6.4). The fingerprint of a part ignores seams, the
  order in the file and its unit, and stays the same when the part is moved or turned: all four of
  its marks pass ([reports/FINGERPRINT.md](reports/FINGERPRINT.md);
  [DECISIONS.md](DECISIONS.md), G21 to G24). In STEP input the seams are those the file writes, and
  the reader handles them case by case. One such case gave 31 wrong sides on a public file before
  it was fixed (E9).
- **How it was checked:** the same solid written with its seams in other places and in other
  frames gives the same answers and the same fingerprint (`tests/seam_free_test.cpp`).

### #5. `.shape.json` frozen as a flat, versioned wire format

- **Goes with:** P2, part 2b.
- **Planned / Roadmap (Modelled, not yet measured):** profiles and revolves, whose names version 1
  holds back and refuses today. An explicit status for bounds and certainty stays in the answers
  (certified, bound-only, unknown) and is not in the file: a file that stated it could be wrong
  about itself (`specs/SHAPE_FORMAT.md`).
- **Implemented & Measured:** since 2026-12-10 `.shape.json` is locked as a compiled wire format
  with a `schema_version`: flat, acyclic and deterministic, in the way SPIR-V is for shaders.
  Marks 78 to 82 pass ([reports/STEPS_1_TO_7.md](reports/STEPS_1_TO_7.md)): 30 of 30 shape
  files of the repository are valid against the published schema
  (`specs/shape_v1.schema.json`), 62 of 62 bad files are refused by the reader with the stated
  code, 20 of 20 files read and written give the same bytes, and another version is refused with
  a message that names version 1. Before that step: the shape file of step 2b is one fixed JSON form: version, units,
  root, parameters, then the nodes by increasing id, with datums and features beside them
  ([DECISIONS.md](DECISIONS.md), H1 to H10, L1). The same shape gives the same bytes, a number is
  written in the shortest form that reads back to the same float64, and the reader refuses
  everything it does not know. Of 20,000 copies with one random damage, 19,645 were refused and 355
  read as a whole shape, 211 of them a different one (H8). Criteria 23 and 24 pass
  ([reports/P2.md](reports/P2.md)).
- **What was missing for "frozen", and is there now:** a published schema and a promise about
  which versions read which files. Profiles and revolves are reserved by name and not accepted.
- **Open, for the owner at Gate 1:** the promise itself (U44). The member that holds the version
  was `fieldgeom_shape` and is `schema_version` now. The earlier spelling is still read and never
  written, and the ten parts of `speedtest/parts` keep it, because the programs of `speedtest/bin`
  were built before the freeze.

### #20, first part. Shapes written in Python

- **Goes with:** #5, and P2, parts 2b and 2c.
- **Moved here by the owner on 2026-12-10** ([DECISIONS.md](DECISIONS.md), U40). The step was
  listed whole at the end of Phase 3. Its first part runs here, so that the format frozen in #5 is
  tried by a real user while a change is still cheap. The rest stays in Phase 3.
- **Planned / Roadmap (Modelled, not yet measured):** profiles and revolves follow when the format
  accepts them. Blends wait for M7. Features, datums and imported solids from Python are the rest
  of #20, in Phase 3.
- **Implemented & Measured:** since 2026-12-10 a shape is written in Python as functions: the
  seven basic shapes the format accepts, joined, cut, moved, turned, scaled and offset, with named
  parameters (`python/fieldgeom/shapes.py`). The script saves a `.shape.json` that the engine
  reads like any other. Marks 83 to 87 pass ([reports/STEPS_1_TO_7.md](reports/STEPS_1_TO_7.md)):
  17 files of `tests/data` rebuilt through these functions give the bytes the engine writes, one
  script run three times gives the same bytes, the engine reads a file from Python bit for bit
  like the hand-written one at 12,000 points, and 20 mistakes are each refused with a message
  before a file is written. The Python package also loads parts, asks distances and runs
  simulations ([reports/SIMULATE.md](reports/SIMULATE.md)).
- **How it was checked:** the same script gives the same bytes on every run. A shape written in
  Python and the same shape written by hand give the same file. A parameter changed in the script
  changes the shape as expected.
- **Decided in the step (G64):** the Python layer writes the file itself and does not call the
  engine for it. So the format is written in two places, and a test holds them to the same bytes.

### #6. Field certification apart from process data and trajectory kinematics

- **Goes with:** C1 to C3 and Q2.
- **Planned / Roadmap (Modelled, not yet measured):** the module `motion`, with C3. Its name is
  held, and it has no file yet.
- **Implemented & Measured, Phase 2 (2026-12-11):** the module `process` exists: the stock and
  the frames of a setup (#31, #32). The shape of a tool and the solid it sweeps are geometry, in
  the new module `sweep`, which stands under the same check: 17 geometry modules today.
- **Implemented & Measured:** evaluating distances and intervals in space is separate from
  manufacturing context (`op_id`, tool axes, scan tolerances) and from the time derivatives of CNC
  motion (`v`, `a`, `j`, `s`), and since 2026-12-10 the build holds it there. Marks 88 to 90 pass
  ([reports/STEPS_1_TO_7.md](reports/STEPS_1_TO_7.md)): the layering check refuses a header
  or a term of process or motion in the 13 geometry modules, and two planted faults are refused.
  Six designs rebuilt with other node ids give, at 24,000 points, 0 answers with another value,
  bound, direction or status, on the reference and on the GPU. A test pins the five members of an
  answer. No engine code had to change: the modules were layered, the graph is pure data
  ([ARCHITECTURE.md](ARCHITECTURE.md), section 2), and a simulation takes the places of the tool
  tip and returns clearances.
- **How it was checked:** the layering check refuses any process or motion header or term in the
  geometry modules. An `op_id` travels only inside the provenance record of #1, as a number the
  evaluator does not interpret (G65).

### #7. Repository onboarding and reproducibility

- **Goes with:** P0.
- **Planned / Roadmap (Modelled, not yet measured):** nothing of this step is left. An explicit
  `LICENSE` was part of it, and the owner dropped it on 2026-12-11 (U45).
- **Implemented & Measured:** since 2026-12-10 the README holds a compact `.shape.json` with a
  Python example that loads it, measures, simulates and saves a new shape, and a test runs that
  text as it stands. `tools/fetch_test_corpora.ps1` fetches the public STEP files the measurements
  use, each from its own source, and keeps a file only when its SHA-256 is the one in
  `tools/test_corpora.sha256`: 1,596 of 1,596 files fetched and matched (1,496 BenchCAD, 33 NIST,
  63 SolidCraft with their notes, 4 STEPcode). Marks 91 to 93 pass
  ([reports/STEPS_1_TO_7.md](reports/STEPS_1_TO_7.md)). Before that step: one build script, generated test models and 30 shape files are in the
  repository, seven of them examples in `tests/data/shape`, and the README shows the commands. The public files are never committed:
  1,588 at step 2 (1,493 of the BenchCAD edit set, 33 NIST, 58 SolidCraft, 4 STEPcode) and 1,595 in
  the census of P6 ([reports/P2.md](reports/P2.md), [reports/P6.md](reports/P6.md)). There is no
  licence file ([DECISIONS.md](DECISIONS.md), U13).
- **Closed by the owner on 2026-12-11** ("c9 forget it"; [DECISIONS.md](DECISIONS.md), U45): the
  licence. It was the owner's decision, set aside on 2026-12-10
  ([DECISIONS.md](DECISIONS.md), U37; [OPEN_QUESTIONS.md](OPEN_QUESTIONS.md), C9). No `LICENSE` is
  added until then, and the rest of this step did not wait for it. The
  script fetches each set from its own source and redistributes nothing: the repository holds
  addresses and hashes only. The terms of each source are named in the script. For the STEPcode
  files none are stated (P9).

### Gate 1

The owner's review of Phase 1. By the brief it follows P6. Since 2026-12-10 it also follows steps
#1 to #7 (U36) and the first part of #20 (U40). Nothing of Phase 1.5 or of Phase 2 starts before the owner approves Phase 1.
On 2026-12-11 the owner ordered Phase 1.5 built. The writer read that as this gate passed and said so
([DECISIONS.md](DECISIONS.md), U51). The owner has not said it in those words, and the review of Phase 1 can still change
what was built.

## Phase 1.5: three surface paths side by side, inspection and DFM

Added on 2026-12-10. It sits between Gate 1 and Phase 2. All ten of its steps are added steps:
#8 to #12 on 2026-12-10, and #23 to #27 on 2026-12-11 ([DECISIONS.md](DECISIONS.md), U47 and U49).

**Implemented & Measured, 2026-12-11.** The owner ordered all ten steps on 2026-12-11 ([DECISIONS.md](DECISIONS.md), U51),
and all ten are built and measured: [reports/PHASE_1_5.md](reports/PHASE_1_5.md). The pass marks, 94 to 141, are in [specs/PHASE_1_5.md](specs/PHASE_1_5.md). The writer wrote
them before each step, as the order asks, and the owner has not reviewed them yet: every "pass"
below is against a mark the writer set. Nothing of this phase has run on Linux yet. What is still
**Planned / Roadmap (Modelled, not yet measured)** is named under each step.

### #8. Three surface paths side by side: today's triangles, Plan A and Plan B

- **Goes with:** P4.
- **All three paths are kept** ([DECISIONS.md](DECISIONS.md), U41). Step #8 is a measurement
  before it is a choice. Nothing of today's path is removed, replaced or cut down for it:
  `include/fieldgeom/mesh/surface.h`, `src/mesh/surface.cpp`, `fg view`, `apps/service` and the
  surface path of `apps/web` stay as they are, so that the three can be run on identical parts,
  turns of the camera, parameter edits and error tolerances.
  - **Current surface path (Built & Measured):** a triangle surface derived from the field and
    checked against it (`src/mesh/surface.cpp`), drawn from a cache. Its figures are below.
- **Planned / Roadmap (Modelled, not yet measured):**
  - **The choice.** Which path the page starts with, and the targets for the time from an edit to
    the picture and for memory, are set with the owner. Nothing is chosen, and no path is removed.
  - **Plan A with the page's hidden faces.** The direct picture does not follow them yet. The
    page says so and offers the other two paths for that. It follows the cut since 2026-12-11
    (marks 144 and 145, below).
  - **Pieces of plan B that bend with the surface.** A point is drawn as a flat piece. On a wire
    about as thin as the points are apart the flat pieces stand off the surface and draw gaps
    closed (mark 143, below). A piece of second order is not built.
  - **Refill where a region comes into view.** Plan B's cache holds points for the whole part,
    so a turn of the camera shows nothing that is missing and needs no request. A cache of only
    what is seen, refilled as the view moves, is not built.
  - **The single-hit method of Kensler 2006** as a second way to combine the leaves along a ray.
    Built are ray spans from the equations of the pieces, and steps that the field proves free.
  - **The benchmark with perspective cameras, larger pictures and another GPU.** It ran with
    orthographic cameras on the GTX 1080 here.
- **Implemented & Measured, since 2026-12-11** ([reports/PHASE_1_5.md](reports/PHASE_1_5.md), marks 94 to 102 and 142 to 145; module `view`; [DECISIONS.md](DECISIONS.md), G68 to
  G71, G83 and G84). Two more ways to form the surface are built beside the triangles. Each is a request of
  the engine (`Engine::view_direct`, `Engine::witnesses`), a request of the service (`/direct`,
  `/witnesses`) and a position of the page's switch: triangles, direct, points.
  - **Plan A, direct field:** nothing is kept between views except the list of coarse cells that
    may hold surface. A cell is cleared only when the field's answer at its middle, with its
    bound, proves that no surface is in it. A ray skips the cleared cells. Where a design is made
    of planes, balls, boxes, cylinders, capsules and cones, the place a ray enters comes from
    their equations, and the field confirms it. Elsewhere the ray moves in steps that the field
    proves free. Every pixel says what it knows: certified, not proven, open, or nothing.
  - **Plan B, surface witnesses:** a cache of 3D surface points in object space, one for every
    cell that may hold surface. Each point holds its position, its normal, the provenance record
    of step #1 (`PatchId`), its bound and status, its footprint, and up to two straight lines at
    which its piece of the surface ends (below). The page turns and cuts them at once. After an edit only the cells that the boxes of the changed pieces touch,
    `AABB_old U AABB_new`, are filled again.
  - **Plan A on the test parts** (marks 95 to 97): seven parts, four cameras each, one of them in
    perspective, 4,800 pixels a part. 0 pixels where the reference's ray certainly hits and plan
    A shows nothing, 0 where it certainly misses and plan A certifies a hit, 0 certified hits
    farther from the surface than their bound. A plate 0.01 mm thick inside one coarse cell is
    hit by every ray through it.
  - **Plan B on the test parts** (marks 98 and 99): five parts, 13,096 to 24,056 points each. 0
    points off their bound, 0 with another record or another normal than the reference gives
    there. On one plate 2 of 575 certified ray hits lie in cells that the cache lists as open: 56
    of 13,320 cells, where the field could not be pinned down.
  - **Where a point's piece ends** (mark 142, added on 2026-12-11 after the owner saw frayed
    edges, U52): a point stands for the flat disc of its footprint, lying in the surface and cut
    at the lines where its face ends. The lines come from the field. On a box and on a plate
    with a hole, with points 1 mm and 0.37 mm apart, against the equations: 0 lines outside the
    tolerance of an edge, 0 on a point far from every edge, 0 missing, among 1,472 to 5,316
    lines.
  - **The cut in plan A** (marks 144 and 145, added the same day, U52): a direct picture is asked
    with the cut, and a ray that enters the kept side inside the material ends on the cut. On
    three designs and two imports, two cuts and four cameras each, against certified rays: 0
    pixels missed, 0 made up, 0 wrongly on the cut.
  - **Refill after an edit** (mark 100): seven steps of a hole dragged across the edge of a
    plate. After each, the refilled cache equals a cache made from nothing, 0 points differ, the
    ends of the pieces included, with
    392 to 1,136 of about 12,000 cells made again (3.3% to 9.5%). On an imported part with one
    hole resized: 1,136 of 20,988 cells (5.4%), every point within its bound of the edited field.
  - **Side by side** (marks 101 and 102, `fg_surface_paths`, GTX 1080, 4 threads, orthographic
    pictures of 160 x 120 pixels, every picture judged pixel by pixel against rays that the
    float64 reference follows):
    - **A hole dragged across the edge of a plate**, a design, seven steps. From the edit to the
      picture, on average: triangles 0.039 s, direct 0.013 s, points 0.015 s refilled (0.025 s
      from nothing). The edit itself took 0.0001 s. A turn of the camera: direct 0.009 s,
      triangles and points no request. Wrong pixels in 12 pictures of 19,200: direct 0;
      triangles 1 pixel drawn closed in one picture; points, drawn by their pieces (mark 143),
      22 in all and at most 3 in a picture, none of them a gap drawn closed. Drawn as round
      dots, as they were before, 160 to 287 pixels a picture were drawn closed.
    - **A public torsion spring with freeform faces**, from the side and at 30 and 12 degrees to
      its axis. First picture: triangles 2.490 s (83,484 triangles, 956,064 points of the field),
      direct 0.146 s, points 0.140 s (9,707 points). A view at a grazing angle: direct 0.214 s
      and 0.314 s. Wrong pixels: direct 0 in all three pictures, every hit certified; triangles 2
      pixels of material drawn open in one picture and 1 pixel from behind the first wall in
      another; points 188 to 265 pixels drawn closed, where 792 to 1,066 pixels meet the part
      (as round dots 457 to 565). Mark 143 asks for under 1 in 100 and is not met on the spring.
    - **Memory.** On the GPU: nothing for the plate, which its formula answers, and 112.7 MB of
      bricks for the spring, the same for the three paths. In the page: 0.07, 0.46 and 0.83 MB
      for the plate (triangles, one direct picture, points), 2.08, 0.46 and 0.53 MB for the
      spring.
    - **Not measured:** a public coil spring, the first choice. Its triangles were not finished
      after 24 minutes, and the runs were stopped.

  From before, and unchanged: the picture is a triangle mesh that the engine draws from the field
  and checks against it ([DECISIONS.md](DECISIONS.md), V1 to V4). A click is a ray through the
  field itself: of 2,000 rays the worst lands 3.3e-8 mm off, and none goes through a wall
  ([reports/P4.md](reports/P4.md), mark 44). What the mesh costs:
  - 839 ms for the picture of a STEP part on the GPU, average of 8 designs, against 11 ms for Open
    CASCADE, which lays triangles on the faces it knows ([reports/RACE.md](reports/RACE.md)).
  - Flat faces take 40 to 79% of the points asked and 45 to 82% of the triangles on four public
    parts drawn on the processor ([OPEN_QUESTIONS.md](OPEN_QUESTIONS.md), A11).
  - Through the viewer: outline after 0.76 to 0.82 s and solid after 2.94 to 3.05 s on three demo
    parts (mark 50). For an assembly of 6,391 faces, 1.53 s to the solid and 1.62 s for a cut of
    442,400 points ([reports/P6.md](reports/P6.md)).

  A parameter is changed from the command line (`--set`), from Python, and since #25 and #26 in
  the viewer.
- **How it was checked:** marks 94 to 102 of [specs/PHASE_1_5.md](specs/PHASE_1_5.md). Time from the edit to the picture on the drag.
  Wrong pixels of every picture against rays that the float64 reference follows. Memory on the
  GPU. No path has to win. The targets are set with the owner.
- **Open (our note):** where Plan A is evaluated. It is built in the engine, so every view still
  has to reach the page: colour alone is 0.50 GB a second at 1080p and 60 Hz, by the arithmetic
  of X1. In the page, it would be a second evaluator in float32, which V1 decided against. The
  benchmark gives the size of one picture and the time of one view, and the owner's targets have
  to settle it.
- **From the reading of 2026-12-10 (our notes,** [refs/READING_LIST.md](refs/READING_LIST.md)**):**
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
  Huang 2024 ([REFERENCES.md](REFERENCES.md)). Ruled out: warping depth images
  ([DECISIONS.md](DECISIONS.md), X1).

### #9. Scan read-outs by status, and coverage per face in both directions

- **Goes with:** P4 and Q5.
- **Planned / Roadmap (Modelled, not yet measured):** nothing of this step is left. Inspection
  planning and reports are Q5.
- **Implemented & Measured:** since 2026-12-11 heat maps and headline numbers keep certified
  deviations apart from samples where the field only gives a lower bound. A second pass runs the
  other way, from each CAD face to the scan, and reports how much of every `Face ID` the scan
  covers. A face with 0% is flagged: a boss that is missing, or a place the scanner did not see
  ([reports/PHASE_1_5.md](reports/PHASE_1_5.md), marks 103 to 106; `scan/compare.h`, the service's `/deviation`, the page's map card).
  - The certified numbers come from certified samples only, and the three classes (certified,
    bound only, unknown) add up to the number of samples.
  - A scan of a test part with one boss left out: 12,624 points on 8 faces, the 2 faces of the
    boss at 0% and flagged, every other face at 99% or more. Faces inside a region cut out of a
    scan are at 0%.
  - Through the service, a scan of the test box with a step of 0.1 mm: 35,866 samples, all
    certified. Coverage: 19,241 of 24,915 points, 2 of 6 faces not seen.
  - A point of the part counts as shown only by a triangle of the scan whose plane is within 60
    degrees of the part's surface there ([DECISIONS.md](DECISIONS.md), G72).

  From before, and unchanged: steps of +0.1 and -0.1 mm put into a scan of a test box show as
  +0.1 and -0.1 mm, within 0.001 mm ([reports/P4.md](reports/P4.md), mark 47).
- **How it was checked:** marks 103 to 106 of [specs/PHASE_1_5.md](specs/PHASE_1_5.md). A scan of a test part with one boss removed
  reports that boss's faces at 0%. A scan with a known step reports it under "certified" only
  where the status is certified.

### #10. Principal curvature on the winning leaf, and crease checks by Face ID

- **Goes with:** C4 and M7.
- **Planned / Roadmap (Modelled, not yet measured):** curvature on a cut surface, added by the
  owner on 2026-12-11 ([DECISIONS.md](DECISIONS.md), U60), strictly leaf by leaf. Today the
  request is refused there by name. It runs with C3, in milestone 3.
  - **Where one pass wins**, one move and one stage of the tool: the principal curvatures of
    the swept surface in closed form. A stage moved along a straight line sweeps a surface
    that is straight along the move: one curvature is zero, and the other is that of the
    outline of the stage seen along the move. For a ball end it is one over its radius. Along
    an arc (C3) a ball end sweeps a canal surface, a piece of a torus.
  - **Where the record changes**, at a ridge between two passes: the dihedral angle of the two
    pieces, as at the edge between two faces today. No curvature is given across a ridge.
  - Nothing of second order is carried through the tree, and nothing of it runs on the GPU
    (X4).
  - Draft marks, to be confirmed before it starts: [specs/PHASE_1_5.md](specs/PHASE_1_5.md),
    section #10.
- **Implemented & Measured:** since 2026-12-11 the principal curvatures `k1` and `k2` are read in
  closed form on the analytic face that wins: plane, ball, cylinder, cone and torus. On a freeform
  face the second derivatives of that one face are worked out, only on demand and only at the
  point asked. Where the `Face ID` changes, the dihedral angle is checked, so a sharp concave
  pocket corner of 90 degrees, where the curvature of both faces is zero, is caught together with
  tight smooth fillets ([reports/PHASE_1_5.md](reports/PHASE_1_5.md), marks 107 to 111; `query/curvature.h`, `brep/curvature.h`, creases
  in `mesh/export.h`; [DECISIONS.md](DECISIONS.md), G73).
  - Closed forms against the radii the test shapes were made with: 11 answers, largest relative
    error 1.9e-16.
  - The local evaluation on B-spline faces that are a cylinder, a sphere and a torus exactly:
    largest relative error 1.2e-8. Every answer names its method.
  - Every concave edge of a sharp test pocket is concave at 90 degrees within 1e-9, and a fillet
    that meets its wall smoothly is no crease.
  - One curvature costs one evaluation of one face. The build's layering check refuses anything
    of second order in the GPU's code.
  - `fg probe --curvature`, the service and the page give the engine's own answer.

  A curvature is answered on the surface, or within 0.001 mm of it, not at a point away from it.
- **How it was checked:** marks 107 to 111 of [specs/PHASE_1_5.md](specs/PHASE_1_5.md): closed-form values against the known radii of
  the generated test models, and every concave edge of a test pocket reported with its angle.
- **Ruled out:** Hessians carried through the whole tree on the GPU, third derivatives, and hole
  checks by integrating curvature ([DECISIONS.md](DECISIONS.md), X4 to X6). On the processor,
  curvature by automatic differentiation through the tree, as in Fayolle and Maltsev 2025, stays
  available as an independent check of the closed forms.

### #11. Relations between bodies, and DFM queries

- **Goes with:** Q2 and Q5.
- **Planned / Roadmap (Modelled, not yet measured):** reach along rays in a cone around a
  direction. The option is in the code (`dfm::ReachOptions`) and no test measures it yet. The
  path of a tool and the cutting force are Phase 2 (C3, #17): these checks are geometry only.
- **Implemented & Measured:** since 2026-12-11 four checks, all built on the queries of Phase 1
  ([reports/PHASE_1_5.md](reports/PHASE_1_5.md), marks 112 to 117; `dfm/dfm.h`, `fg dfm`, the service's `/dfm`, the page's panel "Checks
  for making it"):
  - **Clearance and interference** between a part and its fixture, with certified bounds. Plate
    and block with a gap of 0.75 mm: answer [0.700608, 0.75]. Two spheres with a gap of 2:
    [1.999, 2]. A turned pair with a gap of 9: [8.98, 9]. Bodies that overlap are reported as
    cutting each other, with a point inside both.
  - **Local wall thickness** between opposite faces. A tray with a 2 mm wall and a 1.5 mm floor:
    2 and 1.5 within their bounds, and both listed under a threshold of 2.5 mm.
  - **The radius of internal corners against an endmill.** A pocket with 3 mm corner fillets: a
    tool of radius 2.5 fits everywhere, and one of radius 4 is refused at exactly the four
    corners, each with its radius.
  - **What a setup can reach, undercuts included.** A part with an undercut: from above its
    undercut faces are at 0% and its top faces at 100%, and from the side the side hole is
    reached.

  A check takes the longest side over 96 as its spacing when none is given, and every answer
  states its spacing: what is smaller than the spacing can be missed ([DECISIONS.md](DECISIONS.md), G74).

  From before, and unchanged: a simulation returns the least clearance of a tool against part and
  fixture, with its bound: 837 versions of a design a second with 100 motions each on a simple
  block, 209 on a milled test part ([reports/SIMULATE.md](reports/SIMULATE.md)). The tool is a set
  of balls ([DECISIONS.md](DECISIONS.md), G18, G36).
- **How it was checked:** marks 112 to 117 of [specs/PHASE_1_5.md](specs/PHASE_1_5.md).
- **Note:** where two parts touch, the engine certifies nothing and says so (bound-only). A
  clearance of zero is therefore reported as a bound with the word "touching", not as a number.

### #12. Dual contouring with sharp edges from Face IDs (for utility and export meshes only)

- **Goes with:** the meshing of M7.
- **Planned / Roadmap (Modelled, not yet measured):** nothing of this step is left. Meshes with a
  certified tolerance, as 3MF and STL, are #22. Whether a mesh becomes an export only, and not
  the display, is the choice of #8, and it is not made.
- **Implemented & Measured:** since 2026-12-11 a mesh for export and for utilities
  (`mesh/export.h`, `fg mesh`) puts a corner of its triangles on an edge of the part wherever the
  crossings of a cell name different `Face ID`s: on the line where two faces meet, and on the
  point where three or more meet, found on the faces' own surfaces by their tangent planes.
  Creases are not guessed from a threshold on normals. It stands beside the display mesh and
  replaces nothing of it ([reports/PHASE_1_5.md](reports/PHASE_1_5.md), marks 118 to 121; [DECISIONS.md](DECISIONS.md), G75).
  - Box: 180 corners on its edges and 8 on its corners, all exactly there. Plate with a hole:
    112 corners on the rims, the farthest 1.8e-15 mm off.
  - A tight round of one record gets no edge. A crease of 5 degrees between two records stays
    sharp.
  - `fg mesh box.stp`: 47,900 triangles, 780 corners on an edge of the part, 8 on a corner, 0
    open sides. Every triangle has its record.

  The display mesh is as before: dual contouring on an octree that is refined by the smooth
  pieces of the shape and checked against the field while it is made ([DECISIONS.md](DECISIONS.md), V2 and V3). Its
  triangles carry patch ids. What it costs is under #8.
- **How it was checked:** marks 118 to 121 of [specs/PHASE_1_5.md](specs/PHASE_1_5.md).
- **Draws on:** Ju 2002 ([REFERENCES.md](REFERENCES.md)).

### #23. Round features recognised on an imported part: holes, bores and cones

- **Goes with:** #11, #24, C4 and M7.
- **Added by the owner on 2026-12-11** ([DECISIONS.md](DECISIONS.md), U47), and built that day on the owner's order (U51).
  The marks are in [specs/PHASE_1_5.md](specs/PHASE_1_5.md), numbers 122 to 125. The draft they grew from is
  [specs/STEPS_23_24.md](specs/STEPS_23_24.md).
- **Planned / Roadmap (Modelled, not yet measured):**
  - **Precision and recall on the public files.** No true list of the features of the public STEP
    files exists here, so neither is counted on them. What is counted on them is the second check
    by rays (below). Where the true lists come from, and the values to reach, are open with the
    owner.
  - **A test part for one case of the owner's list:** an inner bore that comes close to the outer
    rim of its face and to a ring of bolt holes beyond it.
  - **Counterbores and drilled points as features of their own.** Today a counterbore is read as
    a recognized narrow hole and an unsupported wide wall, and a drilled hole with a conical
    point is unsupported.
- **Implemented & Measured** ([reports/PHASE_1_5.md](reports/PHASE_1_5.md), marks 122 to 125; [DECISIONS.md](DECISIONS.md), G76):
  - **Where it lives.** In the engine's feature layer (`feature/recognise.h`). `fg features`, the
    C++ and Python API and the service give the same answer. The web viewer shows what the
    service sends and recognises nothing itself.
  - **What is recognised.** Round holes, bores, and conical features such as a countersink or a
    conical seat, from the faces of the imported solid: their surfaces, edges and neighbours, and
    the provenance record of step #1. A recognised feature has its kind (`hole`, `countersink`,
    `seat`, `boss`, `cone`, `round_wall`), its faces, its axis, its radius, where it starts and
    ends, and whether it goes through.
  - **Void against material.** A cylinder or a cone is the wall of a hole when the material lies
    outside it, and the side of a boss, a pin or a spigot when the material lies inside it. The
    side is read from the orientation of the face in the file and checked against the sign of the
    field on both sides of the face. A cylinder is never taken for a hole because its rims are
    circles. A round surface that the file splits into several faces is put together by axis and
    radius before it is judged.
  - **Three states, each with its reason.** `recognized`, `ambiguous` and `unsupported`. On the
    test parts: a hole across a round bar and the bar it crosses, a drilled hole with its conical
    point, a counterbore, walls that go a quarter of the way round, and a plain round bar are
    each `ambiguous` or `unsupported` with the reason, and none is `recognized`.
  - **Nothing is repaired or guessed.** An ambiguous feature is reported as it is found. The file
    is not healed, and no topology is settled in silence.
  - **Measured.** On `plate_features.stp`, whose features the generator made: 11 round walls, 8
    recognized of the 8 clean ones made, recall and precision 100%, 3 unsupported, with 2,926
    questions to the field. No boss, pin or half of a split wall is a recognized hole.
  - **Measured on public files.** 195 files of NIST, STEPcode, SolidCraft and BenchCAD, 218
    solids: 760 round walls recognized, 39 ambiguous, 3,743 unsupported. The 648 recognized
    holes and 3 recognized bosses were checked a second way, by counting crossings along rays:
    0 wrong, 0 without an answer. The reasons of the unsupported walls were not counted.

  From before, and unchanged: for every face of an imported part the engine gives the surface with
  its axis and radius, the edges and the neighbours, and the viewer shows them
  ([reports/VIEWER_FIXES.md](reports/VIEWER_FIXES.md), item 10). The feature layer of P2 checks the features that a design
  declares, among them holes, countersunk holes and bosses, and gives each a state
  ([reports/P2.md](reports/P2.md), criteria 25 to 29).
- **How it was checked:** marks 122 to 125 of [specs/PHASE_1_5.md](specs/PHASE_1_5.md). A boss, a pin, a spigot or a piece of a split
  face that is reported as a `recognized` hole is a false positive, and the mark for these is 0.
  Every case of the list above that a test part holds is `ambiguous` or `unsupported` with its
  reason, and never `recognized`.
- **Ruled out:** a B-rep modelling kernel, healing or silent repair of the file, and recognition
  written into the web viewer. U39 and X1 to X8 stand as they are.

### #24. Edits of a recognised feature as field operations, with undo: resize, move, remove

- **Goes with:** #23, #19, C1 and M7.
- **Added by the owner on 2026-12-11** ([DECISIONS.md](DECISIONS.md), U47), and built that day on the owner's order (U51).
  The marks are in [specs/PHASE_1_5.md](specs/PHASE_1_5.md), numbers 126 to 130.
- **Planned / Roadmap (Modelled, not yet measured):**
  - **Saving an edited import.** An edit lives in the open model and is not saved: writing an
    edited part as a shape file that names the imported solid, and opening it again, is not
    built.
  - **Removal of a pocket, and a new direction of the axis.** Removal plugs a round hole or takes
    a boss away. A pocket is not recognised yet, so it cannot be removed. A move is square to
    the feature's axis: the axis keeps its direction.
  - **Exact distance near the cut.** Near an edited cut an answer is a lower bound and says so.
    The exact distance through cuts is step #19.
  - **The outline and the code of an edited import.** The outline edges drawn for an edited
    import are those of the file, and the code that `fg fingerprint` gives is of the part as the
    file gives it: the answer says that edits are left out.
- **Implemented & Measured** ([reports/PHASE_1_5.md](reports/PHASE_1_5.md), marks 126 to 130; `feature/edit.h`, `api/document.h`; [DECISIONS.md](DECISIONS.md),
  G77 to G79):
  - **The edits.** On a feature that #23 reports as `recognized`: a new radius, a new centre, and
    removal. An edit of an `ambiguous` or `unsupported` feature is refused with the reason.
  - **As field operations.** The imported solid stays one leaf of the field graph and is not
    changed. A removal joins a plug on. A new size or place joins the plug on and takes a cutter
    away. No face of the file is moved, trimmed or stitched, the STEP file is never written, and
    no B-rep modelling kernel is built.
  - **With undo.** Every edit is one command of the history, with undo and redo. Five edits, each
    undone and redone: the fingerprint of the field graph, the text of the shape and the answers
    at 600 points are those of the step before, bit for bit.
  - **States, and nothing in silence.** After every edit each feature has a state: `ok`,
    `changed` or `broken`, and `ambiguous` with a boundary reason when the new size or place
    reaches an outer boundary or a neighbouring feature. Every neighbour that an edit touches is
    named in the answer. The edit is applied and reported, not refused.
  - **Bound honesty.** 4,000 points near the edited feature, for the part as imported, a hole
    resized from 3 to 4.5 and to 2, moved by (3, 2), and removed: 0 outside the stated bound, and
    0 answers certified and wrong. Near the cut 814, 1,438, 920 and 1,250 of the 4,000 points are
    labelled bound only.
  - **Provenance.** A face that an edit makes names its edit, and an untouched face keeps its
    record bit for bit. With the part placed twice in an assembly: 5,729 points away from the
    edit, 0 records differ. The record keeps its width of 64 bits (U46).
  - **The three surface paths stay.** An edited part is drawn by all three (U41). After a resize
    of one hole of `plate_features.stp` the kept points were made again in 1,136 of 20,988 cells.

  From before, and unchanged: for a design, sizes have names and can be changed, edits are
  commands with undo and redo, and every declared feature has a state after each edit
  ([reports/P2.md](reports/P2.md), criteria 25 to 29). The field graph has a node kind for an
  imported solid, and the shape file can name one by the hash of its content
  ([specs/SHAPE_FORMAT.md](specs/SHAPE_FORMAT.md)).
- **How it was checked:** marks 126 to 130 of [specs/PHASE_1_5.md](specs/PHASE_1_5.md): distances and labels near an edited feature
  against the closed form and against the same part written as a design with the new size, the
  record of every sampled face, the state of every feature, and the fingerprint after an undo.
- **Open with the owner:** whether an edit that reaches a neighbour should be refused. It is
  applied and reported today.
- **Ruled out:** B-rep modelling operations on the file, silent repair of ambiguous topology,
  and replacing or removing any of the three surface paths of #8. U39 and X1 to X8 stand as they
  are.

### #25. Viewer and service surface for the engine controls that exist

- **Goes with:** P4, #24, #26 and #27.
- **Added by the owner on 2026-12-11** ([DECISIONS.md](DECISIONS.md), U49), and built that day on the owner's order (U51).
  It is kept focused: it shows what the engine can do with one open model.
- **Planned / Roadmap (Modelled, not yet measured):** nothing of this step is left.
- **Implemented & Measured:** since 2026-12-11 these controls of the engine are reached through
  `fg_service` and shown in `apps/web` ([reports/PHASE_1_5.md](reports/PHASE_1_5.md), marks 131 to 134; [DECISIONS.md](DECISIONS.md), G80):
  - **Named design parameters and sizes.** The list of the parameters of a design with their
    values, a change of a value (what `--set` does on the command line), and the sizes of the
    shape behind a clicked face where there are any.
  - **Declared features with their state.** Every feature with `ok`, `changed` or `broken`, the
    reason and the remedy. For an imported part, the round features of #23 with their state and
    the edits of #24.
  - **Undo and redo** for edits of parameters and features. Three edits through the service,
    undone one by one and redone: the answers at 600 points are the same bits at every step.
  - **The full 64-bit provenance record** (`PatchId`) when a face is inspected.
  - **The fingerprint check** (`--check`) beside the code and the equation.
  - **Datums and design notes** in the side panel.
  - **The look of the page, changed on the owner's word of 2026-12-11** (U52, U53). The page no
    longer shows the loosest seams, the fingerprint check and the curvature under a click: they
    are switched off in one place (`SHOWN` in `apps/web/src/doc.ts`), and the engine, the
    service and the code that draws them stay. The left side reads from the top: what was read,
    not read, parts and faces, checks for making it, fingerprint, and last the edits, which
    fold. The readout of a click is three groups that fold: place and distance with the step
    from the spot before, what is there with its record, and the face in numbers, which starts
    folded. A link can name the way the page starts with (`#surface=triangles`, `direct`,
    `points`). A link that names none starts with the points (U54).

  For the same file the service gives what the engine and the command line give. The built page
  was driven in a browser against the built service, and every step worked: a size typed into
  the page, the three positions of the switch, undo, the round features of an import, an edit of
  one, and the stale marks. Two faults of the page were found that way and fixed
  ([reports/PHASE_1_5.md](reports/PHASE_1_5.md), mark 134).
- **Kept out of the interactive viewer, on purpose:** heavy sweeps over many versions of a design,
  full sweeps of a tool through many motions against part and fixture, and bulk point batches
  (`--points`). They stay in the command line, in Python, or in background jobs, so that the page
  is not crowded. A test lists the 26 requests of the service, and none is one of these.
- **How it was checked:** marks 131 to 134 of [specs/PHASE_1_5.md](specs/PHASE_1_5.md).
- **Ruled out:** any change to how the surface is formed (U41). U39 and X1 to X8 stand as they
  are.

### #26. Warm re-evaluation in place when a parameter changes

- **Goes with:** #25, #8, #21 and #24.
- **Added by the owner on 2026-12-11** ([DECISIONS.md](DECISIONS.md), U49, the owner's addition 1), and built that day on
  the owner's order (U51).
- **Planned / Roadmap (Modelled, not yet measured):** nothing of this step is left. The command
  line still applies `--set` to a file it has just read, in a new run each time: it has no model
  that stays open.
- **Implemented & Measured:** since 2026-12-11 a loaded model is evaluated again in place when
  its parameters change (`api::Document::set`, the service's `/set`, the size fields of the
  page). What is loaded stays warm. Nothing is read from disk again, the model keeps its number
  and its tab, and the page shows the change without a reload ([reports/PHASE_1_5.md](reports/PHASE_1_5.md), marks 135 to 137).
  - **The same answers.** After a change of two sizes of `milled_part.shape.json` in place,
    2,000 points give the bits of the same file read cold with those values, in the engine and
    through the service. On the GTX 1080: 4,000 of 4,000 points answered by the GPU, 0 outside
    the stated bound of the reference for the file read cold, widest bound 0.00075 mm.
  - **The time.** Through the service the change took 0.0011 s for the request, 0.0006 s of it
    in the engine. The same file opened cold as a new model: 0.053 s. Bringing the changed model
    to the GPU took 0.003 s.

  From before, and unchanged: the engine gives the same design with other values for some of its
  parameters, and works out again only the faces that changed (`api::changed`; from Python,
  `Scene.changed`). A simulation takes many versions of a design in one call, with the engine kept
  loaded: 837 versions a second with 100 motions each on a simple block, 209 on a milled test part
  ([reports/SIMULATE.md](reports/SIMULATE.md)).
- **How it was checked:** marks 135 to 137 of [specs/PHASE_1_5.md](specs/PHASE_1_5.md): after a change in place, every answer equals
  the answer of the same file read cold with that value, bit for bit on the processor and within
  the stated bound on the GPU, and the time is measured against the cold reload.
- **Note:** how much of the drawn surface can be kept after a change is measured in #8, which
  compares the three surface paths on parameter edits. This step does not choose among them.

### #27. A "dirty, re-check needed" mark on earlier results after an edit

- **Goes with:** #25, #26, #9, #11 and #24.
- **Added by the owner on 2026-12-11** ([DECISIONS.md](DECISIONS.md), U49, the owner's addition 3), and built that day on
  the owner's order (U51).
- **Planned / Roadmap (Modelled, not yet measured):** nothing of this step is left.
- **Implemented & Measured:** since 2026-12-11 an open model has one state number
  (`api::Document`). It goes up with every edit, undo and redo included, and never comes back to
  an earlier value. Every result of the service is stamped with the number it was made on: a scan
  overlay, a clearance check, a wall check, a picture. A result whose number is not the model's
  is shown as "dirty, re-check needed" until it is run again, and a stale result is never shown
  as current ([reports/PHASE_1_5.md](reports/PHASE_1_5.md), marks 138 to 141; [DECISIONS.md](DECISIONS.md), G79).
  - After an edit of `plate_features.stp`: a scan overlay, a clearance check and a wall check
    are marked, 3 of 3, and 0 are shown as current. After each was run again: 0 of 3 marked.
  - An undo does not clear a mark. Back on the state the first results were made on, the earlier
    6 of 6 results are still marked, so that the user can move forward again with a redo and
    nothing is taken for current by mistake (the owner's answer of 2026-12-11, [DECISIONS.md](DECISIONS.md), U50).
  - A stale result stays listed with its mark, and the service starts no job by itself.
- **How it was checked:** marks 138 to 141 of [specs/PHASE_1_5.md](specs/PHASE_1_5.md).
- **Ruled out:** hiding or silently re-running a stale result. It is marked, and the user decides
  when to run it again.

## Phase 2: cuts, and CAM for the shop floor

**Started on 2026-12-11, on the owner's order** ([DECISIONS.md](DECISIONS.md), U57). C1 to C4 and
Gate G1 are the brief's steps. #13 to #17 were added on 2026-12-10: calibrated tools, checking
G-code before the machine runs it, and integrals with bounds. #29 and #30 were added on
2026-12-11 (U55): the same bits on every operating system, and one panel for designs and
imported parts. #31, #32 and #33 were added the same day as engineering and safety items (U56):
how the stock is held and what its answers may claim, frames across several bodies, and the
limits of memory and time. The fourth item of that word, integrals with bounds and cutter
engagement, is step #16.

**The order is the owner's, in four milestones, with a stop and a report after each (U57):**

1. **Specs and foundations: #31, #32, #33 and C1.** Built on 2026-12-11
   ([specs/PHASE_2_M1.md](specs/PHASE_2_M1.md), [reports/PHASE_2_M1.md](reports/PHASE_2_M1.md)).
2. **Culling at scale: C2** ([specs/C2.md](specs/C2.md)). Built on 2026-12-11
   ([reports/PHASE_2_M2.md](reports/PHASE_2_M2.md)).
3. **Design with AI, then playback, G-code and the early CAM steps.** First the four steps the
   owner added on 2026-12-11 (U58): #34, the first part of #21, #35 and the second part of #20.
   Then C3, C4, #15, #16, #29 and #30 ([specs/C3.md](specs/C3.md)). On 2026-12-11 the owner
   set what C3, C4, #16 and the first part of #21 hold, and extended #10 to cut surfaces,
   which runs with C3 (U60). Nothing moved in the order.
4. **The gate, and the measured tool: Gate G1, then #13 and #14.** The work stops and reports
   before this milestone, so that the owner confirms the gate and gives the presetter's files.

**Tools are nominal until milestone 4**, by the owner's word: ball, flat and bull ends as stacks
of round stages in `(r, z)`, every number an interval and every stage with its zone of the tool,
so that a tool measured on a presetter plugs in as the same thing with wider intervals. #17 is
not named in the order of milestones. It stands after #14, because its force half wants the
measured tool.

**The four steps for design with AI (U58).** The engine is fast at changing a design and
checking it, and slow at a first draft: it has no fillet and no shell, and a language model
knows other tools' words better than ours. The four steps turn the first draft into a search
that runs on the speed the engine has: the design carries its requirements and the engine
referees every variant (#34), each check says how it changes with each size (#21, first part),
rounded edges and shells become exact features (#35), and designs are written in words the
models already know (#20, second part). They stand before C3 because C3 defines the flags for
gouges and collisions, which are verdicts of the same kind as #34's, and because milled parts
have corner radii.

### #31. Stock state during sweeps and cuts, with the status of every answer kept honest

- **Goes with:** C1, C2, C3 and #19, and [ARCHITECTURE.md](ARCHITECTURE.md), sections 3.2, 7.4
  and 8.
- **Added by the owner on 2026-12-11** ([DECISIONS.md](DECISIONS.md), U56), as an engineering and
  safety item of Phase 2: "Explicit stock-state handling during sweeps/cuts: Clarify how stock state and swept cuts are represented and keep exact vs. lower-bound status honest where `max(A, -B)` or sweeps only provide bounds."
- **Implemented & Measured (2026-12-11, milestone 1;
  [reports/PHASE_2_M1.md](reports/PHASE_2_M1.md), marks 153 to 158):**
  - **How the stock is held** (`fieldgeom/process/stock.h`). The stock is a node of the graph:
    the starting shape minus one swept solid for every cut, `max(A, -B)` with negative inside.
    The stock after move `i` is state `i`, state 0 is the starting shape, and every answer names
    the state it was made on. Each of the 8 states of a stock of 7 moves gives, at 300 points,
    the bits of a stock built with only those moves.
  - **What an answer may claim.** In the material the answer is the true distance, certified: at
    1,500 points it is within 4.3e-14 mm of an independent reference. In the air it is a lower
    bound, and exact only with a witness, a point of the surface found that near: of 600 points
    in what was cut away, 452 were exact with a witness and 148 a lower bound, and 25,104 tries
    found no material nearer than an answer allows. Above the ridge between two passes the
    answer is bound-only and says "at least". Above the middle of a groove it is certified.
  - **Limits.** "Is it above this, is it below that" is answered yes or no only where the bound
    of the value proves it, and "cannot say" otherwise.
  - **Leaving moves out changes no bit**: 1,000 points and 1,000 boxes on a cube with 60 moves,
    0 answers differ, and 3.6 of the 60 moves were asked for each point.
- **Planned / Roadmap (Modelled, not yet measured):**
  - **The spatial cache** that keeps a list of leaves for each cell and prunes it. C2 built
    the index of the moves another way: a tree of rounded boxes, which also gives the first
    move that may have reached a region ([reports/PHASE_2_M2.md](reports/PHASE_2_M2.md)).
    Lists of moves for each cell of space are left for later ([DECISIONS.md](DECISIONS.md),
    G106).
  - **Where the status goes.** The deviation map, the flags for gouges and collisions, the
    engagement and the first-cut move of C3 each say whether they rest on an exact value or on a
    bound. The answers they will be made from exist. The map and the flags do not.
  - A closest point for a point in the material is not given.
- **Where it stands in the order:** first in Phase 2, in milestone 1. The first cut already reads
  a stock after two passes, so the rule for what its answer may claim comes before it.
- **Open (our note):** the places where two cuts meet stay bound-only, and say so, until #19 in
  Phase 3 gives exact distances there. The record of a cut face is designed: it names the move,
  the stage of the tool and the cut, and it fits the 64 bits. Whether that settles the width of
  the record is the owner's to confirm ([OPEN_QUESTIONS.md](OPEN_QUESTIONS.md), step #1).

### #32. Frames of several bodies: explicit transforms and precision rules from machine zero to the tool

- **Goes with:** #2, #11, C3, #13 and #14, and the project model
  ([ARCHITECTURE.md](ARCHITECTURE.md), sections 7.5 and 12.4).
- **Added by the owner on 2026-12-11** ([DECISIONS.md](DECISIONS.md), U56), as an engineering and
  safety item of Phase 2: "Multi-body coordinate frames & precision rules: Define explicit transforms and local-frame `float32` / interval-bound rules across machine zero, fixture, stock, and tool so large coordinates or multi-part assemblies do not lose precision or mix frames."
- **Implemented & Measured (2026-12-11, milestone 1;
  [reports/PHASE_2_M1.md](reports/PHASE_2_M1.md), marks 159 to 163):**
  - **A written chain of frames** (`fieldgeom/process/frames.h`). Every frame has a name and is
    placed in one other frame, and the chain ends at machine zero. A fixture, the stock on it and
    a tilted work frame are frames like any other. A cut is programmed in a frame of its own,
    with the tool's axis along that frame's `+z`, so a 3+2 setup is a frame that is tilted.
  - **No mixing.** A point says which frame it is in, and so does a field. A point of one frame
    asked of a field of another is refused, and the message names both. Asked to, the engine
    moves the point through the chain.
  - **Precision rules.** A transform between two frames is an enclosure in float64. A moved point
    lands in a box, the field is asked at its middle, and the radius of the box is added to the
    error bound of the answer.
  - **Measured.** The same stock, tool and moves 1,000, 10,000, 100,000 and 1,000,000 mm from
    machine zero, turned 30 degrees and with the work frame tilted 20 degrees, give at 1,500
    points the answers of the setup at machine zero within the bounds they state, with 0
    statuses changed. The widest bound grows from 6.1e-10 mm at machine zero to 7.7e-9 mm at
    1,000,000 mm, which is 66 steps of a float64 at that distance. With the far points rounded to
    float32 first, 563 of 563 certified answers leave their bounds, by up to 0.00012 mm: the
    check can fail.
  - **From before, for one part (#2):** a query point is moved into the frame of its brick in
    float64 before any float32 number is squared, and the same part 2,000 mm away gives 0 of
    46,000 points outside the bound.
- **Planned / Roadmap (Modelled, not yet measured):**
  - **The frames of a setup together with the float32 path of a cut.** C2 built the float32
    rule for sweeps on the GPU: a place is held as two float32 numbers from a centre, so a
    point and a move near it are subtracted with nothing lost
    ([reports/PHASE_2_M2.md](reports/PHASE_2_M2.md)). That path takes points in the frame of
    the cut. It is not tested with a far or a tilted setup yet.
  - **The tool's gauge length and the machine's own axes** as frames, with C3 and #13.
  - **Poses that are ranges** (`pose_range`, section 8), with M4.
- **Where it stands in the order:** second in Phase 2, in milestone 1. The mark proposed for the
  cusp on the GPU, 50 nm, is a mark on float32 numbers in a local frame. It is mark 173 of C2,
  and it is met.
- **Open (our note):** the travel the marks must cover and the rotary axes come from the owner's
  machine. The marks reach 1,000,000 mm to show how the bound grows, which is far beyond any
  machine. The allowance of the simulations for tool motions, 0.001 mm at 100 mm (G20), is 20
  times the 50 nm proposed for the cusp on the GPU (arithmetic): the float64 path of this step
  needs no such allowance. The float32 path of C2 states its own bound for every answer: at most
  1.7e-5 mm on the workload of C2.

### #33. GPU memory and time limits: large parts and heavy sweeps are tiled or fall back, and say so

- **Goes with:** C2, C3, P3 and P6, and Gate G1.
- **Added by the owner on 2026-12-11** ([DECISIONS.md](DECISIONS.md), U56), as an engineering and
  safety item of Phase 2: "GPU memory / large-part tiling or fallback handling: Add explicit handling for large parts or heavy sweeps that exceed GPU memory or runtime limits so they never fail silently or corrupt answers."
- **Implemented & Measured (today, 2026-12-11):** for a part, not for a sweep. The service has an
  allowed amount of memory and says how much is used. A solid whose bricks do not fit is answered
  partly or wholly on the processor, and the page gives the two shares and the reason: in the
  browser test of 2026-12-11 a large public file under 11 MB allowed had 72.4% of its points
  answered on the GPU and 27.6% on the processor, and under too little it said "Processor only:
  not enough memory for its bricks" ([reports/P6.md](reports/P6.md), item 1). Building takes half
  the GPU memory it took, and building a part of space at a time is open (P6, item 3). Work runs
  as jobs that report progress and can be cancelled.
- **Implemented & Measured (2026-12-11, milestone 1;
  [reports/PHASE_2_M1.md](reports/PHASE_2_M1.md), marks 164 to 167):** a layer over any evaluator,
  `eval::evaluate_within` (`fieldgeom/eval/budget.h`). The fast evaluator states what it needs
  before anything is sent. A batch that does not fit is answered a tile at a time. With no room
  for one point the reference answers and says why. A job out of its seconds, or cancelled, stops
  with what it has, and a point that was not done is unknown with its reason. A fault that
  throws is caught, a silent one is found by asking the reference a few points of every tile
  again, and either way the tile is answered by the reference and the fast evaluator is not used
  again in that job. Measured on 600 points of a stock with a sweep of 2,000 moves: 12 tiles of
  50 points give the bits of the whole run, 0 differ; planted faults at three places are each
  reported and 0 wrong answers leave. **The fast evaluator of these tests is a stand-in that can
  be made to fail.** The layer is not wired into the jobs of the service.
- **Implemented & Measured (2026-12-11, milestone 2;
  [reports/PHASE_2_M2.md](reports/PHASE_2_M2.md), mark 174):** the layer is around the
  float32 path of a cut on the GPU (`process::make_float32_evaluator`). The stock of 500,000
  cutter locations under a forced limit of memory is answered in 16 tiles of 625 points, and 0
  answers differ from the run without tiles. Six faults planted between the GPU and the layer
  are each reported, and 0 wrong answers leave. With no room for the lists of the moves there
  is no engine on the GPU, and the reference answers and says why.
- **Planned / Roadmap (Modelled, not yet measured):**
  - **Tiling of the moves.** A sweep whose lists do not fit the GPU as a whole is worked a
    block of moves or a region at a time. Today the points are tiled, and such a sweep is
    answered by the reference.
  - **The layer in the jobs of the service**, so that the page shows the shares and the reasons
    for sweeps as it does for parts.
  - **A large part worked a region of space at a time while it is built** (P6, item 3).
- **Where it stands in the order:** in milestone 1, by the owner's order (U57). It stood after
  C2 before. Built first, it is the layer that C2's workload of 500,000 cutter locations is put
  under.
- **Open (our note):** the limits themselves, how much memory and how long, are the owner's to
  set for each kind of job. Work spread over several GPUs is not part of this step.

### C1. Cusp test and the tool-sweep tests

- **Implemented & Measured (2026-12-11, milestone 1;
  [reports/PHASE_2_M1.md](reports/PHASE_2_M1.md), marks 146 to 152):** the first cut. A ball end
  of radius 2 mm leaves a ridge between two passes 0.1 mm apart, and its height has the closed
  form `R - sqrt(R^2 - (s/2)^2)` = 0.000625097686779504 mm. The engine encloses the height in
  [0.000625097192824, 0.000625098124146] mm: the closed form is inside, and the half-width is
  4.7e-10 mm, against a mark of 1 nm (1e-6 mm) and the brief's 50 nm. It is found by a certified
  search over boxes, not by sampling: 3,532 boxes. In each of the 20 gaps of the window the
  highest point is midway between the two passes. The record of the cut surface names the nearest
  pass at 400 of 400 points. What a ball sweeps along a straight move agrees with a capsule
  within 2.9e-13 mm at 3,954 points. Ball, flat and bull ends on level, upright and slanted moves
  agree with an independent reference at 1,469 points.
- **What it rests on.** A tool is a stack of round stages in `(r, z)`
  (`fieldgeom/sweep/profile.h`). The swept field is the least distance to the tool over every
  place it takes (`fieldgeom/sweep/sweep.h`): exact outside the swept solid, an upper bound
  inside that says so. A level move is a closed form. Any other straight move is enclosed by
  samples and chords, and since milestone 2 by planes behind the stage, which is far tighter.
  A sweep is a leaf of the graph.
- **Implemented & Measured (2026-12-11, milestone 2; [reports/PHASE_2_M2.md](reports/PHASE_2_M2.md),
  mark 173):** the cusp from the float32 path on the GPU. The height is enclosed in
  [0.000623703, 0.000625610] mm above the tip, a half-width of 9.5e-7 mm against the mark of
  50 nm (5e-5 mm), and the closed form is inside.
- **Planned / Roadmap (Modelled, not yet measured):** arcs: C3. Tapered and barrel stages: #15.
- **The marks** were written by the writer before the step ([specs/PHASE_2_M1.md](specs/PHASE_2_M1.md)),
  and the owner accepted them as written on 2026-12-11 (U59). [specs/C1.md](specs/C1.md) says where the build differs from
  the first text.

### C2. Guaranteed interval culling for tool sweeps

- **Goes with:** C1, #31, #32 and #33, and [ARCHITECTURE.md](ARCHITECTURE.md), sections 7.4, 8
  and 11.
- **Implemented & Measured (2026-12-11, milestone 2; [reports/PHASE_2_M2.md](reports/PHASE_2_M2.md),
  marks 168 to 175 of [specs/C2.md](specs/C2.md), accepted by the owner as written, U59):**
  - **Culling that changes no answer.** The moves have an index, a tree of rounded boxes. With
    it and with every entry asked, value, bound, gradient, record and status are the same bits:
    40 random scenes, 6,000 points and 6,000 boxes, 0 differ (mark 168).
  - **The workload**: 500,000 cutter locations of a ball end in a holder, a raster over a
    shallow dome on a block of 100 mm. The index is built in 0.737 s and takes 79.0 MB. A point
    takes 93.3 µs on the float64 reference and asks 83.3 of the 999,998 entries. The most
    memory taken was 539.1 MB, against the 16 GB it is designed for (mark 171).
  - **No false cull.** At 10,000 points of the workload, each of the 9,999,147,344 entries the
    index left out was asked by itself: 0 are nearer than the answer, 0 would be named in its
    place (mark 169).
  - **No missed contact.** 240 placements of a ball against the stock: the answer is the same
    with and without the index, and every "stays clear" is proven by its bound (mark 170).
  - **The float32 path and the GPU.** One kernel for the processor and the GPU, with outward
    rounding. On the GPU, 10,000 points of the workload: 0 answers outside their stated bound of
    the reference, the widest stated bound 1.717e-05 mm, and 0 answers certified that the
    reference does not certify (mark 172). 1,000,000 points take 4.530 s on a GTX 1080.
  - **The cusp of C1 from the float32 path on the GPU**: a half-width of 9.5e-7 mm, against a
    mark of 50 nm (mark 173).
  - **Limits**: under a forced limit of memory the workload is answered in 16 tiles and gives
    the bits of the run without tiles. Planted faults are reported and no wrong answer leaves
    (mark 174).
  - **Both compilers** give the same bits for the reference (mark 175).
- **Planned / Roadmap (Modelled, not yet measured):**
  - **A stock of any shape on the float32 path.** Today it answers a block that is a box, less
    one swept solid, and the swept solid alone. Any other stock is answered by the float64
    reference.
  - **A witness, a gradient and the record of the face on the GPU.** Today the GPU certifies a
    side only from its own range, so it certifies fewer points than the reference.
  - **Tiling of the moves**, for a sweep whose lists do not fit the GPU as a whole (#33).
  - **The service and the viewer**: nothing of Phase 2 is in them yet.
  - **Numbers for the RTX 5070.** Times are those of the GTX 1080 of the development computer.
    No target for time is set (U59).

### #34. Requirements as code: the engine referees a design against what is asked of it

- **Goes with:** #11, #16, #20, C3 and Q1.
- **Added by the owner on 2026-12-11** ([DECISIONS.md](DECISIONS.md), U58), as the first of four
  steps for design with AI.
- **Implemented & Measured ([reports/STEP_34.md](reports/STEP_34.md), 2026-12-11):** marks 176
  to 185 of [specs/STEP_34.md](specs/STEP_34.md).
  - **A requirements file** stands beside the shape file, which is not touched (U59). It is
    read strictly and written back with the same bytes. What is wrong in it is refused with
    the name of the requirement and the reason.
  - **Seven kinds** (U61): wall thickness, clearance to another body, corner radius against a
    tool, reach from a direction, the state of a named feature, the depth of a pocket over its
    width, the depth of a hole over its diameter.
  - **One call** answers every requirement with yes, no or cannot say, each with the value, its
    bound, the place and the record of the face there. A verdict says what it rests on:
    proven everywhere (clearance, hole depth) or at the points that were looked at, with their
    number and spacing (the other five). A target that is missing is answered "no target",
    never yes.
  - **Measured on a test plate with a hole, a pocket and a jaw beside it:** seven planted
    violations are each answered no, by name, with the place. The plate that meets everything
    gets seven yes. With limits at the true value, 60 of 60 answers are cannot say, and of 100
    answers none is against the truth. 100 versions in one call give each the bytes it gives
    alone. The same bytes come from 1, 2 and 3 threads, from MSVC and clang-cl, and from
    Python, `fg require` and the service.
  - **One form of verdict** (`core/verdict.h`) for designs and for cuts: the flags of C3 use it.
  - **Time:** one call with the seven requirements takes 13.20 s at the engine's own spacing
    (48,798 points), on the float64 reference with 2 threads. 100 versions take 77.49 s at a
    spacing of 5 mm.
- **Planned / Roadmap (Modelled, not yet measured):**
  - **A second part, before the first part of #21 (U62):** corner radius, the state of a
    feature and the depth of a pocket answered from the design's own exact faces, which
    proves them everywhere and takes most of the corner check's time away. A requirements
    file can ask for a proof everywhere, for a sign-off. Marks 186 to 193 are in
    [specs/STEP_34.md](specs/STEP_34.md), confirmed by the owner on 2026-12-11 (U63).
  - **With C3 (U62):** wall thickness and reach proven everywhere by a search over boxes,
    points skipped where a range shows that nothing can matter, points kept between
    versions, and lines followed on the GPU. Targets, not measurements: about 1 s a version
    on the processor, about 0.1 s with the GPU.
  - The list of verdicts on the page, with #30.
  - Tolerances of a drawing as requirements, with Q4 and Q5.
  - The same checks fast enough for a search over thousands of versions: nothing of this step
    runs on the GPU.
  - How each verdict changes with each size: #21, first part.
- **Where it stands in the order:** first in milestone 3, before C3.
- **Answered on 2026-12-11 (U59):** requirements are written in a file of their own beside the
  shape file, which stays frozen at version 1 (#5). The engine fixes no limit of its own: a
  requirement names its limit.
- **Answered on 2026-12-11 (U61):** seven kinds, and no page in this step.
- **Answered on 2026-12-11 (U62):** a yes at points counts as a yes for a search and stays
  labelled; a sign-off asks for a proof everywhere. The second part above comes before #21.

### #21, first part. Derivatives of a check by each named size, carried forward through the tree

- **Goes with:** #34, #18 and the rest of #21 in Phase 4.
- **Moved here by the owner on 2026-12-11** ([DECISIONS.md](DECISIONS.md), U58). The step was
  listed whole in Phase 4. Its first part runs here, so that a search over designs is steered and
  not guessed. The rest, boundary integrals and inverse fitting, stays in Phase 4.
- **Implemented & Measured (today, 2026-12-11):** every answer carries the gradient in space,
  taken from the piece of the shape that wins at the point. Sizes have names and are changed by
  command. No derivative by a size is computed.
- **Planned / Roadmap (Modelled, not yet measured):**
  - **The derivative of a distance, and of each check of #34, by each named size**, carried
    forward through the tree by the rule the gradient in space follows: at a min or a max the
    answer takes the derivative of the piece that wins. It is kept apart from the gradient in
    space. A design has tens of sizes and a check has thousands of points, which is the case
    forward propagation is cheap for: one more pass for each size, and no stored tape.
  - **As intervals over a range of sizes:** a proof that a requirement holds for every size
    between two values. A search can then drop a whole range of sizes at once.
  - **Where the winning piece changes** there is no single derivative. The answer says so. It is
    never an average of the two sides.
  - **By the numbers of a toolpath as well** (the owner's word of 2026-12-11,
    [DECISIONS.md](DECISIONS.md), U60): the first derivative of a distance on a cut stock, and of
    each check, by a cutter location, by a stepover and by the radius of the tool. It is given
    where one move wins and the contact is smooth. Where the move that wins changes, at a
    ridge between two passes, the answer is flagged as a ridge with its two records. Nothing
    is differentiated across a min or a max.
  - First order only. A second derivative by a size or by a number of a toolpath is ruled out
    (X9): an optimiser uses first-order methods, or builds its second-order estimate from
    first derivatives (Gauss-Newton, L-BFGS). Nothing of second order runs through the tree
    on the GPU (#10, X4).
  - Draft marks, to be confirmed before it starts ([specs/STEP_21.md](specs/STEP_21.md)): the
    derivative agrees with differences of the float64 reference at seeded points and sizes,
    within a stated bound; the interval encloses the derivative at every sampled size of its
    range; a requirement proven over a range holds at every sampled size in it; a place where
    the winner changes is reported; and the same for the numbers of a toolpath on a cut
    stock, where a ridge is flagged and never differentiated across.
- **Where it stands in the order:** in milestone 3, right after #34.
- **Open (our note):** it steers sizes, not structure: how many holes, or which features exist,
  still needs the search of #34. And it is local: the paper read for #21 needed another search to
  find a start ([REFERENCES.md](REFERENCES.md), Fayolle and Maltsev 2025).

### #35. Fillet, chamfer and shell as exact features of a design

- **Goes with:** M7, #19, #11 and #15.
- **Added by the owner on 2026-12-11** ([DECISIONS.md](DECISIONS.md), U58). It is a slice of M7,
  moved up from Phase 3.
- **Implemented & Measured (today, 2026-12-11):** a design of planes, boxes, balls, cylinders,
  cones and tori under union, intersection and difference has exact distances, from a table of
  its faces and edges ([reports/DESIGNS.md](reports/DESIGNS.md)). A design with an `offset` does
  not: a shape rounded by growing and shrinking is bound-only in most places and slow to draw.
  The feature layer has named faces, a state for every feature, and edits as commands with undo
  (P2). There is no fillet, no chamfer and no shell.
- **Planned / Roadmap (Modelled, not yet measured):**
  - **Fillet and chamfer on straight and circular edges** as features of the feature layer. They
    lower to pieces the engine answers exactly: a fillet along a straight edge is a piece of a
    cylinder, along a circular edge a piece of a torus, and where three meet at a corner a piece
    of a ball. A chamfer is a plane or a piece of a cone. The pieces are faces in the design's
    table of faces and edges, so the distances stay exact and certified.
  - **Shell:** the shape less its inward copy, built from the same pieces where the inward copy
    has a closed form: boxes, cylinders, rounded boxes, and shapes drawn from lines and arcs.
    Elsewhere it is refused by name. It is never an offset of the field.
  - **The record of a rounded face** has the role of a blend, which the 64 bits hold already
    (#1), and names the edge it was made on.
  - **A fillet that no longer fits** after an edit says so, as a state of its feature.
  - Pass marks, to be written and confirmed before it starts: a box with every edge rounded
    against the closed form of a rounded box; every answer certified; the record names the blend
    and its edge; a radius changed by command, with undo; a radius too large for its edge is
    reported and not drawn wrong.
- **Where it stands in the order:** in milestone 3, after the first part of #21.
- **Open (our note):** blends of varying radius, and blends on freeform edges or on the edges of
  an imported part, stay in M7.

### #20, second part. An authoring vocabulary the models already know

- **Goes with:** #35, #34 and the first part of #20.
- **Moved here by the owner on 2026-12-11** ([DECISIONS.md](DECISIONS.md), U58). The rest of #20,
  sub-assemblies, constraints and bindings to processes, stays in Phase 3.
- **Implemented & Measured (today, 2026-12-11):** `python/fieldgeom/shapes.py` writes a shape as
  plain Python functions and saves it as a shape file: 17 files rebuilt that way give the bytes
  the engine writes (#20, first part, [reports/STEPS_1_TO_7.md](reports/STEPS_1_TO_7.md)). Its
  words are our own, and it has none for a fillet or a shell.
- **Planned / Roadmap (Modelled, not yet measured):**
  - **A second way to write a design**, in the style that language models write most: a chain
    that starts on a plane and adds a box, a hole, a pattern, a fillet, a shell. It writes the
    same shape file, so everything after it is unchanged. A word it does not have is refused by
    name.
  - The names and the code are our own. Nothing is copied from another library.
  - **How fast a first draft is, measured.** A fixed list of parts described in words. For each:
    the time and the number of tries from the words to a design that passes its requirements
    (#34), here and with an established B-rep library as the baseline, with the model named.
    This is the number the four steps are judged by.
  - Pass marks, to be written and confirmed before it starts: scripts in the new style give the
    bytes of the same parts written with `shapes.py`; the same script gives the same bytes on
    every run; the first-draft measurement is run and reported with its conditions.
- **Where it stands in the order:** in milestone 3, after #35, whose words it needs.
- **Open (our note):** which baseline. CadQuery over Open CASCADE is installed here for tests
  (A5). A link to a commercial CAD system would have to be set up by the owner.

### C3. Cut playback, 3-axis and 3+2

- **Planned / Roadmap (Modelled, not yet measured):** tools from a revolved profile (ball, flat,
  bull), stock, toolpaths in the controller-neutral internal format, and a reader for G-code with
  G0 to G3 in absolute coordinates. The sweep sits behind the sweep interface. On the page:
  scrubbing along the timeline, the remaining stock against the uploaded part as a map of
  deviation, flags for gouges and collisions, engagement, and a click on a point of the surface
  that shows which move cut it. Small cases are validated against a brute-force reference.
- **Implemented & Measured:** no cut is played back, and no G-code is read. What exists since
  milestone 1: nominal ball, flat and bull tools with further stages for shank and holder,
  straight moves, a state of the stock after every move, the record that names move and tool
  zone, and a tilted work frame. And from before, a simulation that moves a tool, as a set of
  balls, against part and fixture and returns the least clearance
  ([reports/SIMULATE.md](reports/SIMULATE.md)).
- **Answered on 2026-12-11 (U59):** the toolpath format keeps arcs as arcs, the tool axis as a
  direction, smooth curves as curves, and the surface each stretch belongs to
  ([OPEN_QUESTIONS.md](OPEN_QUESTIONS.md), B10), and nothing in it may assume G-code, because a
  style of our own, straight to the motors, is to follow (C6). The first G-code read is the
  EIA/ISO program of the Mazatrol 640M control of the owner's Variaxis 630-5X. No number for a
  gouge is fixed in the engine: every overcut is reported with its depth and its bound, and the
  limit is an input of each job.
- **Added by the owner on 2026-12-11 ([DECISIONS.md](DECISIONS.md), U60), planned:**
  - **Playback with no rebuild of the index.** The index of the moves is built once for a
    program. A state "after move k" is the same tree asked with a limit on the move. An entry
    holds its move, and a node holds the earliest move below it and is to hold the latest, so
    a branch that has only later moves is left out whole. A seek forward, backward or anywhere
    costs one number. Today a state is built from its moves when it is asked, which takes
    0.74 s for 500,000 cutter locations ([reports/PHASE_2_M2.md](reports/PHASE_2_M2.md)).
  - **Only what changed is refreshed.** Between two states, the boxes of the moves in between
    say where the surface can have changed. Only the kept points there (#8, Plan B) and the
    cells there (#8, Plan A) are done again. Vice and fixtures stay as they are. Tool and
    holder are one body, moved by a frame (#32).
  - **The gradient in space on the GPU**, for a cut stock: in closed form, from the stage and
    the move that win, with no differences of neighbouring values. It shades the picture, and
    it gives the GPU a witness of its own, so that it certifies more than it does today
    ([reports/PHASE_2_M2.md](reports/PHASE_2_M2.md)).
  - **The finish as a picture.** The map of deviation is signed, and a map of scallop height
    stands beside it, both over the faces of the nominal part. Roughness as a certified number
    is a query of #16.
- **Before it starts:** the draft marks of [specs/C3.md](specs/C3.md), whether work offsets and
  a tool table are read, and the travel of the machine. Its flags use the form of verdict that
  #34 defines.

### C4. Simple toolpath generators

- **Planned / Roadmap (Modelled, not yet measured):** drop-cutter raster finishing and Z-level
  roughing for 3 axes, generated on the field and shown in the playback of C3. The stepover of
  a finishing raster is chosen from a target cusp height and the principal curvatures `k1` and
  `k2` of the nominal design surface under the tool (#10, built). It is the nominal surface
  that is asked, not the stock (the owner's word of 2026-12-11, [DECISIONS.md](DECISIONS.md),
  U60).

### #15. Cutter offsets for general cutters, by convex support functions

- **Goes with:** C4.
- **Planned / Roadmap (Modelled, not yet measured):** closed-form tangent cutter locations (`CL`)
  for any convex `(r, z)` profile, flat, bull-nose, barrel or circle-segment, and tapered, from the
  first derivative of the surface, `grad f`. For barrel cutters the flank is matched to the
  curvature from #10. Every location is then checked globally against the field of the part, which
  removes gouges in concave corners.
- **Depends on:** C4, #10 and #13.

### #16. CAD and CAM integrals with bounds

- **Goes with:** C3 and M7.
- **Planned / Roadmap (Modelled, not yet measured):** volume, removed stock, mass and inertia from
  an octree pruned by intervals, with the divergence theorem. A cell that is certainly inside is
  integrated in closed form, so there is no voxel or sampling noise. Cells that the surface passes
  through set the width of the bound, and refining them narrows it. Cutter engagement and removal
  rate come from 1D rays and arcs along the cutter's envelope against the stock field. The motion
  planner, not the field engine (#6), couples curvature to the S-curve of a move (`v`, `a`, `j`,
  `s`) through `a_n = k_n * v^2`.
- **Named again by the owner on 2026-12-11** ([DECISIONS.md](DECISIONS.md), U56), as an
  engineering and safety item of Phase 2: "Exact bounded integrals & 1D cutter-envelope engagement: Use interval-pruned octrees + the Divergence Theorem for volume, mass, inertia, and removed-stock intervals, 1D rays/arcs on the cutter envelope against the stock field for engagement/MRR, and clean coupling between surface curvature and motion-planner kinematics (`a_n = k_n * v^2`) without putting trajectory time derivatives inside the spatial field kernel." That is this step, so it got no second number.
  What the words fix: each of the four quantities is given as an interval that holds the true
  value; the stock field that the rays and arcs run against is the one of #31, with its status;
  and the coupling stays outside the kernel, which the build holds already (#6, marks 88 to 90:
  the layering check refuses a term of motion in the geometry modules).
- **Added by the owner on 2026-12-11 ([DECISIONS.md](DECISIONS.md), U60), planned:** roughness
  as a certified number, asked when wanted. `Ra` and `Rz` of a cut surface, along a line and
  over a patch, as integrals with interval bounds, measured from the nominal surface. It is a
  query for measuring, run on demand. The picture of the finish, the maps of deviation and of
  scallop height, is C3's. What it gives is the roughness of the simulated geometry: what the
  shape of the tool and the path leave. Chatter, wear and the material are not in it. Draft
  marks: [specs/STEP_16.md](specs/STEP_16.md).
- **Depends on:** C2 and C3 for removed stock, #31 for the stock and its status, #32 for the
  frames, and #10 for curvature.
- **Draws on:** the divergence theorem. Sharp and Jacobson 2022 are a precedent for the scheme:
  cells proven inside are added up, and the cells left unknown give the largest and the smallest
  possible value. For their estimate they sample the unknown cells. This step reports the interval
  ([REFERENCES.md](REFERENCES.md)).

### #29. A trigonometry of the engine's own: the same bits on every operating system

- **Goes with:** #3 (Linux and CI), the fingerprint of a part ([DECISIONS.md](DECISIONS.md), U30),
  and G67.
- **Added by the owner on 2026-12-11** ([DECISIONS.md](DECISIONS.md), U55), at the end of Phase 2.
  The owner's words on the open question of step #3: "ideally yes the linux and windows, and any
  operating system should get the same bits, and fingerprints etc, so that part remains true no
  matter the os".
- **Implemented & Measured (today, 2026-12-11):** the code that answers a point uses only add,
  subtract, multiply, divide and square root, which give the same bits on every system (N5). The
  C library's `sin`, `cos`, `tan`, `atan2`, `atan` and `acos` are called 77 times in 16 files, all
  in code that builds things: reading the cones and arcs of a STEP file, placing points round a
  circle, the checks for making. The GPU code calls none. On Linux 2 of 32 stored results have
  bits of their own, each one bit away, because the two libraries differ there (G67; measured
  before Phase 1.5. The Linux run for Phase 1.5 ended in success on 2026-12-11, and its stored
  results were not counted again).
- **Planned / Roadmap (Modelled, not yet measured):**
  - The six functions written here, from the same five operations, so that every compiler and
    every system gives the same bits. About 300 lines with their tests. Each states its error
    against the true value.
  - The 77 calls replaced, and a build check that refuses the library's versions from then on,
    as the check of step #3 does for `hypot`.
  - The stored results taken again once. The two results with Linux bits of their own go away.
  - Pass marks, to be written and confirmed before it starts: the same stored bits on Windows
    with both compilers and on Linux; every function within its stated error over seeded points;
    no change in speed beyond a stated share, measured.
- **What it changes for the owner.** The fingerprint of a part with cones or angled features
  changes once, on Windows too. A code noted before this step is of the old kind for such a part.
- **Not decided:** written here, or taken from a published library that rounds correctly. The
  second promises more and is code of others that would have to be brought to MSVC; it is asked
  before any of it is used. The GPU is not part of this step: it is held to the processor within
  the bound, not bit for bit.
- **Open (our note):** the proof needs a run on Linux, so it needs a push. That run may show
  differences that do not come from trigonometry.

### #30. One panel for both kinds of part: sizes of recognised features on an imported part

- **Goes with:** #23, #24, #25, and #28.
- **Added by the owner on 2026-12-11** ([DECISIONS.md](DECISIONS.md), U55), at the end of Phase 2.
  The owner's question after trying the edits on two test parts: "the one imported from the step,
  once we translate into its field model, couldnt we run 'design' on it as well?"
- **Implemented & Measured (today, 2026-12-11):** two panels. A design shows the sizes its
  writer named, and one is set by typing a number (#25, #26). An imported part shows its round
  features, and a recognised one can be resized, moved or removed (#23, #24). Both keep the same
  list of steps with undo and redo.
- **Planned / Roadmap (Modelled, not yet measured):**
  - A recognised round feature of an imported part gives its numbers as sizes with names, in the
    list a design uses: diameter, depth and place. Setting one is the resize or the move of #24
    under it. Remove stays a button.
  - One panel in the page for both kinds of part.
  - Pass marks, to be written and confirmed before it starts: a size set this way gives the bits
    of the same edit made through #24; undo and redo give the earlier bits back; an unsupported
    or ambiguous feature lists no size and says why.
- **What it does not give.** A STEP file holds finished faces, no sizes with names and no steps.
  The length of a plate, a pocket, a slot, a flat or freeform face get a size only once such
  features are recognised, and today only round ones are (#23). Turning a whole import into a
  design is the idea noted under #28, with its limits.

### Gate G1. Thesis check

- **Planned / Roadmap (Modelled, not yet measured):** the GPU engine with certified bounds is
  compared with an optimised multi-threaded float64 reference on the processor, with a simple
  voxel or dexel baseline on the GPU at equal accuracy, and NanoVDB is compared with a hash grid.
  If the GPU engine is not roughly 10 times as fast as the processor reference at equal error, the
  work stops and is reported. Before it, three things are defined with the owner: which reference,
  which hardware, and what "equal error" means (brief section 5).
- **Where it stands in the order:** the brief places it after C4. By the owner's order of
  2026-12-11 (U57) the work stops and reports after milestone 3, before #13 and #14, "so you can
  confirm the gate and presetter test inputs". What the gate compares, on which hardware, and
  what "equal error" means are defined with the owner at that stop.

### #13. Calibrated tool twin with two envelopes

- **Goes with:** C3 and Q2.2.
- **Planned / Roadmap (Modelled, not yet measured):** when a vendor's STEP of a tool and its holder
  is imported, the fluted 3D geometry is spun about the spindle axis `Z` and projected to 2D masks
  in `(r, z)`, one for what cuts and one for what does not. The raw helical flutes and clamp screws
  are never subtracted from the stock of a spinning tool ([DECISIONS.md](DECISIONS.md), X2). The
  gauge length `Z` and the cutting contour are then joined with, or replaced by, a presetter's
  optical or laser scan of the real tool (for example a DXF silhouette from a ZOLLER »smile«, or an
  ISO 13399 profile), with radial runout as an interval `[r_min(z), r_max(z)]`.
- **Implemented & Measured:** in simulations a tool is a set of balls. A ball-nosed tip is exact,
  and a holder is covered by balls up to 1.5 mm too large ([DECISIONS.md](DECISIONS.md), G36).
  Since milestone 1 of Phase 2 a tool for cuts is a stack of round stages in `(r, z)` whose
  numbers are intervals and whose stages name their zone (`fieldgeom/sweep/profile.h`). A tool
  whose numbers are ranges gives a distance that holds every tool the ranges allow: the lower end
  belongs to the largest, the upper end to the smallest. These are the two envelopes this step
  fills from a measurement. No tool file and no presetter data is read.
- **Where it stands in the order:** late in Phase 2, in milestone 4, by the owner's word of
  2026-12-11 (U57). The steps before it use nominal tools.
- **Open:** sample data from the owner, a vendor tool STEP and a presetter export. Both would be
  private files and stay on this computer. A DXF reader is a new importer. What presetters export
  has not been checked against a real file.

### #14. G-code certifier before cycle start, with crash attribution

- **Goes with:** C3 and Q3.3.
- **Planned / Roadmap (Modelled, not yet measured):** the calibrated tool assembly, widened by its
  runout, is swept over the stock and the fixture before the program runs on the machine. The
  result certifies the clearance of holder and shank, catches a plunge with the dead centre of a
  tool that does not cut there (`NON_CENTER_CORE`), and shows where a reground diameter or a worn
  corner moves a datum out of tolerance. Every finding names the zone of the tool and the move.
- **Depends on:** C1 to C3 (sweeps and the G-code reader), #1 (roles) and #13 (the tool).

### #17. Tools that do not spin, and force waves per flute

- **Goes with:** C3 and the steps after it.
- **Planned / Roadmap (Modelled, not yet measured):** the raw 3D solid of a vendor tool is kept
  beside its spun `(r, z)` twin. It is used for operations where the tool does not spin: touch
  probes, broaching, and the oriented retract of a boring bar (`G76`, `G87`). It is also used for
  integrals of one flute against the stock over one revolution, which give the cutting force
  `F(t)`, the deflection of thin walls and chatter.
- **Confirmed by the owner on 2026-12-10** ([DECISIONS.md](DECISIONS.md), U39): the second half is
  cutting physics. Brief section 6 listed force and wear physics as not planned, and U29 of
  2026-12-07 kept them out "for now". Force, wall deflection and chatter are planned now, in this
  step, and the brief's line was changed. Wear physics stays out.
- **Open (our note):** the force half cannot be checked by geometry alone. A force model needs
  cutting coefficients for each material and tool, and chatter needs to know how tool and machine
  vibrate. Both come from measurements on a real machine, so the pass marks of this half need data
  from the owner. What the simulation of Phase 2 keeps for it is how much material the tool is in
  ([ARCHITECTURE.md](ARCHITECTURE.md), "Engagement").

## Phase 3: deeper engine

Nothing of it is started. By the brief its steps run in the order M4, M5, M6, M7. The three steps
added on 2026-12-10 stand where they are needed: #18 and #19 before M5, the rest of #20 with M7. The first part of #20 runs in Phase 1, after #5
(U40).

### M4. Continuous 5-axis swept volumes

- **Planned / Roadmap (Modelled, not yet measured):** sweeps of a tool that moves in five axes at
  once, with alternative sweep methods behind the sweep interface (SVSDF, spacetime continuation, a
  conservative depth buffer), validated at high resolution.

### #18. Interval-valued gradients for topological certification

- **Goes with:** M5, which it comes before.
- **Planned / Roadmap (Modelled, not yet measured):** forward differentiation of first order on
  intervals, over the bricks that hold the surface. Where `0` is not in `grad f([X])`, Snyder's
  test, the surface in that box is smooth and has one sheet. This certifies that there is no
  hidden pinch in a thin wall, no missed small tunnel and no offset contour that crosses itself.
- **Implemented & Measured:** ranges of the value over a box are built
  ([ARCHITECTURE.md](ARCHITECTURE.md), section 6.3). Gradients are point values. Another kind of
  check exists: a solid is searched for a surface that passes through itself as it is read. Over
  the 1,595 public files it finds 10 solids, all coil springs whose coils overlap
  ([reports/P6.md](reports/P6.md), item 4).
- **Note (ours):** in a field of `min` and `max` the gradient jumps at every crease. The test
  therefore applies inside one leaf, and creases are found by `Face ID` (#10).

### #19. Exact Euclidean distance through Boolean cuts, by intersection-curve witnesses

- **Goes with:** M5 and M7, which it comes before.
- **Planned / Roadmap (Modelled, not yet measured):** a cut `max(A, -B)` gives the true distance at
  any radius `r > 0` and no longer only a lower bound. The nearest point on the curve where two
  surfaces meet is found by a witness for each pair, or by a local projection onto both. Offsets,
  the shells and blends of M7 and the constant-engagement fields of M5 then do not bulge next to
  the rim of a cut.
- **Implemented & Measured:** this exists for parts designed here that have no offset and hold no
  STEP solid. The engine works out the faces, edges and corners of a design, and the exact distance
  is the smallest over them ([DECISIONS.md](DECISIONS.md), U33, G32, G37). On four designs it is
  exact at 6,000 of 6,000 test points, where the formula alone was exact at 4,412 to 5,938
  ([reports/DESIGNS.md](reports/DESIGNS.md)). With the formula asked first, getting a design ready
  and 10,000 distances take 74 ms on the GPU, average of 8 designs, all of them exact
  ([reports/RACE.md](reports/RACE.md)). Elsewhere the answer is a lower bound and says so.
- **What is left:** designs with an offset, designs that hold a STEP solid, and the general search
  that the architecture plans as `Certify::Exact` ([OPEN_QUESTIONS.md](OPEN_QUESTIONS.md), B5,
  B11).

### M5. Curve tracing and 3D constant engagement

- **Planned / Roadmap (Modelled, not yet measured):** curves traced as the intersection of fields,
  and toolpaths of constant engagement in 3D. The brief marks this step as a research risk.

### M6. Accessibility and sequencing

- **Planned / Roadmap (Modelled, not yet measured):** what a tool can reach, and the order of
  operations, measured against the PARC baseline.

### M7. CAD modelling layer

- **Planned / Roadmap (Modelled, not yet measured):** parametric editing, sketches, blends, shell,
  patterns, mass properties, meshing that keeps features, and the naming of faces that an edit
  splits or merges, only as far as the history of features needs it. Two parts of it stand
  earlier in the plan: round features of an imported part are recognised in #23 and edited in
  #24, both in Phase 1.5. And fillet, chamfer and shell on straight and circular edges of a
  design are step #35, in Phase 2 (U58). Blends of varying radius and on freeform edges stay
  here.
- **Implemented & Measured:** a first part of it came early, with P2: the feature layer of the
  shape file, with named faces, datums, a state for every feature and edits as commands with undo
  (criteria 25 to 29, [reports/P2.md](reports/P2.md)).

### #20, the rest. Composable Python layer: geometry as code

- **Goes with:** M7. Its first part, shapes written in Python, runs in Phase 1 after #5 (U40).
  Its second part, a vocabulary in the style language models write most, runs in Phase 2 after
  #35 (U58).
- **Planned / Roadmap (Modelled, not yet measured):** `python/` grows into an authoring layer with
  reusable sub-assemblies, constraints on parameters and bindings to processes. It compiles
  deterministically to the `.shape.json` of #5.
- **Implemented & Measured:** the Python package loads parts, asks distances and runs simulations
  through a small C interface with ctypes and NumPy ([DECISIONS.md](DECISIONS.md), G34;
  [reports/SIMULATE.md](reports/SIMULATE.md)). It does not write shapes. A shape file is written by
  hand or by a tool.
- **How it would be checked (proposal):** the same script gives the same bytes on every run and
  platform.

## Phase 4: the CAD/CAM product, built last

Plan only. Nothing of it starts before the owner approves [PRODUCT_ROADMAP.md](PRODUCT_ROADMAP.md),
which breaks each step down (Q1.1 and so on) and is updated after Phase 3. The earlier phases only
have to keep these steps possible, so that nothing has to be thrown away or redesigned. The order
inside this phase is set when it is planned. #21 and #22 were added on 2026-12-10.

### Q1. CAD application

- **Planned / Roadmap (Modelled, not yet measured):** sketcher, feature tree, parametric editing,
  assemblies.

### Q2. CAM application

- **Planned / Roadmap (Modelled, not yet measured):** setups and work coordinate systems, stock, a
  tool library, operations (roughing, finishing, 3+2, continuous 5-axis), a simulation view,
  machine models, and collision with machine and fixture.

### Q3. Output: post-processors and G-code

- **Planned / Roadmap (Modelled, not yet measured):** post-processors and G-code for our own
  controllers, with the emitted program simulated. The first test target is Mazak ISO on a
  VARIAXIS 630-5X with an M640M control.
- **Before it is planned:** driving our own controllers and 3D printers without G-code
  ([OPEN_QUESTIONS.md](OPEN_QUESTIONS.md), C6).

### Q4. Drawings and import

- **Planned / Roadmap (Modelled, not yet measured):** 2D drawings with views, sections and
  dimensions, and the import of DWG, DXF and PDF.

### Q5. Inspection (CMM)

- **Planned / Roadmap (Modelled, not yet measured):** inspection planning, probe paths and
  deviation reports.
- **Implemented & Measured:** a first piece exists in the viewer of P4: an STL scan is compared
  with the part ([reports/P4.md](reports/P4.md), mark 47).

### #21, the rest. Derivatives by parameter in integrals and fits: Reynolds transport boundary integrals

- **Goes with:** Q5 and Q2. Its first part, the derivative of a check by each named size, carried
  forward through the tree, runs in Phase 2 after #34 (U58). What stays here is what needs more
  than a point: boundary integrals and inverse fitting.
- **Planned / Roadmap (Modelled, not yet measured):** derivatives with respect to the parameters
  of a shape, `df / dtheta`, are carried separately from the gradient in space, `grad_x f`. They
  drive the inverse fitting of Q5: the real diameter of a machined hole, a tool-wear offset or the
  tilt of an axis, solved from a cloud of scan points. They also give boundary integrals on `f = 0`
  by the Reynolds transport theorem, `d/dtheta` of `int g dV`, without the bias of a smoothed step,
  for optimising mass, wall thickness and toolpaths.
- **Implemented & Measured:** parameters have names and can be changed by command. 1,000 versions
  of a design are evaluated in one call from Python ([reports/SIMULATE.md](reports/SIMULATE.md)).
  No derivative with respect to a parameter is computed.
- **Draws on:** Fayolle and Maltsev 2025 ([REFERENCES.md](REFERENCES.md)), read on 2026-12-10. It
  confirms that derivatives in space and derivatives by parameter are separate things. Three
  points for this step: the paper uses POSITIVE inside, the opposite of ours. Its fit minimises the
  squared value of the field, which is a distance only for a true distance function, so the
  residual here would be the certified distance with its status. And in its example gradient
  descent alone ended far from the data until another search had found the start, so this step
  should also be tested from a start that is not close.

### #22. Meshes with a certified tolerance, and selective analytic STEP export

- **Goes with:** Q1 and Q4.
- **Planned / Roadmap (Modelled, not yet measured):** 3MF and STL meshes with a bound on their
  Hausdorff distance from the field, grouped by `Face ID`. For STEP, the trimmed loops of analytic
  B-rep faces are rebuilt at export time by tracing the curves where fields meet (M5). Fields stay
  the only kernel inside.
- **Implemented & Measured:** the display mesh is checked against the field while it is made, and
  what is beyond its tolerance is drawn striped and counted ([DECISIONS.md](DECISIONS.md), V3). The
  engine reads STL and writes neither meshes for export nor STEP. For a design it already works out
  a read-only table of faces, edges and corners (U33).
- **Confirmed by the owner on 2026-12-10** ([DECISIONS.md](DECISIONS.md), U39): brief section 6
  listed STEP export as not planned, and [PRODUCT_ROADMAP.md](PRODUCT_ROADMAP.md) said a design
  cannot leave as STEP. This step changes that for Phase 4, and the brief's line was changed. The
  rule against a B-rep modelling kernel is not touched: nothing is modelled on the loops, they are
  written and forgotten.
- **How it would be checked (proposal):** the bound of a mesh is certified by the field in both
  directions. An exported STEP file, read back by our own reader, gives the same field within the
  stated bound, and an outside kernel reads it in tests.

### #28. A code for each feature, on designs and on imported parts

- **Goes with:** #1, #23, #24 and M7, and the fingerprint of a part ([DECISIONS.md](DECISIONS.md), U30).
- **Added by the owner on 2026-12-11** ([DECISIONS.md](DECISIONS.md), U53) as a step for later:
  "keep it as a todo for later, but keep in the comments about the fields as well as the step so
  we note the conversation". The notes of that conversation are the points below.
- **Planned / Roadmap (Modelled, not yet measured):**
  - **What is asked for.** The record under a click also shows a short code for the feature the
    place belongs to, made the way the code of a whole part is made. Nothing of it is built.
  - **What exists today.** One code for the whole part, worked out when it is asked for. No code
    is made or kept for a feature.
  - **On a design made here.** Every feature is a node of the graph with its own field and its
    named sizes. That graph is the model, and an edit names a node. The function that makes the
    code and the formula of a part can start at any node, so the code of a feature is that
    function at its node: a small addition. It is the code of the shape alone, in its own frame.
    Two equal holes in different places have one code. A second code that also says where the
    feature sits on the part is a small step more.
  - **On an imported STEP part.** The file holds faces, and nothing in it says what a feature is.
    Each face has its own exact formula, and the field of the part is put together from the
    faces, so no accuracy is lost by reading features from them. The code of the part is made
    from one list of numbers per face, seen from the part's own frame, and the lists are thrown
    away. A code per face keeps them: a medium addition. A feature is a group of faces where #23
    recognised one, and its code is made from the codes of its faces. A face in no recognised
    feature has its face code only. This code says the shape and where it sits on the part: each
    of nine equal holes has its own. A code of the shape alone needs a frame per feature, which
    is the largest piece.
  - **What it is for.** Not for editing and not for recognition: an edit names a node or faces,
    and #23 reads faces. It is for four other things. (1) Matching the faces of a new revision
    of a file, whose numbers change with every export, so that identity and results carry over.
    (2) Proving that an edit changed one feature and nothing else. (3) Finding equal features,
    which can share a tool and an operation. (4) Keeping a check or a toolpath for a feature
    whose code has not changed.
  - **Loading.** A code hashes numbers of the file or of the graph and asks the field nothing.
    It can be made at the click, for the one feature under the pointer, so that loading is not
    touched.
  - **A related idea, noted and not a step:** to turn every recognised feature of an import into
    a node of the graph when the file is read. Today that happens for the one feature an edit of
    #24 changes: a plug is joined on and a cutter taken away. It would let a program work on
    named features of an import from the start. Two limits. What is not recognised (freeform
    faces, blends, and today pockets, slots and bosses with flat sides) stays one block of
    faces. And a formula built from features is exact on the surface and gives a lower bound on
    the distance elsewhere, where the faces give the distance itself: a gain for editing and
    identity, not by itself for accuracy.
- **Implemented & Measured:** the code and the equation of a whole part, for an imported solid
  and for a design ([reports/FINGERPRINT.md](reports/FINGERPRINT.md),
  [reports/DESIGNS.md](reports/DESIGNS.md)). The record of 64 bits under a click (#1) and the
  recognised features of an import (#23).
- **How it would be checked (proposal):** the code of a feature stays when the part is moved or
  turned, and when the file is written again with other numbers. It changes when a size of the
  feature changes by 0.001 mm. An edit of one feature leaves the codes of the others. Loading
  with and without the codes is timed on the same part in the same run.

## Where the added steps go beyond the brief

The steps added on 2026-12-10 and on 2026-12-11 are part of the plan. This table lists the points where they say
more than the brief or an earlier decision did, and how each point stands.

| Point | The brief or an earlier decision | The added step | Standing |
|---|---|---|---|
| STEP export | Brief section 6: not planned at all. [PRODUCT_ROADMAP.md](PRODUCT_ROADMAP.md), section 2. [OPEN_QUESTIONS.md](OPEN_QUESTIONS.md), C2 | #22: selective analytic STEP export in Phase 4 | Confirmed by the owner on 2026-12-10 (U39). The brief's line is changed |
| Cutting force, deflection, chatter | Brief section 6: force and wear physics not planned. U29: out for now, can be added later | #17: force per flute, thin-wall deflection and chatter in Phase 2 | Confirmed by the owner on 2026-12-10 (U39). The brief's line is changed. Wear stays out |
| A phase between Gate 1 and Phase 2 | Brief section 5: Phase 2 follows Gate 1 | Phase 1.5, #8 to #12, and since 2026-12-11 #23 to #27 | New |
| Edits on an imported part | Brief section 6: B-rep modelling operations are not planned. M7: parametric editing, in Phase 3 | #23 and #24: round features of an imported part are recognised, and edited as field operations with undo, in Phase 1.5 | Added by the owner on 2026-12-11 (U47). Consistent with the brief: the field is edited, the STEP file and its faces are not |
| The viewer after Phase 1 | Brief section 5, P4: a viewer to see, probe and check a model. Q1: the CAD application, in Phase 4 | #25 to #27: the viewer reaches the controls the engine already has for one open model, a parameter change is evaluated in place, and earlier results are marked stale after an edit | Added by the owner on 2026-12-11 (U49). No new engine capability. Heavy batch work stays out of the page |
| Steps #1 to #7 before Gate 1 | Brief section 9: Gate 1 follows P6 | #1 to #7 run in Phase 1 | Decided by the owner on 2026-12-10 (U36) |
| First part of #20 before Gate 1 | Brief section 9: Gate 1 follows P6 | Shapes written in Python, after #5 | Decided by the owner on 2026-12-10 (U40) |
| Gate G1 | Brief section 5: after C4 | After C4, #15, #16, #29 and #30, and before #13 and #14: the work stops there and the owner confirms the gate | The owner's order of 2026-12-11 (U57) |
| Design with AI | Brief section 5: the CAD modelling layer is M7, in Phase 3. #20 and #21 stood in Phases 3 and 4 | #34 requirements as code, the first part of #21, #35 exact fillets, chamfers and shells, and the second part of #20, at the start of milestone 3 of Phase 2 | Added by the owner on 2026-12-11 (U58). Consistent: no B-rep kernel, and the features lower to fields |
| The order of Phase 2 | Brief section 5: C1, C2, C3, C4, then the gate | Four milestones: #31, #32, #33 and C1; C2; C3, C4, #15, #16, #29 and #30; the gate, then #13 and #14. Nominal tools until then | The owner's order of 2026-12-11 (U57) |
| The same bits on every operating system | N5: kernels use only correctly rounded operations, trigonometry is confined to building transforms. G67: two stored results keep Linux bits of their own | #29: a trigonometry of the engine's own, at the end of Phase 2 | Added by the owner on 2026-12-11 (U55). Fingerprints of parts with cones change once |
| Stock state and the status of its answers | [ARCHITECTURE.md](ARCHITECTURE.md), sections 3.2, 7.4 and 8: the stock is the block minus the union of sweeps, exact inside and a lower bound outside | #31: a step of its own with pass marks, first in Phase 2. Built: in the air an answer is exact only with a witness | Added by the owner on 2026-12-11 (U56). Consistent, and stricter than the architecture's line |
| Frames across several bodies | #2: the local-frame guard for one part. Section 12.4: setups are named in the project model | #32: explicit transforms and precision rules from machine zero to the tool, before C1 | Added by the owner on 2026-12-11 (U56). Consistent |
| Limits of GPU memory and time | P6, item 3: memory for large parts. C2: designed for 16 GB | #33: tiling or a stated fallback for large parts and heavy sweeps, in milestone 1 since the owner's order (U57) | Added by the owner on 2026-12-11 (U56). New for sweeps |
| Integrals and engagement | #16 of 2026-12-10 | The same step, named again with its method | Named again by the owner on 2026-12-11 (U56). No second step |
| Sizes on an imported part | Brief section 6: B-rep modelling operations are not planned. #24: resize, move and remove of a recognised feature | #30: the same edits shown as sizes with names, in the panel a design uses | Added by the owner on 2026-12-11 (U55). Consistent: the faces of the file stay as they are |
| A licence | U13: no licence yet | #7: an explicit `LICENSE` | Set aside by the owner on 2026-12-10 (U37, C9), and dropped on 2026-12-11 (U45) |
| Linux and CI | T2: MSVC and clang-cl on Windows | #3: a headless Linux preset and CI | New |
| Tool geometry | Brief section 3: a tool is a revolved 2D profile | Built as a stack of round stages in `(r, z)` with interval numbers (C1, U57). #13 fills them from a measurement. #17 adds the raw 3D solid for tools that do not spin | Consistent |
| B-rep kernel | Brief section 2: no B-rep modelling kernel | Unchanged. #22 rebuilds loops only at export. #24 edits the field and leaves the faces of the file as they are | Consistent. U33 draws the same line |

## What is ruled out

Recorded in [DECISIONS.md](DECISIONS.md), X1 to X9, and summarised in
[ARCHITECTURE.md](ARCHITECTURE.md), section 17: warping depth images for the live view, subtracting
a raw fluted tool, sphere tracing made safe by a gradient at one point, Hessians through the whole
tree, third derivatives of the field, hole checks by integrating curvature, voxel integrals with a
smoothed step, neural weights in the kernel, and second derivatives by a size of a design or by
a number of a toolpath (X9, the owner's word of 2026-12-11).
