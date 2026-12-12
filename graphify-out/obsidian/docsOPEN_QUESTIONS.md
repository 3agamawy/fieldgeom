---
source_file: "docs/OPEN_QUESTIONS.md"
type: "document"
community: "Community 84"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Community_84
---

# docs/OPEN_QUESTIONS.md

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [docs/OPEN_QUESTIONS.md](vscode://file/C:/Users/3agamawy/fieldgeom/docs/OPEN_QUESTIONS.md) · 651 lines

Recent commits:

- 2026-12-11 · `936a3bb5d` · Documents: the report of the first milestone of Phase 2, the specs of the next two, and the owner's answers
- 2026-12-11 · `7df99710b` · Documents: the report of Phase 1.5, and the steps added to the plan on 2026-12-11
- 2026-12-11 · `0749edafe` · Linux: the build runs on GitHub and passes, with the engine's own length of (x, y)
- 2026-12-11 · `1777200ea` · Phase 1 up to Gate 1: steps 1 to 7, shapes in Python, viewer sizes, five planned steps
- 2026-12-10 · `98917dd85` · docs: STEP export and cutting force planned, first part of the Python layer moved to Phase 1
- 2026-12-10 · `f8f420666` · docs: one roadmap of phases and steps, new sources in the one list
- 2026-12-10 · `af03dae94` · docs: engineering roadmap of 22 items, where fieldgeom sits, references
- 2026-12-10 · `7d8a50b7c` · bench: fg_face_work counts the work of a drawing by kind of face; open question A11
- 2026-12-10 · `49b538ba9` · docs: decisions G52 to G55, and the options of P6 items 1 and 4
- 2026-12-08 · `38314dd79` · docs: P4 as built, decisions and environment
- and 29 earlier

### Full text

#### Open questions

What I need from you. Each question says what is being decided, my recommendation, and what
changes with your answer, so "agreed" is a sufficient reply. Questions that the brief (version 2,
section 10) answered have been removed. The decisions are recorded in `DECISIONS.md`.

##### A. Affecting Phase 1 results now

**A1. One more real STEP file: a part with freeform surfaces.** Three files were asked for in
`samples/step/`. Two of yours arrived on 2026-12-04, and both were read without an error.

- Still wanted: a part with freeform surfaces. Freeform faces are built (2026-12-08,
  `reports/FREEFORM.md`) and tested on public files only.
- What real files are for: the test files I generate prove the reader agrees with my reading of the
  format. Only files from real CAD systems prove it agrees with them.
- Your files are private and secret (`DECISIONS.md`, U16). They stay on this computer only:
  `samples/` is ignored by git, and nothing about the parts is written into this repository.

**A2. Which CAD systems and STEP exporters do your customers use?** Systems differ in how they
write seams, units, assemblies and tolerances, and in which STEP flavour they export (AP203, AP214
or AP242).

- What your answer changes: which variants get tested first, and which public sample sets I look
  for.
- The sample files answer most of it. Each STEP file names the system that wrote it, and
  `fg inspect` prints that. A list from you covers the systems you have no file from yet.
- Your first two files (2026-12-04) name one system. It is not recorded here, because the files
  are private (`DECISIONS.md`, U16). A list from you is what answers this question in the repo.

**A3. Should B-spline edge curves be handled before P5?** The brief puts all B-spline geometry in
P5. Until then a face with a B-spline edge is "bound-only" (architecture section 4.6), even when
its surface is a plain cylinder. A hole drilled across a cylinder is the usual example.

- Yes, pull edge curves forward (into P2 or P3): parts made of analytic surfaces become fully
  exact before the viewer exists. It is a one-dimensional problem and much smaller than B-spline
  surfaces.
- No, keep the brief's order: less work before the viewer, and such parts show "unknown" regions
  in P4 until P5.
- The numbers, measured on the 37 public files on 2026-12-03 (`reports/P1.md`): 9.2% of the edges
  are B-splines and 22 of the 37 files have some. 1,478 of 7,987 faces (18.5%) are not exact yet.
  Only 228 of those lie on a B-spline surface: the other 1,250 (15.7% of all faces) are planes,
  cylinders and the like that merely have a B-spline edge.
- **Answered on 2026-12-05** (`DECISIONS.md`, U20): yes, as its own step right after step 2,
  behind its own gate and before step 3. My estimate is 2 to 4 hours. Not measured.

**A4. What your "approved" covers.** You wrote "approved" while the GATE 0 documents were being
finished. I read it as approval of `ARCHITECTURE.md` and of the pass criteria in `specs/P1.md` and
`specs/P2.md`, and I started P1. It does not cover anything the brief reserves for a separate ask
(B1, B2 below, and the Phase 4 roadmap). If you meant less, tell me and I stop.

**A5. An independent check against Open CASCADE, in tests only?** Raised again at GATE S1, as
`COST_PLAN.md` asks. Today nothing but my own generator and my own eyes checks the reader: the
generated files prove it agrees with my reading of the format, and the views of the real files look
right, but no second program has confirmed a number in them (`reports/P1.md`).

- What it would be: a test-only tool that reads the same files with Open CASCADE and compares
  bounding boxes, volumes, face counts and, in step 2, distances at sample points. It never ships
  and the product never links it.
- Yes: errors of mine that look plausible get caught. Estimated at $90 to $155, mostly in step 2.
  It changes the brief's rule "do not use OpenCascade", so it needs your explicit yes, and it means
  installing it (LGPL with an exception, used here as a separate test tool only).
- No: the brief stays as it is. Real files remain checked by eye and by the files you add (A1).
- Recommendation: yes, for tests only. A reader that only its author has checked is the largest
  risk left in P1.
- **Still open, by your choice on 2026-12-05.** To be raised again after the B-spline edge-curve
  step and before step 3.
- On 2026-12-06 you said what you want from it: once B-splines are read, install CadQuery (which
  brings Open CASCADE) and score the engine on the BenchCAD edit set, by working out its overlap
  measure for the 748 before/after pairs and comparing with the values recorded there. The install
  still waits for your yes at that point. Files that need B-spline surfaces (P5) stay outside the
  score until those are read.
- **Answered and run on 2026-12-06** ("lets run the occt and bench"): CadQuery 2.8.0 is in the
  project's own environment, used by a test script outside the repo only. Results in
  `reports/P2.md`, "After part 2d: the outside check". In short: 745 pairs, 26,956,671 points,
  19 disagreements, each checked by hand against the part's own geometry and each an error of
  Open CASCADE's; no file failed.

**A6. Inside or outside by rays, in a file with large gaps.** Not a question for you: a known limit.
Where the nearest edge has no side of its own, the sign comes from counting how often a ray passes
through the surface (`ARCHITECTURE.md`, section 4.4). In a file whose pieces are apart by `tau`, a
ray is given up when it crosses a face's surface within `4 x tau` of that face's edges.

- What is not covered: a ray that runs almost along a face can cross its surface farther from the
  edge than that and still pass through the gap. It needs both a large gap and a ray within a few
  degrees of a face. No test and no real file has shown it.
- What would close it: measuring how close the ray itself comes to each edge, or the generalized
  winding number. To be decided with P6 (hardening on real files).
- Found while checking real files in step 2: a public test file with a 0.3 mm step gave a wrong
  side at 1 of 6,222 points before the present rule, and none after.

**A7. A closed shell that is not the boundary of a solid.** A known gap, with a choice to make.
The engine takes a closed shell to be the boundary of a solid. A file can hold a closed shell whose
faces pass through each other or lie on top of each other. For such a shell "inside" has no single
meaning, and the engine still answers "certified".

- Found on 2026-12-06 in the public BenchCAD edit set (1,496 STEP files written by Open CASCADE
  7.9): three of its files are like this. In one, pocket outlines overlap. In two, a revolved
  outline crosses itself. At 150 points per solid the sign from the nearest feature and the sign
  from rays disagreed at 13, 103 and 18 points of those three files. In the other 1,493 files
  they agreed at all 2,700,571 points compared (2,000 points per solid).
- What the reader says today: one of the three gets a warning (`brep.face_orientation`, for a face
  made only of hole outlines). The other two get none.
- What would close it, in two sizes:
  - Small: when a solid is prepared, compare the two signs at a fixed number of seeded points.
    Where they disagree, warn and stop certifying that solid's sign. It finds cases as coarse as
    these three. Finding nothing proves nothing.
  - Full: an exact test that no two faces of a shell cross. It belongs with P6 (hardening on real
    files).
- Until one of them exists, the three files are kept apart on this computer and the tests do not
  read them.
- 2026-12-09, decided by you for P6: every solid is searched as it is read, not only those with
  freeform faces; `--overlap-check freeform` keeps the way before (decision G54). The search finds
  surfaces that cross and flat pieces that lie on top of each other. Finding nothing still proves
  nothing: the exact test that no two faces cross is still open.
- **2026-12-08: the small size exists for solids with freeform faces** (`DECISIONS.md`, G43). It
  finds 10 coil springs in the BenchCAD set. In some the wire is clearly thicker than the gap between
  the end coils. In the others neighbouring turns overlap by about 0.003 mm. All ten now give no
  side. Before the check, the sides next to the overlap were wrong and called certain.
- The set has 26 spring files. 12 torsion springs and 3 coil springs get every answer. These 10
  coil springs run through themselves. One coil spring is invalid for Open CASCADE too (A10).
- **Answered the same day: such a solid counts as one body**, the union of what overlaps
  (`DECISIONS.md`, G46). All ten now get an answer. 198,550 points judged against a fine mesh, 0
  wrong. At 1 of 200,000 points the side is open: it lies on the surface within its error bound.
- **For later (your word, 2026-12-08: "keep as is, but save that as a question for later"):** should
  every solid be searched this way, and not only those with freeform faces? Until then, a solid with
  only flat and round faces that overlap can still get a wrong side that is called certain. The
  search costs a little loading time. To be asked again when P6 (hardening on real files) starts.

**A8. What is not evaluated yet, besides B-splines.** Measured on 2026-12-06 on the 1,588 public
files: what the reader reported, and the status of the field at 200 seeded points a file, in a box
1.2 times the part's own.

- Where nothing is unread and no shell fault is reported, every point was certified: 1,195 of 1,195
  files. One more file of that group is a test file with an edge that has no curve.
- **Hyperbola and parabola edges** (a plane cutting a cone): 36 files. `specs/P1.md` lists them as
  unsupported and no plan item reads them. **Answered on 2026-12-06: yes, read them in part 2d
  together with the B-spline edge curves.** The estimate for them is to be given at the 2d gate.
- Surfaces of revolution: 18 files. **Read since 2026-12-08**, like surfaces of extrusion and
  B-spline surfaces (`reports/FREEFORM.md`).
- Shells reported as faulty (not closed, more than two faces on an edge, faces that disagree about
  the outside, loops that do not close): 66 files, 64 of them in the BenchCAD set. Examined on
  2026-12-08 for the 62 that give no side in the comparison with Open CASCADE, see A10.
- Not solids, and not converted by design: wireframe in 20 files, meshes in 16, surface models and
  open shells in 14. **Decided on 2026-12-06: not now.** They are added afterwards only if a part
  of yours needs one. What each would involve was told to you in chat that day: a mesh needs a
  decision on what its error bound means, a sheet needs a decision on how to say "no inside" (or a
  thickness), wireframe has no field.
- Share of points certified, by the first cause that applies to a file: a shell fault or a gap
  warning 38.8% (103 files), a kind that is not supported 21.4% (118), B-spline surfaces 32.8%
  (64), B-spline edge curves and nothing else 14.0% (104). All files together: 81.8% certified,
  18.0% unknown, 0.2% bound-only.

**A10. Solids that our reader refuses as not closed. Found, answered and built on 2026-12-08: 61 of
the 62 are read now** (`DECISIONS.md`, G44 and G45). 1,208,085 points judged against a fine mesh, 0
wrong. The one that Open CASCADE calls invalid too stays refused. The record as found: In the
BenchCAD edit set 62 files (4.2%) have a solid that breaks the rule for a closed solid as we read
it: every edge joins two faces, and the two run along it in opposite directions. So no point gets a
side. All were written by Open CASCADE.

Checked again the same day, after you asked whether the fault is the files' or ours:

- A count from the text of the files alone, without the engine, marks the same 62 of the 1,490
  files and no other. In the other 1,428 files all 215,861 edges between two faces keep the rule.
  Both checks are ours and read the rule the same way.
- Open CASCADE reads 61 of the 62 as valid solids, and their volumes fit its own count of points
  inside. So these parts have a clear inside. "Faulty" fits one file of the 62.

| What the file does | Files | The file or us | What we could do |
|---|---|---|---|
| An edge is used four times: two parts of a solid touch along a line | 27 | Us. Open CASCADE keeps the edge with its four faces and calls the solid valid | Read it as valid: each pair of faces is told apart by direction and angle. No repair of the file |
| The same, and loops whose edges are not listed in order | 12 | Us, as above | The same, and put the edges of a loop in order |
| One face runs round its outline the other way from all its neighbours. In 20 of 23 files it is a face on a torus: bent rods, turned parts, rounded edges | 22 | Not settled. Open CASCADE calls them valid. Whether it corrects them while reading could not be found out: its switches for that did not answer from Python. Torus faces as such are not the cause: 92 of them in 61 other files keep the rule | Take the direction from the neighbours, with a warning. A repair if the file is at fault, and the brief rules out healing |
| The same, and loops not in order (a coil spring) | 1 | The file. Open CASCADE calls it invalid too | Keep refusing it |

- The loops "not in order" were corners written twice: two vertices at the same place, 0 mm apart.
- One of the 62, a rivet, led to a fault of ours under the top of a dome (`DECISIONS.md`, G48).
- Besides these, one closed part (2 files, the same solid) has no answer: an edge on a hyperbola
  with a half-axis of 0.00003 mm that reaches out 86 mm, which the edge code refuses.

**A9. Loose bounds on the mid-plane of a model with B-spline edges. Found 2026-12-06, after part
2d. Fixed the same day (`DECISIONS.md`, E16): on the plane z = 0 all 6,400 points are now
certified with a widest bound of 3.08e-5 mm, as on the other two planes.** The record as found: On `cylinder_cross_hole.stp` (a cylinder of radius 8 with a cross hole of radius 3
along x) the answers are correct and certified, but along the plane z = 0 the bound is far wider
than elsewhere. Measured on an 80 by 80 grid, x and y from -10 to 10:

| Plane | Certified | Bound above 0.001 mm | Widest bound |
|---|---|---|---|
| z = 0 | 6,400 of 6,400 | 2,196 (34.3%) | 2.5 mm |
| z = 0.37 | 6,400 of 6,400 | 0 | 3.08e-5 mm |
| z = 2.5 | 6,400 of 6,400 | 0 | 3.08e-5 mm |

At (0, 5, 0) the answer is -2.5 give or take 0.5, the true distance is -2. The randomly placed
points of the part 2d tests never lay on that plane, so they did not see it.

- **Cause, traced:** the plane z = 0 meets each fitted curve exactly at two joints between its
  pieces. Both pieces reported each crossing, one as certain and one not, and counted over the
  whole edge that could not be settled. My first suspicion (a seam vertex) was wrong. The same
  flaw gave bounds up to 5.3 mm on test models whose arcs are written as B-spline curves.
- **Why it matters:** an axis-aligned slice through a hole is the most natural one to look at, and
  the goal is submicron.
- **Plan (the user's word, 2026-12-06):** first run the outside check (A5) and the BenchCAD score,
  see what else turns up, and then decide the fixes together.

**A11. P6 left two items open, and a drawing that works on flat faces it does not need to.** Written
on 2026-12-10 after the unattended run of `plans/P6.md` (`reports/P6.md`); nothing here is pushed.

- **Item 2, freeform points left to the processor: stopped without a fix.** On the public parts the
  mark holds (at most 2% of the points). Your own part still misses it, and it takes minutes for the
  solid; the figures are in `samples/P6_PRIVATE.md` only. What was tried: the cell limit is not what
  holds it back (the bricks came out identical without it), and the processor already spreads its
  points over all its threads. Not yet tried: answering more of those points on the GPU (the main
  reasons are "side" and "trim"), and a nearest-piece search that starts from the GPU's answer.
- **Item 3, large parts on the GPU: half done.** Building takes about half the GPU memory it took
  (buffers now grow where they are, `DECISIONS.md` G53). Still open: building the bricks a part of
  space at a time from the start, with finer cells where lists are long, and the run of your two
  large parts under the 10 GB cap with nothing else heavy running. One of them gets onto the GPU
  now; the other still asks for more than the limit. **Question for you:** build a part of space at a
  time (a bigger change, but it scales to any size), or first try again with everything else closed?
- **Found on 2026-12-10, the drawing works on flat faces it does not need to.** The drawing lays the
  same fine grid over every face and then checks each triangle against the field; it never looks at
  the kind of face. Measured on four public parts drawn on the processor (`bench/face_work.cpp`):
  flat faces take 40 to 79% of the points asked and 45 to 82% of the triangles. A flat face needs
  far fewer triangles than that (my estimate, not measured). Faces that lie against another part are
  not drawn and cost about 2% of the points, so hiding them is not the issue. With the GPU the
  waste is small in seconds; on the processor it is most of the time. A fix would use coarse cells
  inside a flat face and the fine grid only at its edges. The catch: away from the edges that part of
  the picture would trust the face's own formula, where now every triangle is checked against the
  field.
- **Found the same day, one solid can keep a whole assembly off the GPU.** A solid marked as passing
  through itself (`face_set.crossing`) is not given to the GPU, and then the whole file is answered by
  the processor. The same mark was a false alarm on a part in step 3 (fixed in `0f3edd92c`), so it is
  worth checking whether a mark on a large assembly is real. It is a measurement to make first, not
  a fix.
- **My recommendation:** check the crossing marks first, since a false one costs the most, then do
  the flat-face saving, then item 3's part-by-part build. Item 2 needs a decision on how much more
  to spend, since it did not give way to the cheap ideas.

##### B. Needed before a later item can start

**B1. CUDA Toolkit, before P3. Answered: yes, 2026-12-06** (`DECISIONS.md`, U24). It is unpacked
to `D:\cuda-12.6.2` (`ENVIRONMENT.md`). The question as it was asked:

- What: CUDA 12.6 Update 1 or 2, which fits the installed driver, installed to D: or E:. A
  multi-gigabyte download from NVIDIA. Details in `ENVIRONMENT.md`.
- Yes: I install it when P2 is done and go straight on to P3.
- No answer: I stop after P2 and ask again.

**B2. Node.js with npm, before P4. Answered on 2026-12-08: yes.** Unpacked to `D:\node-v26.14.0`.
Needed to build and test the browser UI. Not needed to run the
engine. Its licence has not been checked yet and will be before I ask you to approve the install.

- Yes: installed when P3 is done. No answer: I stop after P3 and ask.

**B3. Python packages for P2.** nanobind, NumPy and pytest go into the project's own `.venv`, as
`ENVIRONMENT.md` has said since the first gate. Nothing system-wide. I will do this at the start of
the bindings work unless you object.

**B4. Pass criteria for P3 to P6.** The brief says both "confirm pass criteria with me before each
item starts" and "do P1 to P6 in order without waiting for me between items".

- Proposal: before each item I write its spec with criteria in plain language and commit it. I go
  on without waiting if the criteria stay within the outline in `specs/TEST_PLAN.md`. I stop if
  they have to depart from it. You can change any criterion at any time.
- If you prefer to confirm each one: say so, and I stop before every item with its spec.

**B5 to B9: what the CAD and CAM layers (Phase 4) will need from the engine.** Raised 2026-12-06,
when you asked what the engine must consider now. Not needed for step 3. None blocks Phase 1.
Each is due at the item named, so that nothing built before it has to be redone.

**B5. A true distance next to openings: the Exact mode. Due before C1 (Phase 2).** A part written
as block minus cutters gives only a lower bound next to an opening, and says so (bound-only; the
witness interactive, page 14). Viewing and inside or outside are unaffected. A tool offset, a
clearance or a gouge check needs the true distance there. ARCHITECTURE 6.2 plans it as
`Certify::Exact`, a search for the true nearest point when the witness check fails.

**B6. Updating after an edit. Due when the brick cache is designed (P3).** Nothing yet says what
is recomputed when one feature changes. For interactive design only the region the edit touches
should be, so the cache needs to know which bricks a node can affect. Cheap to design into the
cache, costly to add after it.

**B7. Faces that touch or coincide. Due before the CAD layer (M7), cheap at any time.** Parts
stacked face to face, as designers do, leave two surfaces in one place, and the engine refuses to
certify such a tie (the RC chassis showed it on 2026-12-06; sinking the parts 1 mm into each other
cleared it). The CAD layer needs a rule, such as joining coplanar faces when a union is built.

**B8. Names for edges and corners, not only faces. Due before curve tracing (M5) and drawings
(Q4).** Dimensions, chamfers, fillets and inspected features point at edges. Identity today is per
face. An edge can be named as the pair of faces that meet there, which should be written into the
identity scheme before anything refers to edges.

**B9. Attributes on faces and features. Due before the CAD application (Q1) and inspection (Q5).**
Tolerances, surface finish, material and thread data. The shape file holds names only. Its format
is versioned, so they can be added later with a migration; leaving room for them earlier makes
that migration trivial.

**B10. What the toolpath format keeps. Answered on 2026-12-11 (`DECISIONS.md`, U59): arcs as arcs,
the tool axis as a direction, smooth curves as curves, and the surface each stretch belongs to.
G-code comes first, and nothing in the format may assume it (C6). The speed along a curve, which
the proposal below also names, was not in the list you said yes to: it is process data and is
carried beside the geometry, in `motion`, unless you say otherwise. The reminder you asked for on
2026-12-06 was given.** G-code is to be one output of the toolpath and not its form, so the format has
to keep what G-code loses. The plan already keeps arcs as arcs and the tool axis as a direction
(`PRODUCT_ROADMAP.md`, section 3). Proposal: also keep smooth curves as curves, the speed along
them, and which surface of the field each stretch belongs to, with G-code written from that. See
C6 for what it makes possible.

**B11. Exact distances for parts designed here. Done on 2026-12-07 (`reports/DESIGNS.md`), except
for designs with an offset and designs that hold a STEP solid.** How it was before: a design is a min and
max of simple pieces, and that gives a lower bound where pieces cut each other. On a milled test part
the distance was exact at 17,065 of 20,000 points and up to 5.8 mm too small at the rest, never too
large, and the engine says which is which. A clearance that is too small is safe but wrong, and a
toolpath needs the true one. You set it aside for later on 2026-12-07.

**B12. Parts designed here on the GPU. Done on 2026-12-07 (`reports/DESIGNS.md`), with the same two
exceptions.** They still run on the processor.

**B13. One identity for a part. Due before the CAD layer (M7). Raised by you on 2026-12-07 as
something to work out for design.** The fingerprint of a design comes from its features, that of a
STEP file from its faces. So one part has two codes when it is designed here and also comes as STEP,
and two designs of the same shape have two codes. A design tool will need to say "this is the same
part" across both. Directions, none tried:

- Make the code from the faces, edges and corners that a design gives. The engine works those out
  since 2026-12-07 (U33, which also draws the line to a B-rep kernel).
- Keep two codes with two meanings: one for how a part is made, one for its shape.
- Compare two parts through their fields within a tolerance, without a code.

**B14. A fixture that the search may change. Nothing to decide yet. Raised by you on 2026-12-07 so
that the engine allows for it.** A fixture normally stays as it is and is prepared once. But it may
have to change when that gives a better toolpath (U28, and your word of 2026-12-07). The plan
already fits: a setup names its fixture as a node of the field graph, like a part, and an operation
names the faces it cuts (`ARCHITECTURE.md`, section 12.4). What the engine has to keep to, so that
nothing is redone later:

- A fixture that the engine makes is a design: fields from the start, with named sizes, and never a
  STEP solid. That is more exact, and cheaper to prepare and to change (your word of 2026-12-07:
  this is an engine that makes fields). STEP is only for a fixture that you hand over as a file.
- Every solid is prepared on its own and placed separately: part, fixture, each clamp. That is so
  for STEP solids since step 5, stage 3. Parts designed here have to go on the GPU the same way
  (B12), so that a designed fixture and a STEP part run together.
- A fixture that the engine makes will often be cut from the part's own shape, like soft jaws: a
  block with the part taken out. So a design that holds a STEP solid should be possible on the GPU.
  Not possible yet: such a design gets no table (`reports/DESIGNS.md`). It is extra work.
- A rebuild after a small change adds the new cells and leaves the old ones alone. Then several
  versions of a fixture or a part can be on the GPU at once and share what they have in common,
  which a search over many versions needs. The stock that is cut away in Phase 2 changes in the same
  way.
- Later, and small: an arrangement of the solids for each simulation (`brick::Pose` has a field to
  spare for it), and a safety distance for each solid in place of one tolerance for all.

A first idea for the choice itself, not agreed: run the search with the fixture and with the part
alone, which is the best that any fixture allows for room around the tool, and compare the two on
the faces the setup cuts. A small gap: the fixture stays. A large one: change it, the cheapest
change first, by what the user puts first. Whether a fixture holds the part (vibration, stability)
cannot be judged without cutting physics (U29). Cutting force is planned since 2026-12-10, as the
second half of step #17 in Phase 2 (U39). Until it is built the limits on clamping come from the
user: judged by clearance alone, less fixture always looks better.

**B15. Simulations that an AI can call. Done on 2026-12-08 (`reports/SIMULATE.md`).** A job in the
engine's interface, a Python module and `fg simulate`. The engine stays loaded, and so do the
fixture and the motions on the GPU. Left for later: flat end mills, the way between two places of a
motion, versions of the fixture in one call, and a run on several GPUs.

**B16. An engine without a GPU. Proposed in the same review, not agreed. No date.** The bricks run
on the processor with the same bits as on the GPU: 17 to 28 million points a second on three public
parts, where the reference gives 0.07 to 0.15 on the same processors (`reports/STEP5.md`, "Where the time goes"). But an
engine without a GPU, or with `--no-gpu`, asks the reference about every point. The brief wants the
engine not to depend on where the GPU runs (C1). An evaluator on the bricks of the processor would
close that.

**B17. The 22 steps you added to the plan on 2026-12-10: their order, and what each needs from
you.** They are steps #1 to #22 of `ROADMAP.md` (`DECISIONS.md`, U34 and U38). Steps #1 to #7 and
the first part of #20 were built on 2026-12-10 (`reports/STEPS_1_TO_7.md`). Steps #8 to #12 and
#23 to #27, all of Phase 1.5, were built on 2026-12-11 on your order (`reports/PHASE_1_5.md`).
Phase 2 was ordered by you on 2026-12-11 (U57), and its first milestone, #31, #32, #33 and C1, was
built that day (`reports/PHASE_2_M1.md`). None of the others is started. Before any of them starts, its pass marks are explained and confirmed with you, as for every step
of the plan. What is open now:

- **Your order of 2026-12-11 for Phase 2, and how I read it** (`DECISIONS.md`, U57). **The
  message reached me from its item 4 on. Items 1 to 3 did not arrive, and I do not know what
  they say.** My readings were confirmed by you on 2026-12-11 (U59): the order of the steps in four
  milestones; #17, which your plan does not name, after #14; a stop and a report after each
  milestone; and pass marks written by me before each step and reviewed by you at the stop, as
  for Phase 1.5. You accepted marks 146 to 167 of milestone 1 as written (`specs/PHASE_2_M1.md`),
  and it was committed and pushed on your word. **Still open: items 1 to 3.** Your "yes" came
  without their text. I carry on without them and take them in when they come.
- **Before milestone 2 (C2): answered on 2026-12-11 (U59).** The draft marks of `specs/C2.md`
  are accepted and are marks 168 to 175. The workload is a shallow dome. 10,000 points are
  checked with every move asked. Times are reported for the GTX 1080 here, and for the RTX 5070
  when the second computer runs the benchmark. No target for time is set.
- **Before milestone 3 (C3)**, from `specs/C3.md`. Answered on 2026-12-11 (U59): B10; the first
  G-code is that of the Mazatrol 640M control of your Variaxis; no number for a gouge is fixed in
  the engine, every overcut is reported and the limit is an input of each job. **Still open:**
  whether work offsets and a tool table are read in C3, and where the tools of a program come
  from until #13 (my proposal: a nominal tool for each tool number, given beside the program).
- **The four steps for design with AI, added by you on 2026-12-11** (`DECISIONS.md`, U58): #34,
  the first part of #21, #35 and the second part of #20, at the start of milestone 3. Planned
  only. Answered on 2026-12-11 (U59): requirements are written in a file of their own beside the
  shape file; which kinds come first is not decided now, because their limits vary with
  material, tooling and conditions, so the engine fixes no limit and it is asked again when #34
  starts; the baseline for the first-draft measurement is whichever other system is fastest, so
  more than one is measured where I can reach it (a link to a commercial CAD system would be
  yours to set up). My reading that I report when the four are built, before C3 starts, stands
  with the order you confirmed.
- **Step #32, frames:** the travel of your machine and its rotary axes. **Still open.** You
  pointed me to the documents of the machine on 2026-12-11 (U59). They name it, a Variaxis 630-5X
  with an M640M 5X control, and hold no figure for the travel. It is to be read from the stroke
  limits stored in the control, or taken from the maker's public data sheet, and shown to you
  before C3. The marks of milestone 1 reach 1,000,000 mm from machine zero, to show how the
  bound grows.
- **Step #33, limits:** how much memory and how long a job may take, for each kind of job. Not
  answered, so they stay numbers a caller gives. The layer is not in the service.

- **Your order of 2026-12-11 for Phase 1.5, and how I read it** (`DECISIONS.md`, U51). Three
  readings, each told to you and not answered yet: that GATE 1 is passed; that the pass marks, 94
  to 141, are written by me before each step and reviewed by you afterwards
  (`specs/PHASE_1_5.md`); and that "read and fix it" covers the pushes the Linux fix needed.
  Phase 1.5 was pushed on your word on 2026-12-11, and the Linux run on GitHub for it ended in
  success. If a reading is wrong, say which, and I change what follows from it.

- **When steps #1 to #7 run. Answered on 2026-12-10: in Phase 1, before the gate** (`DECISIONS.md`,
  U36). I had recommended the Gate 1 review first. Within the seven, my proposal is #1 and #5
  first, because the binary form of an identity and the shape file are the two contracts that
  everything later will depend on. #2, #3, #4, #6 and #7 can follow in any order. **On 2026-12-10 you moved the first part of #20,
  shapes written in Python, to right after #5** (`DECISIONS.md`, U40).
- **Where the added steps stand among the brief's steps in Phases 2 to 4.** You gave the phase of
  each. Inside a phase I ordered them by what each needs (`ROADMAP.md`, "All steps in order"):
  #31, #32, C1, C2, #33, C3, #13, #14, C4, #15, #16, #17, #29, #30 in Phase 2 (#29 to #33 were
  added on 2026-12-11, `DECISIONS.md`, U55 and U56); M4, #18, #19, M5, M6, M7, the rest of #20 in Phase 3; Q1
  to Q5, #21, #22 in Phase 4. This is a proposal. It costs nothing to change until a phase starts,
  and it is confirmed with you then. **Answered for Phase 2 on 2026-12-11 (U57):** you gave the
  order with the start of the phase: #31, #32, #33, C1, then C2, then C3, C4, #15, #16, #29, #30,
  then a stop before Gate G1, #13 and #14. #17 is not in your order, and I left it after #14.
