---
source_file: "docs/specs/P2.md"
type: "document"
community: "Community 168"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Community_168
---

# specs/P2.md

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [docs/specs/P2.md](vscode://file/C:/Users/3agamawy/fieldgeom/docs/specs/P2.md) · 349 lines

Recent commits:

- 2026-12-09 · `442bf44c0` · Bound each answer by the gaps of the faces near it (viewer fixes, item 5)
- 2026-12-06 · `7f336c1ba` · docs: step 3 report, decisions and status
- 2026-12-05 · `acdc58497` · docs: part 2d, what it builds and its pass criteria 30 to 35 (U22)
- 2026-12-05 · `3d4ec6f41` · docs: step 2 starts, with fields without STEP and the feature layer
- 2026-12-03 · `1d5665071` · Update tasks, decisions and open questions for GATE 0
- 2026-12-03 · `22a93d703` · Add the P1 and P2 specs and keep the M1 spec as C1

### Full text

#### P2 specification: B-rep to field, CPU float64 reference

**Status: taken as approved at GATE 0 on 2026-12-03** (`docs/DECISIONS.md`, U15). Step 2 was
started on 2026-12-05 (U18). Nothing here is implemented yet. The pass criteria are in section 8,
each with a plain-language explanation. Sections 9 and 10 add to step 2. Their pass criteria were
confirmed on 2026-12-05 (U21).

**Sign convention: NEGATIVE inside (union = min). Units: millimetres.**

##### 1. Goal

Turn the B-rep data that P1 reads into a signed distance field on the CPU, in float64, with a
rigorous error bound, the face and assembly instance behind every value, and an honest status. This
is the reference that the GPU must later match.

What you can do when P2 is done: load a STEP file from Python or C++, ask for the signed distance
at any set of points, and get for each point the value, the error bound, the gradient, the face and
instance it belongs to, and whether the value is certified.

##### 2. What gets built

###### 2.1 Foundation (the part of the old M1 spec that is not about sweeps)

| Module | In P2 |
|---|---|
| core | `Interval` with outward rounding, boxes, status enums, seeded random numbers |
| prim | plane, sphere, box, cylinder, capsule, cone, torus. Each with value, range, gradient, closest point and face number |
| graph | nodes, named parameters, distance-class inference, validation, uniform scale |
| compile | program and tape, the two-function leaf interface |
| eval | CPU reference evaluator: `eval` and `range` on enclosures, the witness check |
| query | probe and closest point |

Two differences from the old M1 list, both deliberate:

- **The witness check moves into P2.** The old plan had it in M2. An assembly is a union, and a
  union can only report "certified" through the witness check, so P2 needs it.
- **The revolved 2D profile moves out.** Only tools need it (C1), or revolution surfaces (P5). It
  is built with whichever comes first.

###### 2.2 The face-set leaf

As designed in `docs/ARCHITECTURE.md` section 4. Built in this order, each step with its tests
first:

1. Closest point on an edge: line segment, circular arc, elliptical arc.
2. Foot points of the five surfaces, including the special positions (axis, centre, apex).
3. The in-trim test, three-valued: inside, outside, or **undecided**. Comparisons are made on
   intervals. When one cannot be decided, the point is within a known, tiny distance of the
   boundary, and that distance is added to the error bound. No decision is ever forced.
4. Distance to one face, then to a solid, by exhaustive search over the faces.
5. Sign from the nearest face, edge or vertex, with the per-edge and per-vertex data prepared at
   import. Features where the rule cannot decide are marked.
6. The fallback and second opinion: crossing parity along rays.
7. The face hierarchy, and `leaf_range`.
8. Bound-only faces.
9. Assemblies: union of placed instances, instance table, witness check across instances.
10. The shell orientation check (sign at a point outside the bounding box).

###### 2.3 Around it

- The engine facade grows from "import" to "import, compile, evaluate", still through jobs.
- **Python bindings** (nanobind): load a file, evaluate batches as NumPy arrays, read diagnostics.
  This needs nanobind, NumPy and pytest in the project's own `.venv`, as `docs/ENVIRONMENT.md`
  already says. Nothing is installed system-wide.
- `fg probe <file> x y z` in the command-line tool.

##### 3. The error bound of a face-set result

Three parts, added together:

| Part | Where it comes from | How it is obtained |
|---|---|---|
| Rounding | float64 arithmetic in the kernels | rigorous: the kernels run on intervals, and the half-width of the result is the bound |
| In-trim | a foot point too close to the face boundary to classify | rigorous: the undecided distance from step 3 above |
| File tolerance | the file's curves do not lie exactly on its surfaces | `2 x tau`, with `tau` the measured tolerance of the solid |

Why `2 x tau` (my own derivation, tested by criterion 15): the boundary term uses the file's edge
curves, which are up to `tau` away from the surface, and two neighbouring faces may disagree by up
to `tau` each about where their common boundary runs.

What the bound is relative to: **the file as stated**, meaning each face is its surface trimmed by
its own edge curves. If a file's curves are wrong in a way that still lies on its surfaces, no
reader can know.

##### 4. References the tests compare against

A test never compares the code with itself. Five independent references are used.

| Reference | What it gives | Independent because |
|---|---|---|
| The Boolean twin: each test model is also a min/max expression of primitives | the **sign** everywhere, exactly. The **distance** wherever the expression's own witness check certifies it | it shares no code with the B-rep path, only the primitives, which have their own tests |
| Closed forms | the distance for the single-primitive models (box, cylinder, sphere, torus) | formulas checked by hand |
| Brute force: dense samples of every face and edge | an upper bound on the distance, within the sample spacing of the truth, and the nearest face | the samples are placed and filtered by separate test code, using the slow method below |
| Slow in-trim: winding number in the surface's parameter domain from finely sampled boundary curves | whether a surface point is inside a face | a different method from the production test |
| Ray parity | the sign | it does not use face normals at all, so it also catches a wrong normal convention in the reader, which the normal-based rule alone would not |

##### 5. Test models

The models of `docs/specs/P1.md` section 4, with their Boolean twins. Added for P2:

- A cylinder lying on a slab, touching it along a line. The contact is a place where two faces
  fold onto each other, so it exercises the fallback.
- The bracket with one face replaced by a B-spline surface entity, to exercise bound-only faces.
- Copies of three models with edge curves moved off their surfaces by a known amount.
- The plate-and-bolts assembly, where bolt heads touch the plate.

Query points are random in a box twice the size of the model, with extra points concentrated near
faces, edges, vertices, axes, centres and the apex. Every random set comes from a printed seed.

##### 6. Not in P2

Spatial cache, bricks, GPU (P3). Display (P4). B-spline evaluation (P5). Sweeps, tools and the cusp
test (C1). The exact-distance escalation for failed witness checks (when a query needs it).
Serialization of projects beyond what the tests need (grows in P4).

##### 7. Decisions inside this spec that you may want to change

| Decision | Alternative | What changes |
|---|---|---|
| Sign from the nearest feature, ray parity as fallback and check | generalized winding number as the primary method | winding numbers tolerate gaps but are slow and approximate. Revisit in P6 if real files need it |
| A face with any unsupported curve or surface is bound-only until P5 | handle B-spline **edge curves** already in P2 or P3 | real parts with cross-holes would become fully exact before P5. I recommend deciding this after P1 reports how common such edges are in your files |
| An inside-out outer shell is read as the bounded solid, with a warning | refuse the solid | see P1, section 6 |
| Touching assembly parts report bound-only at the contact | treat coincident faces specially | the brief decides this stands through Phase 2 |

##### 8. Proposed pass criteria

**What is being decided:** whether these checks are the right definition of "the field of an
imported part is correct and its bounds are honest". **If you say yes,** P2 is built until all pass
and the P2 report shows each with its measured result. **If you say no,** tell me what to change.

Counts and spacings below are proposals. They will be fixed, with measured run times, when the
tests are written, and never reduced below what is stated here without telling you.

Foundation:

| # | Criterion | In plain language | Pass |
|---|---|---|---|
| 1 | Interval operations enclose | the arithmetic that all bounds rest on never loses the true result | every operation checked against exact error-free computations: zero failures |
| 2 | Primitive kernels | each primitive's distance, gradient, closest point and range are right | hand-computed values; gradient against finite differences; closest point on the surface at the stated distance; ranges contain all sampled values: zero failures |
| 3 | Lower bound never violated | no field ever claims a point is farther from the surface than it is | at least 100 random Boolean scenes with at least 200 points each, against brute force: zero violations |
| 4 | Declared classes are true | where a node says "exact", it is, and the classifier never says "exact" where it is not | exact sides within the sampling step of brute force; the known crease case is declared a lower bound: zero failures |
| 5 | Booleans and offsets | union, intersection, difference and complement behave as set operations; invalid offsets are refused | zero failures |
| 6 | Witness check | a result marked "certified" really is the distance | every certified result within its bound of brute force: zero failures. Reported as well: what share of results is certified |

Imported solids:

| # | Criterion | In plain language | Pass |
|---|---|---|---|
| 7 | Sign | inside and outside are never confused | at least 100,000 points per model: the sign equals the Boolean twin's wherever `abs(value) > error_bound`: zero disagreements |
| 8 | Distance against closed forms | for the simple shapes the distance equals the textbook formula | box, cylinder, sphere, torus: difference within the two reported bounds at every point: zero failures |
| 9 | Distance against brute force | the distance is never too large and is as tight as the reference can tell | every model: `abs(value)` at most the brute-force upper bound, and within the sample spacing of it: zero failures |
| 10 | The bound is small | "certified" must mean something | on the test models, which have exact geometry, the largest reported error bound is at most 1 nm. **This figure is a target until measured** |
| 11 | In-trim test | a surface point is assigned to the right side of a face boundary | random points on every face, compared with the slow method outside the undecided band: zero disagreements |
| 12 | Face and instance identity | the face reported is the nearest face | equal to the brute-force nearest face wherever nearest and second nearest differ by more than the sampling margin; occurrence ids correct in the assembly: zero failures |
| 13 | Special positions and features | points on axes, centres, the apex, faces, edges and vertices do not break anything | every promise holds at these points: zero failures |
| 14 | Fallback | where the normal rule cannot decide, the sign is still right | the cylinder-on-slab model: sign equals the Boolean twin's: zero disagreements. On every model, ray parity agrees with the normal rule on random points |
| 15 | File tolerance | a file whose curves are off its surfaces gets a larger bound, and the bound holds | the measured tolerance equals the constructed displacement within rounding, and every result on the perturbed models satisfies its promise against a brute-force reference of the same model: zero failures |
| 16 | Bound-only faces | an unsupported face never produces a confident wrong answer | far from the face: certified and equal to the full model. Near it: status unknown. No certified result differs from the full model beyond its bound |
| 17 | Hierarchy | the search structure changes nothing | value, gradient, patch id and status identical, bit for bit, with the face hierarchy and with exhaustive search |
| 18 | Assemblies | parts are placed correctly and contacts are reported honestly | outside points: certified and equal to brute force. Contact regions: bound-only. Zero certified results outside their bound |

Whole item:

| # | Criterion | In plain language | Pass |
|---|---|---|---|
| 19 | Python equals C++ | the bindings add nothing and lose nothing | the same batch gives bit-identical numbers through both |
| 20 | Determinism | same input, same output | bit-identical across runs, thread counts, and the two compilers |
| 21 | Build | clean on both compilers | MSVC and clang-cl build without warnings and pass every test |
| 22 | Real files | it works on real exporter output | for every file in `samples/`: the sign by the normal rule agrees with ray parity on random points away from bound-only faces, and the share of certified, bound-only and unknown results is reported. **If no real file is available, the report says so in its first line** |

Reported without a gate: evaluation time per point for the bracket and for the assembly, and
memory.

The P2 report will state every measured number and every seed, and list what could not be
verified.

##### 9. Added to step 2 on 2026-12-05 (`docs/DECISIONS.md`, U19)

**Status of this section: agreed on 2026-12-05 (U19). Its pass criteria, in section 10, were
confirmed the same day (U21).**

Step 2 is built in three parts, with a cost line after each:

- **2a.** Sections 1 to 8, slimmed as `docs/COST_PLAN.md` says, with the slice layers of the view.
- **2b. Fields without STEP.** A shape file that `fg probe` and `fg view` accept. It is the graph's
  own canonical JSON (`ARCHITECTURE.md`, "Serialization"), not a second format. A part without STEP
  shows as slices only: a shaded 3D picture needs meshing (P4).
- **2c. The feature layer.** Records over the graph that say what a piece of geometry is. It is
  field-native: a feature points at nodes, or for an imported part at (node, face). No B-rep.

What 2c holds:

- **A catalogue** of standard kinds: holes of all kinds, pockets, slots, steps, bosses, ribs,
  webs, domes, chamfers, fillets and blends, linear and circular patterns, mirror, shells, drafts,
  turned shoulders and grooves, threads, engraving and embossing, dogbone corner reliefs.
- **Declaring, not designing.** A feature is declared on nodes or faces that exist. Commands that
  build a feature, recognising features on imported parts, and the new node kinds that fillets,
  shells, drafts, patterns and threads need are later steps (`COST_PLAN.md`).
- **Datums:** planes, axes, points and coordinate systems as named graph objects.
- **Face names** stored as data (feature, role such as "wall" or "floor", origin, number). A name
  that cannot be found never falls back to the nearest face.
- **A status for every feature after every edit:** ok, changed, broken, not checked, waiting (its
  maker is suppressed) or missing (its maker is deleted). A status other than ok says what failed,
  on which entity and what to do.
- **Relationships** (owns, depends on, adjacent to, pattern of), intent notes, and the regions of a
  model that no feature covers.
- **Features overlap, never just touch:** a through hole passes beyond both faces, a boss sinks
  into its base. How often exactly touching faces still give bound-only results (U6) is measured.
- Tolerances and material are later. They will attach to datums and face names.

##### 10. Pass criteria for the additions

What must be true before the shape file and the feature layer count as working. **Confirmed by you
on 2026-12-05** (U21): they are built until all pass.

| # | Criterion | In plain language | Pass |
|---|---|---|---|
| 23 | Shape file | a saved shape reads back as the same shape | save, load, save gives the same bytes; the loaded graph probes bit-identical to the one built in code; every damaged or unknown input is refused with a message that names the problem |
| 24 | Slices | what the picture shows is what the probe says | every sampled slice value equals the probe at the same point, bit for bit |
| 25 | The hole test | the feature layer survives an edit | a 40 x 30 x 12 block minus a 10 mm through hole declared as a hole feature: on the wall the distance is 0 within its bound and the id leads to the feature; on the axis it is 5. Change the diameter to 20: the wall is at radius 10, feature and face names are unchanged, results far from the hole are bit-identical. Undo gives the first version back, byte for byte |
| 26 | The hole that is too wide | an edit that changes what a feature is gets noticed | a centred 35 mm hole in the 30 mm wide block: the feature reports broken or changed with the reason, never ok |
| 27 | Names and status | a reference is never silently moved to something else | suppress a maker: waiting; delete it: missing; rebuild a plain hole as a counterbored one: "wall" still resolves. Count how every reference was resolved: found by guess is zero |
| 28 | Coverage | every surface leads somewhere | on the test models each face is either in a named feature or listed as unrecognised; none is in neither |
| 29 | Outside check | volumes agree with answers that are not mine | about a dozen reference parts from SolidCraft (MIT OR Apache-2.0, with its notice), built as shape files: volume from 1,000,000 seeded points within four standard errors of their value |

Reported without a gate: how often touching faces gave bound-only results in 25; and, on the local
SolidCraft STEP files, the true box where the box of edges is too small, and inside against outside
on the two cone-band parts of known volume.

##### 11. Part 2d: edges that are B-spline curves, hyperbolas or parabolas

Started on 2026-12-06 at your word. B-spline edge curves were decided as their own step with its
own gate (`DECISIONS.md`, U20). Hyperbola and parabola edges join it by your word of the same day
(`OPEN_QUESTIONS.md`, A8).

**What changes for a user.** Today a face on a plain plane, cylinder, cone, sphere or torus is not
evaluated when one of its edges is a B-spline, a hyperbola or a parabola, and results near it are
"unknown". A hole drilled across a cylinder is the usual example. After 2d such a face is evaluated
like any other: a distance with its bound, and a side. Faces on B-spline surfaces and on surfaces
of revolution or extrusion stay as they are until P5.

**What gets built.**

1. The reader takes `HYPERBOLA` and `PARABOLA` as curves of two new kinds. Their edges get a range,
   and they are drawn, measured and reported like lines, circles and ellipses.
2. One form for all three kinds. When a solid is prepared, each such edge is turned once into
   pieces of rational Bezier curves: a B-spline by inserting its knots, an arc of a hyperbola or a
   parabola as one piece of degree 2, which is exact. The conversion runs in interval arithmetic,
   so every piece encloses the curve the file states.
3. Three operations on those pieces, each a certified enclosure: the box of a piece, where it
   passes through a plane (for the in-trim test), and its point nearest to a query point (for the
   distance where the nearest feature is the edge). The last two are roots of a polynomial in
   Bernstein form. They are separated by cutting the piece in halves and closed in on by the
   interval Newton step, as `roots` does for the closed forms. Only add, subtract, multiply,
   divide and square root are used, as in the rest of the kernel, so both compilers give the same
   bits.
4. The face set takes such edges everywhere it takes a line, a circle or an ellipse: the in-trim
   test counts their crossings, the distance uses their nearest point, the ray check keeps its
   margin from them, and boxes come from their control points.
5. The gap of such an edge is measured: how far the curve runs from each of its two surfaces, at 16
   places a piece, and how far its ends are from their vertices. It enters the bound like every
   other gap of a file.

**What the bound will be.** A B-spline edge in a file is its writer's approximation of the curve
where two surfaces meet. Near such an edge the bound is therefore the measured gap between the
curve and its surfaces, which the file's writer chose, and not rounding. Away from the edge the
bound stays what it is for any face. The widest bound of each test model is reported.

**Refused, and said:** a curve with a weight that is not positive, with knots that decrease, with
a degree above 16, or without data. Its faces stay bound-only and a diagnostic names the reason.

**Not in 2d.** B-spline surfaces, surfaces of revolution and of extrusion (P5). Composite curves,
polylines and offset curves as the geometry of an edge. A proof of the gap: it is measured at
sample points, as it is for every other edge today. Anything on the GPU.

##### 12. Pass criteria for part 2d

What must be true before part 2d counts as working. **Confirmed by you on 2026-12-06** (U22): it
is built until all pass.

| # | Criterion | In plain language | Pass |
|---|---|---|---|
| 30 | The curve kernel | the nearest point of such a curve, and where it passes through a plane, are enclosed | random B-spline curves of degree 1 to 11, with and without weights, and random arcs of hyperbolas and parabolas: at 100,000 seeded points the stated distance interval contains the distance found by a slow dense search, every time. With random planes: wherever the kernel says a crossing is certain, a dense sampling shows the sign change there, and the parity of all crossings equals the parity the two ends give. The widest interval is reported |
| 31 | In-trim | a point of a surface is on the right side of such an edge | on test faces of each of the five surfaces, bounded by such edges: the answer agrees with a slow point-in-outline test at 100,000 seeded points. "Cannot tell" is allowed and its share is reported. A confident wrong answer is a failure |
| 32 | Twins | a whole solid gives the same field as the same shape made of primitives | a cylinder with a cross hole (B-spline edges) and a cone cut by two planes (a hyperbola and a parabola edge), each as a STEP fixture and as a shape of our own primitives: at 100,000 seeded points the side is the same wherever the point is farther from the surface than the model's stated bound, and the two distances agree within their bounds wherever both are certified |
| 33 | Real files | more is answered and nothing gets worse | every public file, full tier: the two ways of finding the side disagree at 0 points; every file that is fully certified today still is; no face is left unevaluated only because an edge is of one of these three kinds, except the curves refused with a stated reason. The numbers of exact solids and of certified points before and after are reported |
| 34 | Refusals | what the kernel does not take is said | fixtures with a negative weight, with decreasing knots, with a degree above the limit, and with a curve that has no data: each leaves its faces bound-only with a diagnostic that names the reason, and nothing near them is answered wrongly (criterion 16 again) |
| 35 | Same everywhere | both compilers, bit for bit | the stored digests of the new models are equal on MSVC and clang-cl; the whole suite, the format check and the layering check pass on both |

Reported without a gate: the time of a query near a face with B-spline edges against a plain
face; the widest certified bound on the public folders; and for your two own files only the shares
of slice samples that are certified, bound-only and unknown, before and after.

##### 13. Step 3: finish the view

`fg view` gets its legend, its layout and a speed check, and shape files get a shaded 3D surface:
they have no edges, so until now only their slices could be seen. Started by you on 2026-12-06
(`DECISIONS.md`, U23).

| # | Criterion | In plain language | Pass |
|---|---|---|---|
| 36 | Legend | what a colour means can be read on the page | each of the four slice layers (distance, nearest face, error bound, status) has a legend with units and scale, and the read-out under the pointer says which layer is shown |
| 37 | Layout | nothing covers anything else | at 1280 x 720 and at 1920 x 1080 no two panels overlap, checked by headless screenshots |
| 38 | Speed on the largest file | it stays usable on a big part | the largest of the 1,588 public files: page size, load time and rotation speed are measured first, then the targets are set with you from those numbers |
| 39 | Shaded view for shape files | a shape file can be looked at like a part | `fg view` on a shape file draws a lit 3D surface traced from the field, labelled display-only. Every point of the drawn surface that is probed lies within a stated tolerance of the true surface. It works on the demo block and on the RC chassis |

**How 39 is checked.** A surface has endlessly many points, so "every point" means every point that
is probed: the corners, the middles of the sides and the centre of every triangle while the
surface is built, and 100,000 seeded points spread over the drawn area in the test. The reverse is
tested too: seeded points of the true surface must lie near the drawn one, so that a hole or a rib
cannot be missing.

##### 14. An error bound for each place (plans/VIEWER_FIXES.md, item 5): sizing

**Where the gaps reach an answer today.** The reader measures each solid's largest gap `tau`
(`brep::check`: vertex against the end of an edge's curve, and an edge's curve against the
surfaces of the faces that use it). `FaceSet::build` turns it into `d.slack = 2 tau + rounding`.
That one number then does two different jobs:

- *Decisions*, which shape what is computed: the reference's sign rule (`a = lo - widen > 0`,
  `src/brep/face_set.cpp`), whether a ray passes too close to an edge, the in-trim margin
  (`src/brep/trim.cpp`), and in the bricks which cells may hold the surface, which faces stay in a
  cell's list and where a side is believed (`brick_tree.h`, `brick_kernel.h`, `view.slack`).
