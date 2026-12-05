---
source_file: "docs/specs/P2.md"
type: "document"
community: "Face-Set Leaf and Numerics"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Face-Set_Leaf_and_Numerics
---

# specs/P2.md

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [docs/specs/P2.md](vscode://file/C:/Users/3agamawy/fieldgeom/docs/specs/P2.md) · 173 lines

Recent commits:

- 2026-12-03 · `1d56650` · Update tasks, decisions and open questions for GATE 0
- 2026-12-03 · `22a93d7` · Add the P1 and P2 specs and keep the M1 spec as C1

### Full text

#### P2 specification: B-rep to field, CPU float64 reference

**Status: taken as approved at GATE 0 on 2026-12-03** (`docs/DECISIONS.md`, U15). Nothing here is
implemented yet. The pass criteria are in section 8, each with a plain-language explanation.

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
- [[Repository layout]] - `references` [EXTRACTED]
- [[The error bound of a face-set result rounding + in-trim + file tolerance (2 x tau)]] - `references` [EXTRACTED]
- [[The face-set leaf (section 4) an imported solid is one leaf with the exact distance to its trimmed faces]] - `references` [EXTRACTED]
- [[The face-set leaf is built in ten steps, each with its tests first]] - `references` [EXTRACTED]
- [[U15 GATE 0 passed on 2026-12-03; approved covers ARCHITECTURE and the P1 and P2 pass criteria]] - `references` [EXTRACTED]
- [[What the tests must show before the face set is relied on (section 4.11)]] - `references` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Face-Set_Leaf_and_Numerics