- **Steps #23 and #24, added by you on 2026-12-11** (`DECISIONS.md`, U47): round features
  recognised on an imported part, and edits of them as field operations with undo, both in Phase
  1.5. Built on 2026-12-11 (`reports/PHASE_1_5.md`, marks 122 to 130). Still open: where the true
  list of features of the public files comes from, and the values for precision and recall (today
  both are counted on generated parts only, whose features are known); whether an edit that
  reaches a neighbour is refused (today it is applied, reported as `ambiguous`, and the faces it
  reaches are named); how an edited part is saved (not built); and how a counterbore and a
  drilled point should be read (today: a recognized narrow hole with an unsupported wide wall,
  and unsupported). The width of the provenance record is answered: 64 bits (U46).
- **Steps #25 to #27, added by you on 2026-12-11** (`DECISIONS.md`, U49): the engine's controls in
  the viewer, a parameter change evaluated in place, and a mark on results that an edit made
  stale. Built on 2026-12-11 (`reports/PHASE_1_5.md`, marks 131 to 141). Open: your review of the
  marks. **Answered on 2026-12-11 for #27:** after an undo back to the state a result was
  made on, the result stays marked (`DECISIONS.md`, U50).
- **Gate G1.** The brief places the thesis check right after C4. I have listed it at the end of
  Phase 2, after #13 to #17, by your rule for Phase 1 that the steps of a phase run before its
  gate (U36). If it should run right after C4, so that the check comes before the work of #15 to
  #17, say so and I move it. **Answered on 2026-12-11 (U57):** the work stops and reports after
  milestone 3 (C3, C4, #15, #16, #29, #30), before #13 and #14, and you confirm the gate there.
- **Step #1, the provenance record: built. The widths: answered on 2026-12-11, 64 bits stay for
  now** (`DECISIONS.md`, U43 and U46). You asked for 16 bytes only if nothing but the size
  changed, and more would: Python would hold a pair in place of one number, the text form would
  double, and your instruction for the step names 64 bits. It comes back when the record of a
  swept cut is designed (C1 to C3), where 20 bits may not hold every move of a toolpath.
  **It is back, 2026-12-11: the record of a swept cut is designed, and it fits the 64 bits**
  (`DECISIONS.md`, G90). Role "swept cut", then the move in 20 bits, the stage of the tool and
  the cut in 18 bits each: 1,048,576 moves of one cut, 262,144 cuts, and 4,096 stages of one
  tool (a face number of 32 bits holds move and stage). A program with more moves fits as
  several cuts, and more than that is refused by name. The 500,000 cutter locations of C2 fit in
  one cut. **Say if 64 bits stay.** One
  record of 64 bits: role 8, operation 20, and two parents of 18 bits
  each. So a node id goes up to 1,048,575, a face number to 262,142, and there are at most 262,143
  placements. A record of 16 bytes would lift all three, at twice the size. It is cheap to change
  until a saved selection or a customer's file holds it.
- **Step #3, CI: runs on GitHub's own service since 2026-12-11, 551 of 551 tests.** Nothing
  private can reach it, because sample files are never in the repository. **A question for you:**
  two stored results have other bits on Linux than on Windows, one model of 25 and one surface of
  7, because the field takes `tan`, `sin` and `atan` from the C library, and the two libraries
  differ by one bit there (`DECISIONS.md`, G67). Today each system is held to its own bits for
  those two. A trigonometry of the engine's own would give the same bits everywhere. It costs a
  careful piece of numerical code with its own tests, and it changes the stored bits on Windows
  once. If "the same fingerprint on every computer" is to hold across Linux and Windows for every
  part, say so and it is planned. **Answered on 2026-12-11 (`DECISIONS.md`, U55):** yes, ideally
  the same bits and fingerprints on every operating system. It is planned as step #29, at the end
  of Phase 2 (`ROADMAP.md`). Not built.
- **Step #5, what the frozen format promises: for your review at GATE 1** (`DECISIONS.md`, U44;
  `specs/SHAPE_FORMAT.md`). The engine reads version 1 and refuses every other version by name.
  The earlier spelling of the version member is still read and never written. It is cheap to
  reword until a file outside this repository depends on it.