- *The stated bound*: the reference widens its interval by it on both ends; the bricks and the GPU
  state `answer.bound + slack` (`src/api/gpu_evaluator.cpp`); the simulator does the same.

**Plan.** Only the second job changes, and with it the one decision of the reference that rests on
the stated band: whether the band holds the surface (then no side is given). Every other decision
keeps the part-wide value, so the bricks, their words and every side they decide stay exactly as
they are (E5 holds by construction, and no brick format changes). The stated bound becomes
`rounding + 2 g(p)`, with `g(p)` the largest gap among the edges and corners of the faces that
could be the nearest at `p`:

- The reader keeps the gap of each edge and each vertex, not only the largest. A face's gap is the
  largest of its edges and its vertices. A face with an edge use the reader could not measure gets
  the part-wide value: nothing is assumed about it that the part-wide value does not assume.
- Which faces could be the nearest: a face G can be the nearest of the solid the file means only if
  its stated distance is within `2 tau` of the nearest one's, so only faces whose box lies within
  `upper + 2 tau + rounding` of `p` count, with `upper` the upper end of the stated distance
  without gaps. The nearest face is always among them, so the bound is never below the gap of its
  own edges. The faces with a gap are kept sorted by gap, largest first; the first one within reach
  gives `g(p)`. After 32 that are out of reach, the next one's gap is taken (an upper bound), so a
  query never looks at more than 32 boxes.
