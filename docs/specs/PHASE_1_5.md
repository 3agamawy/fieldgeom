# Phase 1.5: pass marks for steps #8 to #12 and #23 to #27

The steps of Phase 1.5 ([ROADMAP.md](../ROADMAP.md)). The owner gave the go for all ten on
2026-12-11, with the instruction to write the pass marks here before each step is built and to
record what was measured in `reports/PHASE_1_5.md` (`DECISIONS.md`, U51). As for the last order
(U42), this takes the place of confirming each step's marks one by one: the owner reviews them all
at the end of the phase, before Phase 2. The marks of #23 and #24 were a draft in
[STEPS_23_24.md](STEPS_23_24.md). They are taken over here, with the choices made for its five
open questions, each of which is the writer's and can be changed at the review.

Marks are numbered on from 93, the last mark of Phase 1.

Rules for every step:

- The float64 reference on the processor comes first. An answer of the GPU must lie within its
  stated bound of it.
- **All three ways to form the surface stay** (`DECISIONS.md`, U41). Today's triangle path is not
  overwritten, removed, deprecated or cut down: `include/fieldgeom/mesh/surface.h`,
  `src/mesh/surface.cpp`, `fg view`, and the mesh path of `apps/service` and `apps/web`. Plan A and
  Plan B are added beside it, and each can be chosen.
- Measured and planned stay apart in every document. A number is written only when it was
  measured, with its conditions.
- No B-rep modelling kernel, no silent repair of ambiguous topology, none of the approaches of X1
  to X8, and no `LICENSE` file (U39, U45). A11 stays open as it is.
- At the end the whole suite runs with MSVC and with clang-cl, the format check runs, and the page
  is tested and built.

## #8. Three ways to form the surface, side by side

**What is built.** Beside today's triangles (`mesh::extract`):

- **Plan A, direct field (`fieldgeom/view/direct.h`).** A picture for one camera, from the field
  alone, with nothing kept between views. An occupancy grid is made once per model: a cell is
  marked empty only when a range of the field proves that the field stays away from zero over the
  whole cell. A ray skips empty cells and walks through the others in steps that the field proves
  free. For a design of planes, boxes, spheres, cylinders and cones under union, intersection and
  difference, the ray's spans are taken from the equations of the pieces. Every pixel says what it
  is: no hit, a certified hit, or a hit that is not proven (a piece of the ray shorter than the
  tolerance on which zero cannot be excluded).
- **Plan B, surface witnesses (`fieldgeom/view/witness.h`).** A cache of points on the surface in
  the part's own space. Each holds its position, its normal, the 64-bit record, its bound, its
  status and its footprint. The page turns and cuts them without asking the engine. After an edit
  only the cells that the boxes `AABB_old U AABB_new` of the changed pieces touch are filled again.
- **A switch** in `fg::api::Engine`, `fg_service` and the page: triangles, direct field, surface
  points. The same model, camera, cut and tolerance go to whichever is chosen.
- **A bench** (`fg_bench surface-paths`) that runs all three on the same parts, cameras, edits
  and tolerances, on the same GPU, and judges every picture against certified rays
  (`query::ray_cast`).

