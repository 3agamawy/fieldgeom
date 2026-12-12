---
source_file: "docs/specs/C1.md"
type: "document"
community: "Community 84"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Community_84
---

# specs/C1.md

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [docs/specs/C1.md](vscode://file/C:/Users/3agamawy/fieldgeom/docs/specs/C1.md) · 150 lines

Recent commits:

- 2026-12-11 · `936a3bb5d` · Documents: the report of the first milestone of Phase 2, the specs of the next two, and the owner's answers
- 2026-12-03 · `22a93d703` · Add the P1 and P2 specs and keep the M1 spec as C1

### Full text

#### C1 specification (formerly M1): closed-form cusp test and property tests

**Status: built on 2026-12-11, in the first milestone of Phase 2.** The owner ordered Phase 2 that
day (`DECISIONS.md`, U57). The marks C1 was built to are marks 146 to 152 of
[[specsPHASE_2_M1|PHASE_2_M1.md]], and what was measured is in
[[reportsPHASE_2_M1|reports/PHASE_2_M1.md]]. The marks were written by the writer, and the
owner accepted them as written on 2026-12-11 (`DECISIONS.md`, U59).

**Note added on 2026-12-11, when it was built.** The text below is kept as it was written. What
was built differs from it in these places:

- **The tool** is a stack of round stages in `(r, z)` whose numbers are intervals, each with the
  zone of the tool it is, and not a revolved 2D profile of lines and arcs. That is the owner's
  item 4: a nominal tool now, shaped so that a tool measured on a presetter plugs in later.
- **The pass criteria.** Criteria 1 and 2 are mark 146: the half-width asked is 1 nm. Criterion
  6, the same bits from MSVC and clang-cl, is mark 151. Criteria 3 to 5 were built and are
  measured in P2, without sweeps; their sweep rows are marks 149, 150 and 152. Criterion 7 is the
  rule of every milestone.
- **The 50 nm figure for the float32 path on the GPU** is not part of this milestone. No sweep
  runs on the GPU yet: that comes with C2, and the mark is set there ([[C2|C2.md]]).
- **"Distance class of the stock: EXACT inside, LOWER BOUND outside"** is checked, and step #31
  goes further: an answer in the air is called exact where a point of the surface was found that
  near, and only there (marks 154, 155 and 157).
- **The benchmark** is `c1.cusp` in `fg_bench`, not `m1_cusp`.

**Note added for brief version 2.** This is the M1 specification of the first brief, kept as it was
written. In the current plan it is item C1, the first item of Phase 2, which starts only after you
approve Phase 1. Three things changed around it:

- The parts that are not about sweeps are built earlier, in P2 (`P2.md`): core types, `Interval`,
  the primitives, the graph, distance classes, the CPU evaluator and the property tests without
  sweeps. C1 keeps the tool profile, the linear sweep, the certified height search, the cusp test
  and the two sweep property tests.
- Names in the text below are the old ones. M2 is now C2 (culling for sweeps). M3 is now P3 and
  gate G1. "The architecture, section 3.2" is still section 3.2.
- Its pass criteria, including the 1 nm target, the 50 nm figure for the GPU path and
  bit-identical results between the two compilers, will be explained in plain language and
  confirmed with you before C1 starts, as the brief says.

The original text follows, unchanged. The brief asks that pass criteria be confirmed before an item
starts. The criteria are in the last section.

**Sign convention: NEGATIVE inside (union = min). Units: millimetres.**

##### Goal

Show, on the smallest problem with a known answer, that the core produces a correct surface with a
rigorous error bound, and that the distance classes it declares are true.

##### The cusp test

| Item | Value |
|---|---|
| Stock | cube, 20 mm on a side, occupying [0, 20] on each axis (the brief fixes "a cube", the size is my proposal) |
| Tool | ball-end mill, radius R = 2 mm, as a revolved 2D profile (a quarter circle and a straight flank), axis along +z |
| Moves | 41 parallel linear moves along +x, from x = -4 to x = 24, at y = 8.0, 8.1, ..., 12.0 (spacing s = 0.1 mm = 100 um) |
| Depth | tool tip at z = 19, one millimetre below the top face |
| Model | stock = cube minus the union of the 41 swept tools, exactly as in the architecture |
| Measured | the highest point of the machined surface over the region x in [5, 15], y in [9, 11], minus the tip height 19. The region holds 20 cusps and stays clear of the first and last moves and of the ends of the moves |
| Expected | R - sqrt(R^2 - (s/2)^2) = 0.000625097686779504 mm, that is 0.6251 um (evaluated with 40-digit decimal arithmetic) |

**How it is measured.** Not by sampling. A branch-and-bound search over the region uses the range
function of the stock field: a box is certainly air when its range is entirely positive and
certainly material when entirely negative. The search keeps a certified upper and lower bound on
the highest surface point and splits the boxes that could still contain it until the two bounds are
closer than the requested tolerance. The result is an enclosure `[lo, hi]` that contains the true
height. The reported value is its midpoint and the reported bound is its half-width.

This is stricter than Sullivan 2012, where the height was read off one row of a rendered depth
buffer.

**Also checked on the same model:**

- The highest points lie midway between adjacent moves, within the bound.
- Provenance: at random points on the machined surface, the move index in the patch id is the index
  of the nearest move.
- Distance class of the stock: EXACT inside, LOWER BOUND outside, as section 3.2 of the
  architecture derives.

##### What gets built

| Module | In M1 |
|---|---|
| core | vectors, boxes, rigid transforms, `Interval` with outward rounding, ids, status, seeded RNG |
| prim | plane, sphere, box, cylinder, capsule, cone, torus, 2D profile of lines and arcs, revolve. Each with value, range, gradient, closest point and face number |
| graph | nodes, named parameters, distance-class inference, validation |
| compile | program and tape, without pruning |
| sweep | tool profile, linear motion, `LinearMoveSweep` |
| eval | CPU reference evaluator: `eval` and `range`. Status comes from the distance class |
| query | the certified height search above |
| bench | `m1_cusp` benchmark: enclosure, half-width, time, number of boxes visited |

**One thing is pulled forward from M2:** interval arithmetic and the range function of each
primitive. The brief places "interval bounds" in M2, but M1 must report a rigorous bound and that
needs ranges. M2 keeps what is specific to it: culling, per-region simplification, the spatial
cache, the per-query witness check and the 500,000-move workload.

**Not in M1:** spatial cache, culling, witness check and exact escalation (M2), GPU (M3), general
motion (M4), serialization, mesh, mass properties (M7), Python bindings (proposed for M2, see
`OPEN_QUESTIONS.md`).

##### Property tests

Random scenes are trees of two to eight primitives with random rigid transforms, combined by union,
intersection, difference, complement and valid offsets. Every scene and point set comes from a
seed that the test prints on failure.

**Brute-force reference.** For each scene the surface of every primitive is sampled on a grid of
spacing `h`. A sample is kept only if the composite field changes sign across it (evaluated a small
step `delta` either side along the primitive's normal), which proves a true boundary point lies
within `delta`. For a query point `p`, `d_up(p)` is the smallest distance to a kept sample plus
`delta`. This is a rigorous upper bound on the true distance, and it is within `h + delta` of it.

| Property | Test | Failure means |
|---|---|---|
| Lower bound never violated | for every query point, `abs(value) <= d_up + rounding` | the field overestimates a distance: a bug |
| EXACT is really exact | on sides declared EXACT, also `d_up - abs(value) <= h + delta` | a class is over-claimed |
| The classifier does not over-claim | a wedge (two half-spaces) queried in the region beyond its edge must be declared LOWER BOUND, and the value there must be strictly below the true distance | the class rules are wrong |
| Booleans are set operations | the sign of a union, intersection, difference and complement equals the same operation on the signs of the children, at every query point | a Boolean is wrong |
| De Morgan identities | complement of a union equals the intersection of complements, bit for bit | sign handling is wrong |
| Offsets are validated | growing a shape whose outside is not EXACT is rejected by `validate` | wrong shapes can be built silently |
| Sweep of a ball is a capsule | `LinearMoveSweep` of a sphere agrees with the capsule primitive within the reported bound | the sweep is wrong |
| Sweep against dense time sampling | for the ball-end tool, the swept value agrees with the minimum over finely sampled poses within the sampling step | the minimization is wrong |
| Ranges enclose | for random boxes, values at random points and at the corners lie inside `range` | culling in M2 would be unsound |
| Interval operations enclose | sum, difference, product, quotient and square root enclose the exact result, checked with error-free transformations, not by sampling | every bound is unsound |
| Primitive kernels | value at hand-computed points, gradient against central differences, closest point on the surface at the stated distance | a primitive is wrong |
| Floating-point environment | a multiply-add is not fused and rounding is to nearest | compiler flags are wrong |
| Determinism | the same seed gives bit-identical output across runs and thread counts | hidden state |

Details, sizes and tiers are in `TEST_PLAN.md`.

##### Proposed pass criteria (please confirm or change)

1. **Cusp.** The closed-form height lies inside the reported enclosure, and the half-width is at
   most 50 nm (the brief's criterion).
2. **Tighter target, proposed:** half-width at most **1 nm** for the CPU float64 reference. I
   expect this to be achievable because float64 resolves about 1e-13 mm at this scale and the
   search tolerance is ours to choose, but it is a target until measured. The 50 nm figure would
   then be kept for the FP32 GPU path in M3.
3. **Lower bound.** Zero violations over at least 100 random scenes with at least 200 query points
   each.
4. **Declared classes.** Zero failures of the EXACT and over-claim tests.
5. **Booleans, offsets, sweeps, ranges, intervals, kernels.** Zero failures.
6. **Determinism.** Bit-identical results across runs and thread counts. Proposed in addition:
   bit-identical between MSVC and clang-cl, which holds if the kernels use only correctly rounded
   operations. Say if you would rather not require this.
7. **Both compilers** build without warnings and pass every test.

The M1 report will state every measured number: the enclosure, the half-width, the time, the
number of boxes, the scene and point counts, and the seeds.
<!-- context:end -->

## Connections
- [[C1 proposed pass criteria the enclosure contains the closed form, half-width 50 nm (1 nm target on the CPU), zero violations, determinism]] - `references` [EXTRACTED]
- [[C1 status a proposal, not approved and not due until Phase 2; the old M1 spec kept as written]] - `references` [EXTRACTED]
- [[C1 tests kept from the first plan]] - `references` [EXTRACTED]
- [[C1 cusp test and sweep tests]] - `references` [EXTRACTED]
- [[P2 foundation Interval, primitives, graph, compile, the CPU evaluator with the witness check, probe and closest point]] - `references` [EXTRACTED]
- [[Property tests on random scenes of two to eight primitives]] - `references` [EXTRACTED]
- [[ROADMAP]] - `references` [EXTRACTED]
- [[The cusp test a 20 mm cube, a ball-end mill of R = 2 mm, 41 parallel moves 100 um apart]] - `references` [EXTRACTED]
- [[What C1 builds tool profile, linear motion, LinearMoveSweep, the height search, the m1_cusp benchmark]] - `references` [EXTRACTED]
- [[reportsPHASE_2_M1]] - `references` [EXTRACTED]
- [[specsPHASE_2_M1]] - `references` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Community_84