- The same function serves the reference (inside `FaceSet::eval`), the bricks on the processor and
  the GPU (when an answer is turned into a sample). The simulator's scores keep the part-wide value.
- The part-wide value stays as "worst on this part" (`FaceSetInfo::tolerance`, `Bricks::slack`).

**Cost.** No brick format change: about half a day (reader and face set, two answer paths, tests),
plus the viewer's list of the loosest seams. So the item goes on.
<!-- context:end -->

## Connections
- [[Around it the facade grows to import, compile, evaluate; Python bindings; fg probe]] - `references` [EXTRACTED]
- [[C1 status a proposal, not approved and not due until Phase 2; the old M1 spec kept as written]] - `references` [EXTRACTED]
- [[Decisions inside the P2 spec that the user may change sign method, B-spline edge curves, inside-out shells, contacts]] - `references` [EXTRACTED]
- [[Five independent references Boolean twin, closed forms, brute force, slow in-trim, ray parity]] - `references` [EXTRACTED]
- [[Not in P2 spatial cache, GPU, display, B-spline evaluation, sweeps]] - `references` [EXTRACTED]
- [[P2 foundation Interval, primitives, graph, compile, the CPU evaluator with the witness check, probe and closest point]] - `references` [EXTRACTED]
- [[P2 goal turn the B-rep data into a signed distance field on the CPU in float64, with a rigorous error bound, identity and status]] - `references` [EXTRACTED]
- [[P2 pass criteria (22 checks)]] - `references` [EXTRACTED]
- [[P2 test models the P1 models with Boolean twins, a cylinder on a slab, a B-spline-face bracket, perturbed copies, plate and bolts]] - `references` [EXTRACTED]
- [[P2 B-rep to field, CPU float64 reference]] - `references` [EXTRACTED]
- [[ROADMAP]] - `references` [EXTRACTED]
- [[Repository layout]] - `references` [EXTRACTED]
- [[The error bound of a face-set result rounding + in-trim + file tolerance (2 x tau)]] - `references` [EXTRACTED]
- [[The face-set leaf (section 4) an imported solid is one leaf with the exact distance to its trimmed faces]] - `references` [EXTRACTED]
- [[The face-set leaf is built in ten steps, each with its tests first]] - `references` [EXTRACTED]
- [[U15 GATE 0 passed on 2026-12-03; approved covers ARCHITECTURE and the P1 and P2 pass criteria]] - `references` [EXTRACTED]
- [[What the tests must show before the face set is relied on (section 4.11)]] - `references` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Community_168