| Mark | What is measured | Pass |
|---|---|---|
| 94 | Today's path | `surface_golden_test` and every test of the mesh pass unchanged, and the files named above keep their path through `mesh::extract` |
| 95 | Plan A misses no wall | On the test parts and views: pixels where the certified ray hits and Plan A shows no hit, and pixels where the certified ray misses and Plan A shows a certified hit. Both 0 |
| 96 | Plan A's labels | Hits shown as certified whose point is farther from the surface than the stated bound: 0. A hit that is only "zero cannot be excluded" is labelled not proven |
| 97 | Occupancy | A plate 0.01 mm thick inside one coarse cell is never skipped: every ray through it hits. A cell is cleared only by a proof from a range |
| 98 | Plan B's points | Every witness lies on the surface within its stated bound, has the record the reference gives there and the reference's normal. Witnesses labelled certified where the reference says bound-only: 0 |
| 99 | Plan B's coverage | Certified ray hits of the test views that have no witness within one footprint: 0. Measured from the field, not assumed |
| 100 | Refill after an edit | After every step of a hole dragged across the edge of a plate, the cache refilled in the dirty boxes only equals a cache built from nothing for the new design: 0 witnesses differ. The share of cells refilled is reported |
| 101 | Side by side | For the three paths on the same GPU: time from an edit to the picture on the dragged hole, time for a turn of the camera, memory on the GPU, and wrong pixels against certified rays, on the plate and on a spring with freeform faces seen at a grazing angle. Pass: all of it measured and reported with its conditions. No path has to win, and none is removed |
| 102 | Gaps of the spring | Gaps between coils that a path draws closed, and material it draws open, counted against certified rays. Plan A's certified hits: 0 wrong. The rest is reported by label |
| 142 | Where a point's piece ends | Written on 2026-12-11, after the owner saw the points drawn with frayed edges. A witness stands for a flat disc of its footprint, lying in the surface. Where another face begins inside the disc, the witness holds the line at which its own piece ends, up to two lines. On a box and on a plate with a round hole, against the equations: a line is within the tolerance of the true edge where the edge is straight, and within footprint squared over the hole's diameter where it is a circle. A witness farther than its footprint from every edge holds no line, and one with an edge within nine tenths of its footprint holds a line. Pass: 0 lines outside these, 0 lines on a witness far from every edge, 0 lines missing |
| 143 | The points drawn by their pieces | The bench draws each witness as its disc cut at its lines, the nearest one in front, and the page draws it the same way. Counted against certified rays on the pictures of mark 101: pixels drawn where the ray misses, and pixels left open where it hits. Pass: in every picture under 1 in 100 of the pixels that meet the part. Before, with round dots that face the eye: 2,971 in the 12 pictures of the plate |
| 144 | The cut in plan A | A picture can be asked with a cut: a plane, and the side that is taken away. A ray starts where it enters the kept side. If the field proves that it is in the material there, the pixel is labelled as on the cut, at the plane. Against certified rays through the part cut by the same plane, on a design and on an import, in three views each: pixels where the reference hits and plan A shows nothing, pixels where it misses and plan A shows a hit, and pixels on the cut whose place is not on the plane or not in the material. Pass: 0 of each. Without a cut the picture is the same as before, value for value |
| 145 | The cut on the page | With the direct picture on, the cut of the page goes to the engine with the camera, and a moved cut gives a new picture. The line under the picture says how many pixels are on the cut. The browser test presses a cut with the direct picture on and reads that line. Pass: the test passes, with no complaint in the browser's console |

**Open, for the owner:** the targets (how fast an edit must reach the picture, how much memory is
too much). The roadmap leaves them to be set with the owner, so mark 101 measures and does not
judge.

## #9. Scan read-outs by status, and coverage in both directions

**What is built.** The comparison of a scan with a part (`fieldgeom/scan/compare.h`) gives its
headline numbers by status: certified deviations on their own, samples with only a lower bound
counted apart, unknown ones counted apart. A second pass runs from the part to the scan: points
on every face of the part are measured against the scan's triangles, and each face gets the share
of its points that the scan covers within a stated reach. A face with 0% is flagged.

| Mark | What is measured | Pass |
|---|---|---|
| 103 | Statuses kept apart | On the scan of the test box with steps of +0.1 and -0.1 mm: the certified numbers come from certified samples only, the three classes add up to the number of samples, and the steps show as before (mark 47) |
| 104 | A missing boss | A scan of a test part with one boss left out reports every face of that boss at 0%, flagged, and every other face at 99% or more |
| 105 | A blind spot | A scan with a known region cut out reports the faces inside it at 0% and a face half inside it within 2 points of the true share |
| 106 | One answer | The service's numbers are the engine's, and the page shows certified apart from bound-only |

## #10. Curvature and creases

**What is built.** `query::curvature` gives the principal curvatures `k1` and `k2` with their
directions at a point of the surface, on the face that wins there: in closed form for planes,
spheres, cylinders, cones and tori, of a design and of an imported file, and from one local
second-order evaluation of the face for B-spline faces and surfaces of revolution and extrusion.
The sign follows the field: positive where the material bulges out (a ball), negative where it is
hollow (the wall of a hole, a fillet in an inside corner). `query::creases` gives every edge where
the record changes, with the angle between the two faces and whether it is convex, concave or
smooth. Nothing second-order is carried through the tree, on the processor or on the GPU.

| Mark | What is measured | Pass |
|---|---|---|
| 107 | Closed forms | Against the radii of generated test models (sphere, hole, boss, cone at two heights, torus inside and outside, plane): relative error at most 1e-12 |
| 108 | The local evaluation | On B-spline faces that are a cylinder, a sphere and a torus exactly: relative error at most 1e-6. The answer says which method it used, and says so where it has none |
| 109 | Creases | Every concave edge of a sharp test pocket is reported as concave with 90 degrees, within 1e-9. Convex edges are convex. A fillet that meets its wall smoothly is not a crease |
| 110 | No Hessian of the tree | One curvature costs one evaluation of one face, counted in a test. `src/gpu` holds no second derivative |
| 111 | One answer | `fg probe --curvature`, the API and the service agree, and the page shows the two radii under a click |