- **Step #8, the three surface paths.** Built and measured on 2026-12-11 on the GTX 1080 here
  (`reports/PHASE_1_5.md`, marks 94 to 102). Open: whether they are measured again on the GPU a
  customer would have, what counts as a pass for the time from an edit to the picture and for
  memory, and which path the page starts with. All three stay either way (U41).
- **Step #13, the tool twin.** Two files of yours would be needed: a vendor's STEP of a tool with
  its holder, and what your presetter exports for the same tool. Both would be private and stay on
  this computer (U16).
- **The open points of P6** (A11) come before all of this or beside it, as you choose.

##### C. Product questions that do not block Phase 1

**C1. Where does the GPU run for customers?** Not decided, and the engine does not depend on it.

| Option | Customer needs | Their CAD files | Cost in outline | Main drawback |
|---|---|---|---|---|
| A. On the customer's workstation | a supported NVIDIA card, an installer | never leave the machine | none for us to run. Support for many hardware combinations | NVIDIA only until another backend exists |
| B. Hosted on our GPU servers | a browser | uploaded to us, stored per customer, technically visible to whoever runs the servers | GPU time, paid by us | confidentiality terms that many machining customers work under. Needs a security programme and contracts |
| C. On a server at the customer's site | one GPU server for several seats | stay on their network | the customer buys the server. Installation and support effort for us | slower to sell and update |
| D. In the browser's own GPU (WebGPU) | a recent browser | never leave the machine | none to run, no installer | a second GPU backend. Single precision only and no rounding control, so wider error margins |

