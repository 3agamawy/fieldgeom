---
source_file: "docs/reports/PHASE_1_5.md"
type: "document"
community: "Community 84"
location: "L1"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Community_84
---

# reports/PHASE_1_5.md

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [docs/reports/PHASE_1_5.md](vscode://file/C:/Users/3agamawy/fieldgeom/docs/reports/PHASE_1_5.md) · 384 lines

Recent commits:

- 2026-12-11 · `936a3bb5d` · Documents: the report of the first milestone of Phase 2, the specs of the next two, and the owner's answers
- 2026-12-11 · `7df99710b` · Documents: the report of Phase 1.5, and the steps added to the plan on 2026-12-11

### Full text

#### Phase 1.5, steps #8 to #12 and #23 to #27: results

The marks are in [[specsPHASE_1_5|specs/PHASE_1_5.md]], numbers 94 to 141. Every number
below was measured on the development computer (i7-8700K, GTX 1080), through `tools/gentle.ps1`,
on 2026-12-11. The owner ordered the ten steps in one go that day and has not reviewed the marks
yet (`DECISIONS.md`, U51): each "pass" below is against a mark the writer set.

Everything in this report is **Implemented & Measured**. What is still planned for a step is under
that step in [[ROADMAP|ROADMAP.md]], and what is open is at the end of this page.

##### #8. Three ways to form the surface, side by side

**Implemented & Measured.** The engine has three requests for a picture, and a client picks one
for each (`api::SurfacePath`):

- **the triangles**, `Engine::surface`: today's path, unchanged;
- **plan A, the direct view**, `Engine::view_direct` (`view/direct.h`): one picture for one camera,
  a ray a pixel, straight from the field. Nothing is kept between views except the list of coarse
  cells that may hold surface;
- **plan B, the kept points**, `Engine::witnesses` (`view/witness.h`): one point on the surface for
  every cell of a grid, with its normal, its 64-bit record, its bound, its status and its
  footprint. After an edit only the cells that touch a dirty box are made again.

The service gives all three (`/surface`, `/direct`, `/witnesses`), and the page has a switch with
three positions: triangles, direct, points.

| # | Mark | Result |
|---|---|---|
| 94 | Today's path | **pass.** Nothing of `src/mesh/surface.cpp` or `mesh/surface.h` changed in this phase. `SurfaceGolden` and every test of the mesh pass unchanged in the whole suite (last section) |
| 95 | Plan A misses no wall | **pass.** Seven parts (two plates with a hole, a block with a pocket, a cone and a pin, a ring, and `box.stp`, `cylinder_seam.stp`, `torus.stp`), four cameras each, one of them in perspective, 4,800 pixels a part: 0 pixels where the reference's ray certainly hits and plan A shows nothing, 0 where it certainly misses and plan A certifies a hit. The designs with closed-form spans were run both ways, with spans and step by step |
| 96 | Plan A's labels | **pass.** 0 certified hits farther from the surface than their stated bound, and 0 that stopped behind the reference's hit. On these parts every hit was certified: 0 not proven, 0 open. With spans the plate cost 1,922 points of the field for 916 hits, step by step 14,506 |
| 97 | Occupancy | **pass.** A plate 0.01 mm thick inside one coarse cell: every ray through it hits, with spans and without |
| 98 | Plan B's points | **pass.** Five parts, 13,096 to 24,056 points each: 0 off their stated bound, 0 with another record than the reference gives there, 0 with another normal, 0 labelled certified where the reference is not |
| 99 | Plan B's coverage | **pass, with one thing to see.** 484 to 788 certified ray hits a part: 0 lie in a cell without a point unless the cache lists that cell as open. On one plate 2 of 575 hits lie in such open cells (56 of 13,320 cells are open: the field could not be pinned down there). The cache says so, and the count is printed |
| 100 | Refill after an edit | **pass.** Seven steps of a hole dragged across the edge of a plate: after each, the refilled cache equals a cache made from nothing, 0 points differ, the ends of the pieces (mark 142) included. 392 to 1,136 of about 12,000 cells were made again (3.3% to 9.5%), with 8,592 to 20,804 points of the field against 128,874 to 143,778 for a new cache. Before the pieces had ends these were 1,360 to 4,068 against about 40,000: finding the ends asks the field more |
| 101 | Side by side | **measured, see below.** No path has to win and none is removed |
| 102 | Gaps of the spring | **see below** |
| 142 | Where a point's piece ends | **pass.** Written and built on 2026-12-11, after the owner saw frayed edges (U52, G83). A box of 40 x 30 x 20 and the plate with its hole of 10 mm, with points 1 mm and 0.37 mm apart, against the equations. Lines held: 1,472 on 10,416 witnesses and 3,904 on 64,160 (box), 2,008 on 11,992 and 5,316 on 87,212 (plate). In all four: **0 lines outside** the tolerance of an edge, **0 lines on a witness far from every edge, 0 missing**. The farthest a line was from a straight edge: 1.7e-9 mm. From touching the hole: 1.8e-15 mm |
| 143 | The points drawn by their pieces | **pass on the plate, not on the spring, see below.** Plate, 12 pictures: 22 wrong pixels, at most 3 in a picture where 1,624 to 5,476 meet the part, against 2,971 with round dots. Spring, 3 pictures: 188 to 265 gaps drawn closed where 792 to 1,066 pixels meet the part, against 457 to 565 with round dots. That is about a quarter, where the mark asks for under 1 in 100 |
| 144 | The cut in plan A | **pass** (G84). Three designs (plate, block, ring) and two imports (`box.stp`, `torus.stp`), each with two cuts through its middle from four cameras, 9,600 pixels a part, against certified rays through the part cut by the same plane. Certified on the surface and on the cut: 995 and 82, 1,238 and 305, 831 and 133, 1,311 and 264, 691 and 78. In all five: **0 missed, 0 made up, 0 wrongly on the cut, 0 cuts not shown**. A cut that takes nothing away gives the picture without a cut, value for value |
| 145 | The cut on the page | **pass.** The browser test, on `milled_part.shape.json` with the direct picture on, presses the cut along x: the page sends the cut with the camera, and the line under the picture reads 313 x 160 pixels, 3,290 on the part, 555 of them on the cut, all proven, 0.24 s (without the cut 5,869 on the part, 0.080 s). The cut switched off gives the picture without it. Every step worked, with no complaint in the browser's console. One fault of the drawing was seen in the test's picture and fixed: the field drawn on the cut showed through the cut's pixels in a pattern of squares, because a pixel of the direct picture is coarser than one of the screen. A pixel on the cut now gets the depth of the cut under each pixel of the screen |

**Mark 100 on an imported part.** The mark names a design. An edit of an imported part was
measured too (`plate_features.stp`, one hole resized from radius 3 to 4.5, points 1 mm apart): 2
dirty boxes, 1,136 of 20,988 cells made again (5.4%), 18,685 points of the field against 305,555
for a new cache. Both figures are about 3.6 times those of before the pieces (5,285 and 85,399),
which is the price of finding the ends. The cells are those of a new cache. Of the 20,892 points,
0 are off their bound against the edited field, 0 are certified too much, and 0 have another
record or another normal than the edited field gives there, counting 808 points that lie on an
edge and took the face of one of its two sides (`DECISIONS.md`, G83). They are not the bits of a
new cache: 19,980 points differ from it, by at most 1.3e-12 mm, because the
edited field reaches the same faces through another expression. Found while testing: before the
fix every cell of an edited import was made again (`DECISIONS.md`, G71).

###### Marks 101 and 102: the three paths on the same parts

`fg_surface_paths` (`bench/surface_paths.cpp`) asks one engine, on the GTX 1080, for the same
part, camera and tolerance by each path, and judges every picture pixel by pixel against rays that
the float64 reference follows (`query::ray_cast`). The triangles and the points are drawn into the
same pixels as the page draws them: the nearest triangle under the middle of a pixel, and for a
point its piece: the flat disc of its footprint, lying in the surface, cut at the lines where its
face ends (mark 142). Until later on 2026-12-11 a point was drawn as a round dot that
faces the eye, 1.6 footprints across and at least two pixels wide. The bench still draws those
too, as "round dots", so that the two can be compared. All numbers of this section are from the
runs made after that change.

What a pixel is counted as, where the reference's ray is certain:

- **open**: the ray meets the part and the path shows nothing (material drawn open);
- **closed**: the ray meets nothing and the path shows the part (a gap drawn closed);
- **astray**: the shown point is farther from the surface than the path states;
- **through**: the shown point lies behind the first wall.

A turn of the camera costs the triangles and the points no request to the engine: the page draws
what it holds again. Only the direct view asks for a new picture.

**Conditions.** i7-8700K with 4 threads, GTX 1080, through `tools/gentle.ps1`, on 2026-12-11.
Orthographic pictures of 160 x 120 pixels. The triangles and the direct view are asked for a
tolerance of the part's diagonal over 4,000, the points one pixel apart. The GPU may answer with
an allowance of 0.001 mm.

**The plate: a hole of 10 mm dragged across the edge of a plate of 60 x 40 x 6**, a design, in
seven steps until it has broken out. Tolerance 0.018 mm, points 0.633 mm apart.

| | Triangles | Direct (plan A) | Points (plan B) |
|---|---|---|---|
| First picture | 0.059 s, 2,544 triangles | 0.013 s (cells 0.004 s, rays 0.008 s) | 0.024 s, 15,224 points |
| From an edit to the picture, mean of 7 steps | 0.039 s | 0.013 s | 0.015 s refilled (0.025 s from nothing) |
| A turn of the camera, mean of 4 | no request | 0.009 s | no request |
| Points of the field asked for the first picture | 28,944 | 28,566 | 128,940 |
| What the page holds | 0.07 MB | 0.46 MB a picture | 0.83 MB |
| Wrong pixels in 12 pictures of 19,200 pixels: open | 0 | 0 | 1, in each of two pictures |
| closed | 1, in one picture | 0 | 0. As round dots: 160 to 287 a picture |
| astray | 0 | 0 | 0 |
| through | 0 | 0 | 0 to 2 a picture, 20 in all |

The edit itself took 0.0001 s in the engine. The refill made 400 to 1,612 of about 15,000 cells
again. Memory on the GPU: 0.0 MB of bricks, because a design is answered by its formula.

**The price of the ends.** Before the pieces had ends the points took 0.011 s and 59,792 points of
the field for the first picture, 0.005 s for a refill, and 0.60 MB on the page. With them: 0.024 s
and 128,940 points, 0.015 s, and 0.83 MB.

**The refilled cache against a new one, on the GPU.** In four of the seven steps the two are the
same at every point. In the three steps where the hole has broken through the end of the plate,
84 points differ, each only in where an end of its piece lies, by at most 0.000021 mm. No point
differs by more than the 0.001 mm the GPU is allowed. A kept witness keeps the ends it was given
under the design before, and the GPU's answers for the same place differ in their last digits
from one design to the next. On the processor the two caches are the same at every point (mark
100).

**The spring: a public torsion spring with freeform faces** (BenchCAD,
`t2med_torsion_spring_orig.step`), from the side and at 30 and 12 degrees to its axis. Tolerance
0.012 mm, points 0.413 mm apart.

| | Triangles | Direct (plan A) | Points (plan B) |
|---|---|---|---|
| First picture | 2.490 s, 83,484 triangles | 0.146 s (cells 0.052 s, rays 0.094 s) | 0.140 s, 9,707 points, 0 cells without one |
| A view at a grazing angle | no request | 0.214 s and 0.314 s | no request |
| Points of the field asked for the first picture | 956,064 | 28,887 | 50,089 |
| What the page holds | 2.08 MB | 0.46 MB a picture | 0.53 MB |
| Wrong pixels from the side, where 792 pixels meet the part | 0 | 0 | 205 closed. As round dots: 469 |
| at 30 degrees to the axis, 1,066 pixels | 2 open | 0 | 265 closed. As round dots: 565 |
| at 12 degrees to the axis, 924 pixels | 1 through | 0 | 188 closed. As round dots: 457 |

Memory on the GPU: 112.7 MB of bricks, the same for the three paths. The reference needed 111 to
123 s for the 19,200 rays of one picture, and it is certain at every pixel of every picture.

The same spring at 80 x 60 pixels (points 0.826 mm apart): triangles and direct 0 wrong pixels in
the three pictures, points 131, 181 and 145 pixels closed where 202, 268 and 226 meet the part
(as round dots 199, 238 and 195).

**Mark 102, the gaps of the spring.** Plan A's certified hits: **0 wrong** in every picture of
the plate and of the spring, and every hit it showed was certified: 0 not proven, 0 open. The
triangles drew 2 pixels of material open in one picture and showed 1 pixel from behind the first
wall in another. The points, drawn by their pieces, showed nothing astray. On the plate they drew
no gap closed, 1 pixel of material open in each of two pictures, and up to 2 pixels a picture
from behind the first wall. On the spring they drew gaps closed in every picture: 188 to 265
pixels, against 457 to 565 as round dots.

**What the numbers say, without a verdict.**

- **The points are right, and where faces meet at an edge they are now drawn right too.** On the
  plate no piece reaches over an edge or an outline any more. On the spring they still do: the
  wire is about as thin as the points are apart, and a flat piece stands off a surface that
  curves that tightly. The lines of mark 142 end a piece where another face begins. They do not
  bend it. Pieces that bend with the surface are not built.
- **The ends cost the points their lead in time.** They ask the field about twice as much for
  the first picture, and a refill after an edit now takes about as long as the direct picture.
- **The triangles cost the most to make** on the spring: 2.5 s and 956,064 points of the field,
  against 0.14 s and 0.12 s. After that a turn costs them nothing.
- **The direct view is the only one that asks for every turn**: 0.010 s on the plate and about
  0.25 s on the spring at this size. Its time grows with the pixels, and the page shows it up to
  480 rows high.

**Not measured: the coil spring.** The first choice was a public coil spring (BenchCAD,
`t2med_coil_spring_orig.step`). Its triangles were not finished after 24 minutes at 128 x 96
pixels, and not after 11 minutes at 80 x 60, and both runs were stopped. No path was judged on
it. Why it is slow was not looked into.

**What the page does not do yet with the two new paths.** The direct picture follows the cut
since later on 2026-12-11 (marks 144 and 145). It does not follow hidden faces: the page
says so and offers the other two paths for that. This is a stated limit of the page, not of the
engine's requests.

**Still open with the owner:** the targets (how fast an edit must reach the picture, how much
memory is too much). Mark 101 measures and does not judge.

##### #9. Scan read-outs by status, and coverage in both directions

**Implemented & Measured** (`scan/compare.h`, `api/checks.h`, the service's `/deviation`, the page's
map card).

| # | Mark | Result |
|---|---|---|
| 103 | Statuses kept apart | **pass.** The certified numbers come from certified samples only, and the three classes add up to the number of samples. The steps of +0.1 and -0.1 mm show as before |
| 104 | A missing boss | **pass.** A scan of a test part with one boss left out: 12,624 points on 8 faces, the 2 faces of the boss at 0% and flagged, every other face at 99% or more |
| 105 | A blind spot | **pass.** Faces inside a region cut out of the scan are at 0%, and a face half inside it is within 2 points of the true share |
| 106 | One answer | **pass.** Through the service, a scan of the box with a step of 0.1 mm: 35,866 samples, 35,866 certified, 0 bound only, 0 unknown; coverage 19,241 of 24,915 points, 2 of 6 faces not seen. The numbers are the engine's own, compared one by one. The page prints certified apart from bound-only and lists the faces not seen (its unit tests) |

**Two things found while testing, both fixed** (`DECISIONS.md`, G72). A face the scan never saw
counted as shown along its edges, where the scan's neighbouring faces are near: a point of the
part now counts as shown only by a triangle whose plane is within 60 degrees of the part's surface
there. And the service asked for coverage at the picture's spacing, 329,469 points on the small
box, which took 40 s: it now asks at the spacing the scan itself was refined to.

##### #10. Curvature and creases

**Implemented & Measured** (`query/curvature.h`, `brep/curvature.h`; creases in `mesh/export.h`).

| # | Mark | Result |
|---|---|---|
| 107 | Closed forms | **pass.** 11 answers against the radii the test shapes were made with (ball, hole, boss, cone at two heights, torus inside and outside, plane): largest relative error 1.9e-16, against a mark of 1e-12 |
| 108 | The local evaluation | **pass.** B-spline faces that are a cylinder, a sphere and a torus exactly: largest relative error 1.2e-8, against a mark of 1e-6. Every answer names its method. On the faces of imported test files, 217 answers (210 closed form, 7 second derivatives), 0 refused, and the largest difference from the field's own gradient is 4.1e-9 |
| 109 | Creases | **pass.** Every concave edge of a sharp test pocket is concave at 90 degrees within 1e-9, convex edges are convex, and a fillet that meets its wall smoothly is no crease |
| 110 | No Hessian of the tree | **pass.** One curvature costs one evaluation of one face, counted in a test. The build's layering check now refuses anything of second order in the GPU's code and a curvature header outside `query`, `mesh`, `dfm` and `api` |
| 111 | One answer | **pass.** `fg probe --curvature` gives the API's bits for `k1` and `k2`. The service gives the engine's own text: on the wall of a hole of radius 3, 0 and 0.333333 per mm, closed form. The page shows the two radii under a click |

##### #11. Relations between bodies, and DFM queries

**Implemented & Measured** (`dfm/dfm.h`, `api/checks.h`, `fg dfm`, the service's `/dfm`, the page's
panel "Checks for making it"). This is geometry only: no path of a tool and no force.

| # | Mark | Result |
|---|---|---|
| 112 | Clearance | **pass.** Plate and block: gap 0.75 mm, answer [0.700608, 0.75]. Two spheres: gap 2, answer [1.999, 2]. A turned pair: gap 9, answer [8.98, 9]. Each interval contains the gap and is no wider than the tolerance asked. Points of the field asked: 695,442, 404,242 and 2,951,186 |
| 113 | Interference and touching | **pass.** Bodies that overlap are reported as cutting each other, with a point inside both. Bodies with gap 0 get a bound and the word "touching", never a certified number |
| 114 | Wall thickness | **pass.** A tray with a 2 mm wall and a 1.5 mm floor: 2 and 1.5 within their bounds, and both listed under a threshold of 2.5 mm |
| 115 | Corners | **pass.** A pocket with 3 mm corner fillets: a tool of radius 2.5 fits everywhere, one of radius 4 is refused at exactly the four corners, each with its radius. A sharp corner along the tool is refused for every tool, a sharp floor edge is not |
| 116 | Reach | **pass.** A part with an undercut: from above its undercut faces are at 0% and its top faces at 100%, from the side the side hole is reached. 11,264 points, 11,264 lines from above, 497,306 points of the field asked |
| 117 | One answer | **pass.** `fg dfm` prints the API's own text for the four questions on `plate_features.stp` (exit code 2 where something is found, 0 where nothing is). The service gives the engine's own text, and every number has its status: walls 5 numbers and 10 faces named, corners 8 and 8, reach 23 and 23, clearance 1 |

**Found while testing, fixed** (`DECISIONS.md`, G74). At the picture's spacing each check looked at
211,551 points of the small test plate, and the four `fg dfm` commands took about seven minutes
together. A check now takes the longest side over 96 as its spacing when none is given, and every
answer states its spacing: what is smaller than the spacing can be missed.

##### #12. Sharp edges in export and utility meshes

**Implemented & Measured** (`mesh/export.h`, `fg mesh`). It stands beside the display mesh and
replaces nothing of it.

| # | Mark | Result |
|---|---|---|
| 118 | Corners on the edges | **pass.** Box: 180 corners on its edges and 8 on its corners, all exactly there (0 mm). Plate with a hole: 112 corners on the rims, the farthest 1.8e-15 mm off, against marks of 1e-9 mm between planes and 1e-6 mm between a plane and a cylinder. The part with a crease of 5 degrees passes too |
| 119 | No threshold | **pass.** A tight round of one record gets no edge. A crease of 5 degrees between two records stays sharp |
| 120 | The file | **pass.** `fg mesh box.stp`: 47,900 triangles read back, 0 corners differ, 780 corners on an edge of the part, 8 on a corner, 0 open sides. `fg mesh block_with_hole.shape.json`: 50,272 triangles, 968 on an edge, 8 on a corner, 0 open sides. Every triangle has its record |
| 121 | Today's path | **pass.** As mark 94 |

##### #23. Round features recognised on an imported part

**Implemented & Measured** (`feature/recognise.h`; `fg features`, the API, Python
`Scene.round_features()`, the service's `/document`). The page shows the list and recognises
nothing itself.

| # | Mark | Result |
|---|---|---|
| 122 | Accuracy | **pass.** `plate_features.stp`, whose features the generator made: 11 round walls, 8 recognized of the 8 clean ones made, recall and precision 100%, 3 unsupported, 2,926 questions to the field |
| 123 | False positives | **pass on the generated parts:** no boss, pin or half of a split wall is a recognized hole, and every recognized hole and boss passes the second check by rays. **On the public files:** 195 files of NIST, STEPcode, SolidCraft and BenchCAD (at most 100 a folder), all read, 218 solids: 760 round walls recognized, 39 ambiguous, 3,743 unsupported. The 648 recognized holes and 3 recognized bosses were checked a second way, by counting crossings along rays at the middle of the axis: 651 checked, 0 without an answer, **0 wrong**. The other 109 recognized walls are countersinks, seats and cones, which this check does not cover. Precision and recall are not counted there: no true lists exist here. The reasons of the unsupported walls were not counted |
| 124 | The states | **pass for the cases that have a test part.** A hole across a round bar and the bar it crosses, a drilled hole with its conical point, a counterbore, walls that go a quarter of the way round, and a plain round bar: each is `ambiguous` or `unsupported` with its reason, none `recognized`. The hole under a counterbore is recognized. **No test part:** a bore next to a rim and a ring of holes |
| 125 | One answer | **pass.** The service's list is the text of `fg features --json`: 11 round features, 8 recognized, 0 ambiguous, 3 unsupported. Python gives the engine's own list (counts, kinds and the hole at (12, 12) are checked). A design gives an empty list |

**How some shapes are read, for the owner's review.** A counterbore is read as two walls: the
narrow hole is `recognized`, the wide one is `unsupported`, because its floor has a hole in it. A
drilled hole with a conical point is `unsupported`, hole and point both. The kinds are `hole`,
`countersink`, `seat`, `boss`, `cone` and `round_wall`.

##### #24. Edits of a recognised feature as field operations, with undo

**Implemented & Measured** (`feature/edit.h`, `api/document.h`). The imported solid stays one leaf
of the graph, the STEP file is never written, and there is no B-rep kernel: an edit joins a plug on
and takes a cutter away.

| # | Mark | Result |
|---|---|---|
| 126 | Distances near edits | **pass.** 4,000 points near the edited feature, each case against the closed form and against the same part written as a design: 0 outside the stated bound, for the part as imported, a hole resized from 3 to 4.5 and to 2, moved by (3, 2), and removed |
| 127 | Labels | **pass.** 0 answers certified and wrong. Certified answers are within 8.1e-13 mm of the truth. Near a cut the field says "bound only" and means it: 814, 1,438, 920 and 1,250 of the 4,000 points in the four edited cases, 0 as imported |
| 128 | Provenance | **pass.** Every sampled face that an edit made names its edit, and every untouched face keeps its record bit for bit. With the part placed twice in an assembly: 3 placements before the edit, 7 after, the first 3 unchanged; 5,729 points away from the edit, 0 records differ; 145 points near the hole name a face the edit made |
| 129 | States | **pass.** The state of every feature after each edit is as expected, the cases that reach a neighbour or the outside of the part included, with the faces touched. An edit of a feature that is not `recognized` is refused with the reason |
| 130 | Undo | **pass.** Five edits, each undone and redone: the fingerprint of the field graph, the text of the shape and the answers at 600 points are those of the step before, bit for bit. The state number ended at 18 and never came back to an earlier value |

**Found while testing, fixed** (`DECISIONS.md`, G78). With the part placed twice, an edit
renumbered the placements, and faces the edit never touched got other records. The compiler now
keeps the placement numbers of the scene before.

**Stated limits.** The outline edges drawn for an edited import are those of the file. The code
that `fg fingerprint` gives for an imported part is of the part as the file gives it: edits are
not in it, and the answer says so (`edits_left_out`). An edit is not saved: writing an edited part
as a shape file that names the imported solid is not part of this step.

##### #25. The engine's controls in the viewer

**Implemented & Measured** (`apps/service/service.cpp`, `apps/web/src/document.tsx`, `doc.ts`).

| # | Mark | Result |
|---|---|---|
| 131 | The page's numbers | **pass.** For the same file the service gives what the engine and the command line give: parameters, features with state, reason and remedy, the record of a face, the fingerprint with its check, datums and notes |
| 132 | Undo through the service | **pass.** Three edits (resize, move, remove), undone one by one and redone: the answers at 600 points are the same bits at every step back and forward, and the fingerprint request gives its first text again |
| 133 | Kept out | **pass.** A test lists the 26 requests of the service. None is a sweep or a bulk batch |
| 134 | The page | **pass.** `apps/web/test/browser.mjs` drives the built page in Edge against the built service: every step worked, with no error or warning in the browser's console. On `milled_part.shape.json`: a size typed into the page (bore from 20 to 23.5) changes the model in place, the tabs and the model's number stay, the history says "Step 1 of 1", and the earlier click is marked stale. The switch gives the direct picture (313 x 160 pixels, 5,869 on the part, all proven, 0.080 s), the points (247,024 points 0.39 mm apart, all certified, 21,119 of them with a piece that ends at an edge of its face, 0.70 s; before the pieces had ends 0.36 s) and the triangles again. A link can name the way the page starts with, `#surface=triangles`, `#surface=direct` or `#surface=points` at the end of the start link: the test opens the page with two of them, and the key leaves the address while the choice stays. A link that names none starts with the points, since the owner's word of 2026-12-11 (U54), and the test opens the page that way too. Undo gives the size back and the earlier click stays marked. On `plate_features.stp`: 8 recognized, 0 ambiguous, 3 unsupported; the wall check under 4.5 mm finds 5 walls; a hole resized to a diameter of 9 marks the check stale and its feature `changed`; a new run clears the mark, and an undo marks it again. The page's unit tests: 32 of 32. **The look of the page, changed later on 2026-12-11 on the owner's word** (U52, U53), each point checked by the same test: the loosest seams, the fingerprint check and the curvature under a click are not shown (switched off in `SHOWN`, `apps/web/src/doc.ts`; nothing was deleted). The left side reads from the top: what was read, not read, parts and faces, checks for making it, fingerprint, and last the edits, which fold. The readout of a click is three groups that fold: place and distance with the step from the spot before, what is there with its record, and the face in numbers, which starts folded with its first line as the gist. A group that was folded or opened stays so for the next click |

##### #26. Warm re-evaluation in place

**Implemented & Measured** (`api::Document::set`, the service's `/set`).

| # | Mark | Result |
|---|---|---|
| 135 | The same answers | **pass.** On the processor: after a change of two sizes of `milled_part.shape.json` in place, 2,000 points give the bits of the same file read cold with those values, in the engine and through the service. On the GTX 1080: 4,000 of 4,000 points answered by the GPU, all certified by both, 0 outside the stated bound of the reference for the file read cold, 0 on the other side, widest bound 0.00075 mm |
| 136 | The time | **measured.** Through the service the change took 0.0011 s for the request, 0.0006 s of it in the engine. The same file opened cold as a new model: 0.053 s. On the GPU, bringing the changed model there took 0.003 s |
| 137 | In place | **pass.** The model keeps its number and its tab, the list of open models does not grow, nothing is read from disk, and the page shows the change without a reload |

##### #27. "Dirty, re-check needed"

**Implemented & Measured** (the state number of `api::Document`; `made_on` and `stale` on every
job of the service; the marks on the page).

| # | Mark | Result |
|---|---|---|
| 138 | After an edit | **pass.** A scan overlay, a clearance check and a wall check on `plate_features.stp`: after an edit 3 of 3 are marked, 0 shown as current |
| 139 | After a new run | **pass.** After each was run again: 0 of 3 marked |
| 140 | After an undo | **pass.** Back on the state the first results were made on, the earlier 6 of 6 results are still marked (U50) |
| 141 | Nothing in silence | **pass.** A stale result stays listed with its mark, and the service starts no job by itself |

**Found by the browser test, fixed.** When an edit arrived while the triangles of the state
before were still being made, the page asked the service twice to forget the same job, and the
second request was refused. A job is now forgotten once. The shader of the direct picture made
the browser's shader compiler warn about a test for NaN: the depth is now cleaned before it goes
to the GPU. Three old steps of the test named controls by their place in the bar, which the new
switch moved.

##### Both compilers, the format check and Linux

All on 2026-12-11, on the development computer, through `tools/gentle.ps1`, one run at a time,
on the tree as it stands at the end of the phase.

| Run | Result |
|---|---|
| `tools/build.ps1 -Format` (MSVC) | **604 of 604 tests pass.** The format check passes on 253 files |
| `tools/build.ps1 -Preset clang-cl` | **604 of 604 tests pass** |
| The page: `npx tsc --noEmit`, `npm test`, `npm run build` | no type error, 32 of 32 unit tests, built (853 kB) |
| The page in a browser, `apps/web/test/browser.mjs` | every step worked (mark 134) |
| The Python tests | pass with both compilers, as part of the two suites |
| Linux, on GitHub | **not run for this phase** when this report was written, because nothing of it was pushed. What was pushed then, the Linux fix of step #3, passes there: 551 of 551 tests. **Added after the push of 2026-12-11:** the Linux run for this phase ended in success, on `main` and on the work branch (commit 7df99710b). Its count of tests was not read |

The suite grew from 551 tests to 604 in this phase. The first format check refused ten files:
nine of this phase and one header of the Linux fix, which was already pushed. All ten were
spacing only. They were formatted, the header's correction was pushed, and the three runs at the
top of the table were made after that.

##### What waits for the owner

- **The review of the marks, 94 to 141**, and of the three readings of the order (`DECISIONS.md`,
  U51): that Gate 1 is passed, that the marks are written by the writer and reviewed afterwards,
  and that the Linux fix could be pushed.
- **The word to commit and push Phase 1.5.** Nothing of it is committed, and none of it has run on
  Linux. Phase 2 is not started.
- **#8, the targets:** how fast an edit must reach the picture, how much memory is too much, and
  which path the page starts with. All three stay either way (U41).
- **#8, the points on a thin wire** (mark 143, above). On the spring about a quarter as many
  pixels as meet the part are still drawn closed. Pieces that bend with the surface would be the
  next step, and it is not planned.
- **#8, the coil spring** was not measured, and why its triangles take so long was not looked
  into.
- **#8, the direct picture** does not follow hidden faces. It follows the cut (marks 144, 145).
- **#11, reach along rays in a cone** is in the code and no test measures it.
- **#23:** where the true feature lists of the public files come from, and the values for
  precision and recall. On the public files 3,743 of 4,542 round walls are `unsupported`, and
  their reasons were not counted. How a counterbore and a drilled point should be read. A test
  part for a bore next to a rim and a ring of holes.
- **#24:** whether an edit that reaches a neighbour should be refused (it is applied and
  reported). Saving an edited import. The outline edges and the code of an edited import are
  those of the file.
- **From before, still open:** two items of P6 (A11), and whether the engine gets a trigonometry
  of its own so that Linux and Windows give the same bits for every part
  (`OPEN_QUESTIONS.md`, B17).

##### Every file changed or added in this phase

45 files are new and 40 are changed, against the last commit on `main`. Nothing here is committed.

**New:**

- `apps/fg`: `checks.cpp`, `checks_command.h`
- `apps/web`: `src/doc.ts`, `src/document.tsx`, `test/doc.test.ts`
- `bench`: `surface_paths.cpp`
- `docs`: `reports/PHASE_1_5.md`, `specs/PHASE_1_5.md`
- `include`: `fieldgeom/api/checks.h`, `fieldgeom/api/document.h`, `fieldgeom/brep/curvature.h`, `fieldgeom/dfm/dfm.h`, `fieldgeom/feature/edit.h`, `fieldgeom/feature/recognise.h`, `fieldgeom/mesh/export.h`, `fieldgeom/query/curvature.h`, `fieldgeom/scan/compare.h`, `fieldgeom/view/camera.h`, `fieldgeom/view/cells.h`, `fieldgeom/view/direct.h`, `fieldgeom/view/witness.h`
- `src`: `api/checks.cpp`, `api/document.cpp`, `brep/curvature.cpp`, `dfm/dfm.cpp`, `feature/edit.cpp`, `feature/recognise.cpp`, `mesh/export.cpp`, `query/curvature.cpp`, `scan/compare.cpp`, `view/camera.cpp`, `view/cells.cpp`, `view/direct.cpp`, `view/spans.cpp`, `view/spans.h`, `view/witness.cpp`
- `tests`: `curvature_test.cpp`, `data/step/plate_features.stp`, `data/step/reports/plate_features.stp.json`, `dfm_test.cpp`, `edit_test.cpp`, `export_test.cpp`, `recognise_test.cpp`, `scan_test.cpp`, `view_test.cpp`

**Changed:**

- `(top)`: `CLAUDE.md`, `CMakeLists.txt`, `README.md`
- `apps`: `CMakeLists.txt`
- `apps/fg`: `cli.cpp`, `features.cpp`, `features_command.h`, `fingerprint.cpp`, `fingerprint.h`, `probe.cpp`
- `apps/service`: `service.cpp`, `service.h`
- `apps/web`: `src/data.ts`, `src/panels.tsx`, `src/viewport.ts`, `src/workspace.tsx`, `style.css`, `test/browser.mjs`
- `bench`: `CMakeLists.txt`
- `docs`: `ARCHITECTURE.md`, `DECISIONS.md`, `OPEN_QUESTIONS.md`, `ROADMAP.md`, `TASKS.md`, `reports/STEPS_1_TO_7.md`, `specs/STEPS_23_24.md`
- `include`: `fieldgeom/api/engine.h`, `fieldgeom/compile/program.h`
- `python`: `fieldgeom/__init__.py`, `native.cpp`, `test_fieldgeom.py`
- `src`: `api/engine.cpp`, `compile/compile.cpp`
- `tests`: `CMakeLists.txt`, `cli_test.cpp`, `data/step/expected_models.inc`, `real_files_test.cpp`, `service_test.cpp`
- `tools`: `check_layering.cmake`, `gen_step_fixtures.py`
<!-- context:end -->

## Connections
- [[Phase 1.5, steps 8 to 12 and 23 to 27 results]] - `contains` [EXTRACTED]
- [[ROADMAP]] - `references` [EXTRACTED]
- [[STEPS_23_24]] - `references` [EXTRACTED]
- [[specsPHASE_1_5]] - `references` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Community_84