**Extension to cut surfaces, planned (the owner's word of 2026-12-11, `DECISIONS.md`, U60).
Nothing of it is built: on a cut surface the request is refused by name today.** It is strictly
leaf by leaf, like the rest of the step. It runs with C3, in milestone 3, and no code is written
before its marks are confirmed.

- **Where one pass wins**, one move and one stage of the tool at the point: `k1` and `k2` of the
  swept surface in closed form, with their directions. Along a straight move the surface is
  straight along the move, so one curvature is zero. The other is that of the outline of the
  stage seen along the move: one over the radius in the groove of a ball end, zero under a flat
  end, one over the corner radius on the corner of a bull nose on a level move. Along an arc (C3)
  a ball end sweeps a canal surface, a piece of a torus.
- **Where the record changes**, at a ridge between two passes: `query::creases` gives the
  dihedral angle of the two passes. No curvature is answered on the ridge itself.
- The sign rule is the one above. Nothing of second order is carried through the tree or runs on
  the GPU (X4).

| Draft | What is measured | Pass |
|---|---|---|
| a | One pass, straight moves | In the groove of a ball end, under a flat end and on the corner of a bull nose, on level and slanted moves: `k1` and `k2` against the values the tool and the move give, relative error at most 1e-9. The answer names the move and the stage |
| b | One pass, arcs | On the surface a ball end leaves along an arc of C3: the two curvatures of the torus, relative error at most 1e-9 |
| c | Ridges | On the cusp case of C1: every ridge between two passes is reported as a crease with its two records, and its angle is the closed form for the ball and the stepover within 1e-6 degrees |
| d | Never across a ridge | At points on a ridge the query gives the crease and no curvature. Curvatures answered there: 0 |
| e | No Hessian of the tree | One curvature costs one evaluation of one pass, counted in a test. `src/gpu` holds no second derivative |

These marks get their numbers when the step starts, and they are the owner's to change.

## #11. Relations between bodies, and DFM queries

**What is built** (`fieldgeom/dfm/`), all on the queries of Phase 1:

- **Clearance and interference** of a part against its fixture, as an interval that contains the
  true least distance, with the two points it is reached at. Bodies that cut each other are
  reported with a point that is certainly inside both. Bodies that touch get a bound, never a
  certified zero.
- **Wall thickness** at a point of the surface: the way through the material along the inward
  normal to the opposite face, with its bound and that face's record. Walls under a stated
  thickness are listed.
- **Internal corners against an endmill.** Every concave crease and every hollow round face with
  its radius (0 for a sharp one), judged against a given tool radius and the direction of the
  tool.
- **Reach of a setup.** For points of every face: whether rays in a cone around the setup's
  direction leave the part and the fixture freely. Faces a setup cannot reach, undercuts
  included, are listed.

| Mark | What is measured | Pass |
|---|---|---|
| 112 | Clearance | Test bodies with a known gap (plate and block, two spheres, a turned pair): the interval contains the gap and is no wider than the tolerance asked |
| 113 | Interference and touching | Bodies that overlap are reported as cutting each other, with a point inside both. Bodies with gap 0 get a bound and the word for it, never a certified number |
| 114 | Wall thickness | A test box with a 2 mm wall and a 1.5 mm floor: the answers are 2 and 1.5 within their bounds, and the two are listed under a threshold of 2.5 mm |
| 115 | Corners | A pocket with 3 mm corner fillets: a tool of radius 2.5 fits everywhere, one of radius 4 is refused at exactly the four corners, each with its radius. A sharp corner along the tool is refused for every tool. A sharp floor edge is not |
| 116 | Reach | A test part with an undercut: from above its undercut faces are at 0% and its top faces at 100%. From the side the side hole is reached. The rays are counted |
| 117 | One answer | `fg dfm`, the API and the service agree, and every number has its status |

## #12. Sharp edges in export and utility meshes

**What is built.** `mesh::export_mesh` (`fieldgeom/mesh/export.h`), beside the display mesh and
not in place of it. A cell whose crossings carry two records gets its corner on the line where
the two faces meet, and one with three records gets the point where they meet, from the faces'
own tangent planes, refined on the faces. No threshold on normals decides where a crease is.
`fg mesh` writes the result as STL.

| Mark | What is measured | Pass |
|---|---|---|
| 118 | Corners on the edges | On a box, a plate with a hole and a part with a crease of 5 degrees: corners of cells with two records lie on the true edge within 1e-9 mm between planes and within 1e-6 mm between a plane and a cylinder. Cells with three records: on the corner within 1e-9 mm |
| 119 | No threshold | A tight fillet (one record) gets no crease. A crease of 5 degrees between two records stays sharp |
| 120 | The file | The STL that `fg mesh` writes reads back with the same triangles, each triangle knows its record, and the test parts have no open edge |
| 121 | Today's path | As mark 94 |

## #23. Round features recognised on an imported part

**What is built.** `feature::recognise` in the engine's feature layer. From the faces of an
imported solid it gives holes (through, or blind with a flat floor), countersinks and conical
seats, and tells them from bosses, pins and spigots by the side the material is on: read from the
orientation of the face in the file and checked against the sign of the field on both sides. A
round surface in several faces is put together by axis and radius first. Each feature has a
state, `recognized`, `ambiguous` or `unsupported`, and a reason. `fg features`, the API, Python
and the service give the same list.

**Choices for the open questions** (the writer's):

- *The truth for the counts.* Test parts that `tools/gen_step_fixtures.py` generates, whose
  features are known because the script made them. On the public files there is no such list, so
  there the counts by state are reported, and every `recognized` hole is checked a second way: by
  the ray count of the test oracle, which does not use the recogniser.
- *The values.* On the generated parts: every clean feature found, and nothing found that is not
  there.

| Mark | What is measured | Pass |
|---|---|---|
| 122 | Accuracy | On the generated parts: recall and precision of `recognized` features, both 100% |
| 123 | False positives | Bosses, pins, spigots and pieces of split faces reported as a `recognized` hole: 0 on the generated parts. On the public files of NIST, STEPcode, SolidCraft and BenchCAD that are on this computer: `recognized` holes that fail the second check: 0, with the number of files and features |
| 124 | The states | Cross-holes, a blind hole with a stepped or conical floor, a wall that does not go all the way round, and a bore next to a rim and a ring of holes: each is `ambiguous` or `unsupported` with its reason, none `recognized` |
| 125 | One answer | The lists from `fg features`, the API, Python and the service for the same file are equal |

## #24. Edits of a recognised feature as field operations, with undo

**What is built.** Resize, move and remove of a `recognized` feature, each one entry of the
history of P2. The imported solid stays one leaf and is never changed. A removal joins a plug to
it. A new size or place joins a plug and cuts again. The STEP file is never written.

**Choices for the open questions** (the writer's):

- *An edit that reaches a neighbour or an outer boundary* is applied and reported: the feature's
  state is `ambiguous` with the reason, every face it touches is named, and undo takes it back.
  An edit of a feature that is `ambiguous` or `unsupported` before the edit is refused.
- *The record* stays 64 bits (U46). A face that an edit makes is a face of the plug or of the
  cutter: its record names that node, and the feature owns the node.
- *Saving an edited part* as a shape file that names the imported solid is not part of this
  step.

| Mark | What is measured | Pass |
|---|---|---|
| 126 | Distances near edits | Points near an edited feature, against the same part written as a design with the new size: points outside the stated bound, 0 |
| 127 | Labels | Answers labelled `certified` where the distance is only a lower bound: 0 |
| 128 | Provenance | After resize, move and remove: every sampled face that the edit made names its edit, and every untouched face has its record bit for bit |
| 129 | States | The state of every feature after each edit, the cases that reach a neighbour or an outer boundary included, with the faces touched: as expected, every case. An edit of an `ambiguous` or `unsupported` feature: refused, with the reason |
| 130 | Undo | After each edit is undone: the fingerprint of the part and the records of its faces are those before the edit. Redo gives the edit back |

## #25. The engine's controls in the viewer

**What is built.** Requests of `fg_service` and a panel of the page for one open model: the named
parameters with their values and a change of one, the sizes behind a clicked face (built, U48),
every feature with state, reason and remedy, undo and redo, the whole 64-bit record of a face,
the fingerprint with its check, datums and notes. Sweeps over many versions, sweeps of a tool
against part and fixture, and bulk batches of points stay in the command line, Python and jobs.

| Mark | What is measured | Pass |
|---|---|---|
| 131 | The page's numbers | For the same file the service gives what the engine and the command line give: parameters, features with state, reason and remedy, the record of a face, the fingerprint and its check, datums, notes |
| 132 | Undo through the service | After a row of edits, undoing all of them gives the fingerprint the part had before |
| 133 | Kept out | The service has no request for a sweep or a bulk batch, and a test lists its requests |
| 134 | The page | The panel's tests pass and the page builds |

## #26. Warm re-evaluation in place

**What is built.** A change of a parameter or an edit gives the open model its new field in
place: the same model, the same number, the same page. What does not change is kept: imported
solids, the faces of a design that did not move, and what the engine keeps for the GPU.

| Mark | What is measured | Pass |
|---|---|---|
| 135 | The same answers | After a change in place, the answers at random points equal those of the same file read cold with that value: bit for bit on the processor, within the stated bound on the GPU |
| 136 | The time | The time of a change against a cold reload, with where it goes. Measured and reported |
| 137 | In place | The model keeps its number, nothing is read from disk, and the page shows the change without a reload |

## #27. "Dirty, re-check needed"

**What is built.** Every result remembers the state of the model it was made on. After an edit,
an undo or a redo, earlier results are shown as "dirty, re-check needed" until they are run
again. An undo back to the state a result was made on does not clear its mark (U50).

| Mark | What is measured | Pass |
|---|---|---|
| 138 | After an edit | On a test part with a scan overlay, a clearance check and a feature check: all three marked, 0 shown as current |
| 139 | After a new run | The mark of each is gone once it was run again |
| 140 | After an undo | Back on the state a result was made on, the result is still marked. Only a new run clears it |
| 141 | Nothing in silence | A stale result is neither hidden nor run again by itself |

## What was built otherwise than written here

Written on 2026-12-11, after the ten steps were built. The marks above stand as they were written
before each step. Where the build differs from the text above, this list says how, so that the
review sees it. The results are in [reports/PHASE_1_5.md](../reports/PHASE_1_5.md).

- **#8, the bench.** It is a program of its own, `fg_surface_paths` (`bench/surface_paths.cpp`),
  not a mode of `fg_bench`.
- **#8, how a cell is cleared.** Not by a range over the cell. A cell is cleared when the field's
  answer at its middle, with its bound, proves that no surface is in the cell: the distance there
  is larger than half the cell's diagonal. It is a proof of the same kind, and the thin-plate
  test of mark 97 holds it (`DECISIONS.md`, G69).
- **#8, mark 96.** Plan A has a third label besides "certified" and "not proven": "open", where
  the field gives no bound or the steps ran out (G70).
- **#8, mark 99.** A cell where the field could not be pinned down is listed as open by the
  cache. A certified ray hit in such a cell does not count against the mark, and the count of
  them is reported.
- **#8, mark 100 on an imported part.** After an edit of an imported part the refilled points
  hold against the edited field, and the cells are those of a new cache, but the points are not
  the bits of a new cache: the edited field reaches the same faces through another expression.
  The mark names a design, where the bits are equal. The report gives both.
- **#8, mark 100 on the GPU, since the pieces have ends.** A kept witness keeps the ends it was
  given under the design before. The GPU's answers for the same place can differ in their last
  digits from one design to the next, so on the GPU a kept end can differ from that of a new
  cache: in the bench by at most 0.000021 mm at 84 points, in three of seven steps, against the
  0.001 mm the GPU is allowed. The bench reports both counts: points that differ at all, and
  points that differ by more than the allowance. On the processor the bits are equal, as the
  mark says.
- **#8, mark 143.** The bench draws the points both ways, by their pieces and as the round dots
  of before, so that every picture gives both numbers.
- **#8, mark 144.** Five parts and four cameras, not two parts and three views. A fourth count
  was added: pixels where the cut should show and plan A shows the surface behind it.
- **#8, where the piece of a witness on an edge lies.** Not written in the mark: a witness whose
  point lies on an edge takes the face and the normal of one of the two faces, and only when its
  point lies on that face (`DECISIONS.md`, G83). Mark 98 accepts either face for it.
- **#9, what counts as shown.** A point of the part counts as shown only by a triangle of the scan
  whose plane is within 60 degrees of the part's surface there (G72). The marks did not name a
  rule.
- **#10, where the creases are.** In `mesh/export.h` (`mesh::creases`), next to the mesh that
  uses them, not in `query`.
- **#10, where a curvature is answered.** On the surface, or within 0.001 mm of it.
- **#11, the spacing.** A check takes the longest side of the part over 96 as its spacing when
  none is given, and states it in its answer (G74). Reach along rays in a cone is in the code and
  no mark measures it.
- **#23, the kinds.** `hole`, `countersink`, `seat`, `boss`, `cone` and `round_wall`. A
  counterbore is read as a recognized narrow hole and an unsupported wide wall. A drilled hole
  with a conical point is unsupported, hole and point both.
- **#23, mark 124.** No test part exists for a bore next to a rim and a ring of holes.
- **#24, the fingerprint.** The fingerprint of the field graph changes with an edit and comes
  back with an undo (mark 130). The code that `fg fingerprint` gives for an imported part is of
  the part as the file gives it, and the answer says that edits are left out.