- Hosting prices, as an indication only: about $0.53 per hour for an AWS instance with one T4
  card, about $0.80 with one L4, about $1.01 with one A10G (Linux, on demand, US East). These are
  from third-party trackers of AWS's price list, checked in late 2026, not from AWS's own page:
  [cloud-credits.org](https://cloud-credits.org/prices/ec2),
  [cloudprice.net](https://cloudprice.net/aws/ec2/instances/g4dn.xlarge),
  [opslyft.com](https://www.opslyft.com/blog/aws-gpu-pricing).
- Not known: how many customers one GPU serves, because no job has been timed. P3 and P4 give the
  timings that turn an hourly price into a cost per customer.
- What your answer changes: A and C need an installer and a hardware support list. B needs
  accounts, storage per customer and security work. D needs a second backend. A, B and C run the
  same software.
- Recommendation: keep all four possible, build nothing specific to any in Phase 1, decide after
  GATE 1 with measurements.

**C2. No STEP export in the product. Closed on 2026-12-10 for the export: it is planned** (step
#22, `DECISIONS.md`, U39). Until then the brief ruled out STEP export and a B-rep kernel, so a
design made in the Phase 4 CAD application could leave it only as a mesh, a drawing or a toolpath.
What still holds: local edits of imported geometry (move a face, remove a fillet) are unavailable,
because the B-rep kernel stays ruled out. Recorded here so it is a choice and not a surprise. No
action needed now.

- Seen on 2026-12-06: a shape file can be rebuilt, node by node, in an outside kernel and written
  as STEP from there. A script did that for the RC chassis with CadQuery (Open CASCADE), outside
  the repo, and the two agreed at 20,000 points. A product route of that kind would change the
  brief's rule and is your decision, at the latest before Q1.
- 2026-12-10: the plan now holds STEP export as step #22, which you added that day, written by the
  engine itself and without an outside kernel. You confirmed that it changes the brief's rule (C8,
  U39).

**C3. NanoVDB licence (the brief asked for a report before anything is built on it).** The OpenVDB
repository, which contains NanoVDB, carries the Apache License 2.0, read from the repository on
2026-12-03. That is permissive. Nothing is built on it. Gate G1 compares it with a hash grid, and
the choice is yours then.

**C4. The Mazak machine (for Q3, later).** Which control options the VARIAXIS 630-5X with the M640M
has, and two or three programs that run on it today, will be needed when the post-processor is
planned. Nothing is needed now.

**C6. Driving machines without G-code. Due when Q3 is planned. You asked on 2026-12-06 to be
reminded then.** You asked whether a design that is a 3D field all the way through needs G-code at
the end. Bought machines do: their control takes nothing else from us. The other cases:

- Our own CNC controllers: send the motion itself, as smooth curves of tool position, tool angle
  and speed over time. The field knows how much material the tool is in at each moment, so speed
  can be planned ahead.
- Printers that cure or jet whole layers (resin, inkjet): they take an image per layer, and a layer
  is a slice of the field. No mesh and no G-code in between.
- Filament printers: still a path, with walls and infill taken from the field.

Emergency stop, limits and servo control stay in a real-time controller on the machine in every
case. None of this is measured. What a yes would change in the brief: "controller firmware" is
listed as not planned, and so is "error compensation", which correcting a path after probing would
be. 3D printing is not in the brief at all.

**C7. Reading GD&T from STEP files.** AP242 files can hold tolerances and datums, and the reader does
not take them today. When should it? Due when Q1 is planned at the latest. The rest of this question
was answered on 2026-12-07 (`DECISIONS.md`, U27 to U29).

**C5. Matching faces between two exports of the same part.** When a customer revises a part and
exports again, entity ids change. Whether faces can be matched by names in the file depends on the
exporting system (question A2). I will report what your files contain after P6.

**C8. Two of the steps you added on 2026-12-10 went against the brief. Answered that day: yes to
both** (`DECISIONS.md`, U39). Brief section 6 said "Not planned at all: STEP export, B-rep modeling
operations, a B-rep kernel, force and wear physics, error compensation, controller firmware", and
the 22 steps you added had two of these.

- **Step #22, selective analytic STEP export (Phase 4): planned.** A design made here can leave as
  a STEP file with real faces, for the faces that have an exact analytic form. The outlines of the
  faces are worked out when the file is written, by tracing where fields meet (M5), and nothing is
  modelled on them, so the rule against a B-rep kernel is not touched. Brief section 6 and
  `PRODUCT_ROADMAP.md` are changed, and C2 is closed.
- **Step #17, cutting force, deflection of thin walls and chatter (Phase 2): planned.** The first
  half of step #17, tools that do not spin (probes, broaching, oriented retracts), was never in
  question. The second half is physics, which you had kept out "for now" on 2026-12-07
  (`DECISIONS.md`, U29). Brief section 6 is changed: force physics is planned, wear physics is
  still not. Still to come from you, when the step is specified: measurements from a real machine,
  because a force model cannot be checked by geometry alone.

**C9. A licence for the project (step #7). Closed on 2026-12-11: "c9 forget it"** (`DECISIONS.md`,
U45). No licence is added and the question is not raised again unless you raise it. What follows
is its history. The code has none (`DECISIONS.md`, U13; brief
section 10, C5), and step #7 asks for an explicit `LICENSE`. Which one is your decision. Nothing is
added until you choose. **Set aside by you on 2026-12-10** ("not sure disregard for now, but notify
me if it comes up again"; `DECISIONS.md`, U37). The rest of step #7 goes on without it, and I raise
this again when it comes up. **It came up on 2026-12-10, when step #7 was built:** no `LICENSE`
file and no licence statement was added, and the report at GATE 1 tells you so. The fetch script
of that step names the terms of each public source and changes none of them.

##### D. What I needed and could not get

**D1. The text of the ISO STEP standards.** Paywalled and not used. What was obtained instead is in
`DECISIONS.md`, P6 to P9. What could not be obtained or verified:

- The published text of the exchange-file format. A committee draft of the third edition is public
  and its grammar is used. If the published text differs, real files would show it.
- A recommended practice for units. None is listed at the implementor forum. Units are read as the
  schemas define them.
- Terms of use for the forum's test-round files found in the STEPcode repository. None are stated.
  They are used for local reading tests only and are not redistributed.
- Which CAD system wrote each NIST file. NIST removed that information from the files.
- The rule for the knots of B-spline curves that are written without them (uniform, quasi-uniform
  and Bezier forms). The public schema files name the forms and do not contain the rule. The reader
  follows my understanding of it. 31 such curves occur in the public samples, all in one file,
  and its view looks right.

**D2. Four reference papers are still missing** (Dekkers 2004, Farjana 2018, Van Hook 1986, the
Kurfess slide deck). Saye 2015 was found on 2026-12-04, in a third try. Farjana, Van Hook and the
Kurfess deck are free to read but refuse automated download, so saving them from a browser is all
that is needed. Dekkers is paywalled. **None blocks a decision in Phase 1 or Phase 2.** Dekkers and
Farjana matter for M7. `refs/MISSING.md` has the links and file names.

**D3. Review of libfive and nTop.** Still owed before any external claim of a differentiator on the
CAD side, at the latest before M7, as the brief says.

- 2026-12-10: at your request the README now says where fieldgeom sits next to other systems, with
  a comparison table (`DECISIONS.md`, U35). The review is still owed, and the README says so under
  the table. It should now also cover Fidget and GCL's omega-core. What a quick look at public
  pages found that day, and that the first wording of the table did not have: nTop's platform page
  lists STEP and Parasolid among its exports, besides meshes, so the table does not say that it
  rests on meshes. And the README of omega-core names a "certified spatial and interval evaluator",
  so the table claims no difference from it on that point. What their certificates cover, how an
  implicit body becomes a STEP file in nTop, and whether any of these systems keeps the identity of
  imported CAD faces, was not examined (`REFERENCES.md`, "Other systems").

**D4. The nine sources you named on 2026-12-10. Answered that day ("yes read"): seven are read,
two need your browser.** Fetched from open copies and read: Kensler 2006, Knoll and others 2009,
Mark, McMillan and Bishop 1997, Sharp and Jacobson 2022, Müller and others 2022, Huang and others
2024, Fayolle and Maltsev 2025. The notes are in `refs/READING_LIST.md`, "Added on 2026-12-10,
named by you", and `REFERENCES.md` says for each what is in use, what is planned and where
fieldgeom differs. **Still wanted from you:** Duff 1992 and Roth 1982 could not be fetched by a
program. `refs/MISSING.md` has the links and the file names: opened in your browser and saved
into `docs/refs/`, they are read at the next pass. Roth matters before step #8 gets its spec, Duff
is background only. What the reading changed, in short:

- Kensler's method is not the algebra of ray spans, it is the alternative to it. Plan A of step #8
  therefore has two ways to combine leaves along a ray, and both should be tried.
- Neither Knoll nor Sharp and Jacobson rounds outward, and both say so. Ranges computed their way
  count as bounds here only with the directed rounding of step #3.
- A hit in Knoll's tracer may hold a surface, it is not a proof of one. A narrow gap can be drawn
  closed, which is what the spring case of step #8 tests.
- The occupancy bits of Müller and others are estimates from random samples, and their paper has
  no update of only the boxes that changed. Bits that are cleared only on proof, and that update,
  are the plan's own design in step #8.
- Fayolle and Maltsev use POSITIVE inside, the opposite of ours.
- Mark, McMillan and Bishop name the "rubber sheet" themselves. The wording of X1 now says so.

The pages of Courter and of Gradient Control Laboratories were read on 2026-12-10, and nothing of
theirs was run.
<!-- context:end -->

## Connections
- [[A1 one more real STEP file is wanted, a part with freeform surfaces]] - `references` [EXTRACTED]
- [[A2 which CAD systems and STEP exporters do the customers use]] - `references` [EXTRACTED]
- [[A3 should B-spline edge curves be handled before P5 Recommendation yes]] - `references` [EXTRACTED]
- [[A4 what the user's approved covers]] - `references` [EXTRACTED]
- [[A5 an independent check against Open CASCADE, in tests only Recommendation yes]] - `references` [EXTRACTED]
- [[B1 CUDA Toolkit install, before P3]] - `references` [EXTRACTED]
- [[B2 Node.js with npm install, before P4]] - `references` [EXTRACTED]
- [[B3 Python packages for P2 go into the project's own .venv]] - `references` [EXTRACTED]
- [[B4 pass criteria for P3 to P6 go on without waiting while they stay within the test plan]] - `references` [EXTRACTED]
- [[C1 where does the GPU run for customers Four options workstation, hosted, on-site server, WebGPU]] - `references` [EXTRACTED]
- [[C2 no STEP export in the product; a design leaves only as a mesh, a drawing or a toolpath]] - `references` [EXTRACTED]
- [[C3 the NanoVDB licence is Apache 2.0; nothing is built on it]] - `references` [EXTRACTED]
- [[C4 the Mazak machine control options and sample programs are needed for Q3]] - `references` [EXTRACTED]
- [[C5 matching faces between two exports of the same part]] - `references` [EXTRACTED]
- [[D1 the text of the ISO STEP standards was not obtained; what could not be verified]] - `references` [EXTRACTED]
- [[D2 four reference papers are still missing; none blocks a decision in Phase 1 or 2]] - `references` [EXTRACTED]
- [[D3 the review of libfive and nTop is still owed before M7]] - `references` [EXTRACTED]
- [[Deliberately left open (section 16)]] - `references` [EXTRACTED]
- [[README]] - `references` [EXTRACTED]
- [[REFERENCES_1]] - `references` [EXTRACTED]
- [[ROADMAP]] - `references` [EXTRACTED]
- [[Sources for the format public EXPRESS schemas, a committee draft, the PDM usage guide, NIST and forum files]] - `references` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Community_84