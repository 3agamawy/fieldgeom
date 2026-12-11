---
source_file: "docs/refs/READING_LIST.md"
type: "document"
community: "Community 84"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Community_84
---

# refs/READING_LIST.md

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [docs/refs/READING_LIST.md](vscode://file/C:/Users/3agamawy/fieldgeom/docs/refs/READING_LIST.md) · 1,636 lines

Recent commits:

- 2026-12-10 · `f8f420666` · docs: one roadmap of phases and steps, new sources in the one list
- 2026-12-10 · `af03dae94` · docs: engineering roadmap of 22 items, where fieldgeom sits, references
- 2026-12-04 · `ade89c4d7` · docs: two references retrieved in a third try; four still missing
- 2026-12-03 · `a80458497` · Record the second reading pass
- 2026-12-03 · `c125a6c1b` · Add reading list and list of missing references

### Full text

#### Reading list

Reference documents for the project (brief section 11). The PDFs live next to this file and are
ignored by git. `sources.tsv` lists where each one came from and `tools/fetch_refs.py` re-downloads
them. Documents that could not be retrieved are in `MISSING.md`.

Everything below is written in my own words. No text or figures are copied from the papers.

**Sign convention warning.** This project uses NEGATIVE inside (union = min). Each entry notes the
paper's own convention where it matters, because several papers use the opposite one.

**Status values.** *Read*: the whole paper was read. *Skimmed*: abstract, introduction, the
sections relevant to us and the results were read. *Not read*: not opened beyond the title page.

"Brief section 4" below means the literature claims listed in `PROJECT_BRIEF.md` section 4. Each
entry says whether the paper confirms or contradicts them.

**Phase names.** The "Phase it matters for" field uses the plan of brief version 2 (P1 to P6, C1 to
C4, gate G1, M4 to M7, Q1 to Q5) and, since 2026-12-10, the steps #1 to #22 that you added to it
(`../ROADMAP.md` holds them all). Notes written during the first pass still use the first brief's
names: M1 is now C1 (its non-sweep foundation moved into P2), M2 is now C2 (culling for imported
faces is in P3), and M3 is now P3 plus gate G1. M4 to M7 are unchanged.

---

##### Second pass (brief version 2, STEP first)

What brief section 11 asked for and what was actually done, in December 2026.

| Paper | Asked | Done in this pass |
|---|---|---|
| Hasegawa 2018 | read | Skimmed: the method, the results and the conclusions |
| Kabaldin 2020 | read | Read in full (five pages) |
| Barbier 2025, Hart 1996 | retry | Both retrieved from open copies and skimmed. Entries updated |
| Dekkers 2004, Saye 2015, Farjana 2018, Van Hook 1986, the Kurfess deck | retry | Retried once, still refused. See `MISSING.md`. None of them blocks a Phase 1 or Phase 2 decision |
| Spainhour 2026 | re-read | Re-read in depth |
| Snyder 1992 | re-read | Re-read: range bounds, mean value forms, the uniqueness test, minimization |
| Shapiro 2007 | re-read | Re-read: trimming and joining, and turning a B-rep into a Boolean expression |
| Zhang 2025 | re-read | Keyword check only. Nothing new |
| Keeter 2020, Pei 2026, Galin 2020, Museth 2021, Sifakis 2026 | re-read | Not re-read. Reviewed through the existing notes and keyword checks |
| Bálint 2019, Ju 2002, Kobbelt 2001 | re-read | Not re-read. The existing notes stand |
| New papers | up to 15 | Nine added, see "Added by Claude, second pass". Four of the nine are not read beyond the abstract |

What the pass changed in the design is summarized in `docs/ARCHITECTURE.md` section 15.

---

##### Priority A

###### Sullivan, Erdim, Perry, Frisken. High Accuracy NC Milling Simulation Using Composite Adaptively Sampled Distance Fields

- **Venue / year:** Computer-Aided Design 44 (2012) 522-536. Also MERL TR2012-025.
- **Link:** https://merl.com/publications/docs/TR2012-025.pdf
- **File:** `Sullivan-2012-CompositeADFMilling.pdf`
- **Status:** Read.
- **Phase it matters for:** Phase 2: C1 (the cusp test), C2 (culling and stock update), C3
  (playback).
- **Sign convention:** POSITIVE inside. Their union is max and their difference is
  min(dA, -dB). Opposite to ours.
- **Summary:** The workpiece is never sampled into a grid. Each octree cell near the surface holds
  a short list of references to the analytic distance fields (the stock primitives and one swept
  volume per tool move) that shape the surface inside that cell, and the surface is evaluated from
  those fields directly with min/max.
- **What it means for our design:**
  - It is the closest prior art to our core idea. Their per-cell reference list is the same thing
    as a per-region simplified expression. Our cache should be understood as that structure with
    guaranteed, not sampled, culling.
  - The swept-volume distance is computed by the inverted trajectory: follow the query point in
    the tool's own frame and take the smallest distance between that curve and the stationary
    tool. The curve is a segment for linear moves, an arc for arc moves, and they approximate it
    for 5-axis moves and minimize numerically. This is the first sweep method we implement (M1 for
    linear moves, M4 for 5-axis).
  - They say plainly that min/max composition is only a true distance on the composite surface
    and approximate elsewhere, and they accept that because they only want the surface. We need
    more (offsets, clearance, probe contact), which is why our nodes track EXACT / LOWER BOUND.
  - Their culling keeps only the fields that contribute to the surface inside a cell and finds
    them by casting a 5 x 5 grid of rays from three cell faces. They state themselves that no
    sampling rate can guarantee this, and they add a consistency check at cell corners as a
    partial repair. Their cell/surface intersection test is also a heuristic. Both are places
    where interval evaluation gives a guarantee they do not have.
  - Cells are subdivided by count: split when a cell references more than a set number of fields
    (they found 4 to work well) and is not yet at maximum depth. We adopt the same rule for the
    cache, with the count as a tunable.
  - Each surface patch is traceable to the tool move that cut it, and they show this as a
    false-colour rendering. This is prior art for manufacturing provenance. Design-side identity
    that survives edits is not addressed.
  - Their reported weakness is rendering cost, which grows with the square of the number of
    fields in a cell. Simulation and rendering both ran on one CPU core. They describe a GPU
    version as hard because of how their editing algorithm works.
- **Brief section 4, verified:**
  - "Cusp accuracy near float precision on a single CPU core": **confirmed.** The test is the
    same one as our M1 (cube, 4 mm ball-end mill, parallel passes 100 um apart, expected cusp
    0.625 um). They report the cusp height correct to about 4 nm and attribute the residual to
    floating-point precision. The run used one core of a 3 GHz Core 2 Quad. Two cautions for our
    spec: the height was read off a row of a rendered depth buffer, so it is a measurement and
    not a certified bound, and the paper does not say whether single or double precision was
    used.
  - "Sampled culling (25 rays) differed from a 625-ray reference by up to 2 um": **confirmed**,
    with one precision. The counts are rays per direction (three directions, so 75 and 1875 rays
    in total). Against the 625-per-direction reference the default gave height differences with
    a mean of 47 nm, a standard deviation of 162 nm and a maximum of 2 um. 361 and 625 rays per
    direction gave identical results.
- **Other numbers worth keeping (as reported):** Noh-mask job with 634,004 cutter locations in
  three programs, simulated in 0.21, 3.8 and 16.9 minutes using 11.1, 15.8 and 47.3 MB, with a
  333 um minimum cell. A 5-axis impeller job of about 650,000 moves took 12 minutes. A sampled ADF
  would need cells under 91 um for 1 um error on a 4 mm sphere and under 24 um to resolve the
  cusp between passes. These are useful yardsticks for the M2 workload of 500,000 cutter
  locations.

###### Keeter. Massively Parallel Rendering of Complex Closed-Form Implicit Surfaces

- **Venue / year:** ACM Transactions on Graphics 39(4), SIGGRAPH 2020.
- **Link:** https://www.mattkeeter.com/research/mpr/keeter_mpr20.pdf
- **File:** `Keeter-2020-MassivelyParallelRendering.pdf`
- **Status:** Read.
- **Phase it matters for:** Phase 1: P3 (GPU hierarchy and per-region simplification). Then Phase 2:
  C2.
- **Sign convention:** Negative inside, union = min. Same as ours.
- **Summary:** A shape written as one arithmetic expression is flattened into an instruction tape
  and run by an interpreter on the GPU. Space is split into tiles, each tile is evaluated once with
  interval arithmetic, tiles proven inside or outside are dropped, and every remaining tile gets
  its own shortened tape before being split again.
- **What it means for our design:**
  - This is the evaluation pattern we adopt: a tape, interval evaluation per region, and a pruned
    tape per region. The pruning rule is simple and sound. At each min or max, if the two argument
    intervals do not overlap, one side can never win inside the region and its whole subtree is
    dropped. This kind of pruning leaves every value in the region unchanged, which is exactly the
    M2 pass criterion (results with culling identical to results without).
  - The hierarchy is deliberately shallow with a large branching factor (64 children per level,
    three levels in 3D) so that all threads in a GPU work group run the same tape. A deep octree
    with a different workload on every branch is what he calls GPU-unfriendly. Our cache interface
    must therefore not assume a binary octree. A wide, shallow grid of bricks fits both this paper
    and the brief's per-brick local frames.
  - It is an interpreter, not generated code. He measures the interpreter at about 19 times slower
    per evaluation than a compiled kernel for the same expression, and still far faster overall
    because the tapes become so short. Compiling a kernel per model took seconds. We follow the
    interpreter route.
  - His tape works at the level of single arithmetic operations. He notes that carrying metadata
    such as bounding boxes through arbitrary arithmetic is an open problem. We need metadata on
    every leaf (distance class, patch identity, closest point), so our tape works at the level of
    whole primitives and sweeps. That keeps identity and exactness attached, and it shortens tapes.
  - Things that are not closed-form expressions are handled in his earlier CPU work as "oracles":
    black boxes that offer point, interval and derivative evaluation. A swept-volume node is
    exactly such an oracle. The paper leaves oracles on the GPU as future work, so there is no
    published recipe for our M3/M4 combination.
  - Interval arithmetic on the GPU uses CUDA's operations with an explicit rounding direction. He
    observes that ordinary rounding gave the same pictures at the same speed. That is acceptable
    for rendering and not for certified bounds, so we keep directed rounding. It is also the
    reason ENVIRONMENT.md prefers CUDA over the portable GPU APIs.
  - Smooth blends cannot be pruned the way min and max can, and his blend-heavy model is the
    slowest by a wide margin. Expect the same for M7 blends.
- **Brief section 4, verified:**
  - "Interval arithmetic over a spatial hierarchy with a simplified expression per region":
    **confirmed.**
  - "Needs only C0 continuity": **confirmed.** The paper says so and presents it as the reason
    warps and blends that are not Lipschitz are allowed.
  - "Does not address distance exactness": **confirmed.** The method only ever uses the sign of
    the expression. Nothing in it depends on, checks or reports whether the value is a distance.
- **Other numbers worth keeping (as reported):** Average tape length fell from 6056 clauses to 356
  per tile and 28 per subtile on the text benchmark. A 961-clause architectural model rendered at
  1024^3 voxels in 22.6 ms on a GTX 1080 Ti. Our card is a GTX 1080, the next model down, so these
  times are an upper limit on what to expect, not a prediction.

###### Schnös, Hartmann, Obst, Glashagen. GPU accelerated voxel-based machining simulation

- **Venue / year:** International Journal of Advanced Manufacturing Technology 115 (2021) 275-289.
  Open access (CC BY 4.0).
- **Link:** https://link.springer.com/article/10.1007/s00170-021-07001-w
- **File:** `Schnoes-2021-GPUVoxelMachiningSimulation.pdf`
- **Status:** Read.
- **Phase it matters for:** Phase 2: C3 and gate G1 (it defines the voxel baseline).
- **Sign convention:** Not applicable. The workpiece is one bit per voxel (material or no material).
- **Summary:** The workpiece is a sparse hierarchy of bit-voxel bricks held entirely on the GPU, the
  tool is a cloud of sample points, and each small step along the toolpath clears the voxels the
  points land in and records which tool points touched material, which then feeds a cutting-force
  model.
- **What it means for our design:**
  - This is the kind of system the M3 voxel/dexel baseline has to stand in for. Its structure is
    a wide tree (8 x 8 x 8 children per node) over bricks of 8^3 to 32^3 voxels with preallocated
    pools, in the style of GVDB. Our baseline should copy that shape so the comparison is fair.
  - Accuracy is set by the grid: 100 um voxels, a toolpath stepped every 70 um, and a tool sampled
    at a spacing no larger than the voxel. Against the CAD model their voxel result had an RMS
    form error of about 45 um and a worst error of about 134 um. The commercial dexel simulator
    they compared with had about 72 um RMS and about 240 um worst case on the same part. Neither
    comes with a bound. The errors are measured afterwards.
  - That is five orders of magnitude coarser than our M1 target. "Equal accuracy" in M3 therefore
    needs a definition before the baseline is built. A voxel grid cannot be pushed to tens of
    nanometres on a real part. A dexel model is different: it is exact along its rays and coarse
    between them, so it can match a cusp height where a ray happens to hit it. The comparison
    must use a whole-surface error measure and state it at more than one accuracy level. This is
    listed in OPEN_QUESTIONS.md.
  - Their engagement output (which points on the tool were in material at each step) is the
    discrete version of our tool-stock engagement query. Their use for it, cutting-force
    prediction, is a concrete consumer to keep in mind when shaping that query's result.
  - The moving tool is sampled at discrete positions. No swept volume is formed, so material
    between samples can be missed if the step is too large. Continuous sweeps avoid that.
- **Brief section 4, verified:**
  - "Schnös et al. 2021 report 18-25x over their own CPU voxel code on roughing": **confirmed, with
    context that matters.** For their roughing part they state a speed-up of about 25 with a
    30 mm tool and about 18 with a 12 mm tool. Those figures compare a data-centre GPU (Tesla
    V100) with a sequential CPU implementation on a desktop Core i7. On the laptop GPU in the same
    table (Quadro P1000) the same job was under 2 times faster than the CPU, and on the smallest
    part both GPUs were slower than the CPU. Across all their parts the V100 figure ranges from
    below 1 to about 26.
  - "GPU voxel machining simulation already exists": **confirmed.** The differentiator cannot be
    the GPU.
- **Note for the kill criterion:** their speed-up depends heavily on which GPU is used. Ours will
  too, and our card (GTX 1080) is far below a V100.

###### Pei. Witnessed Boolean Contracts: Sound Local Distance Guarantees for Approximate Implicit CSG

- **Venue / year:** arXiv 2610.39650 v1, 29 October 2026. Preprint, single author, not peer
  reviewed. The author states that an AI tool helped prepare the manuscript.
- **Link:** https://arxiv.org/abs/2610.39650
- **File:** `Pei-2026-WitnessedBooleanContracts.pdf`
- **Status:** Read.
- **Phase it matters for:** Phase 1: P2 (the witness check and the result status).
- **Sign convention:** Negative inside, union = min. Same as ours.
- **Summary:** The minimum of two signed distance fields has the right sign but under-reports depth
  wherever the nearest point of the winning shape is buried inside the other shape. The paper
  gives a per-query test that proves the nearest point is really on the union's surface, and
  answers Unknown whenever the test cannot be completed.
- **What it means for our design:**
  - It names the mechanism behind our LOWER BOUND class precisely. The value is exact when the
    winning primitive's nearest point (the "witness") is visible on the composite surface and is
    only a lower bound when another operand hides it. That is a test we can run per query, and
    it is what turns a `bound-only` result into a `certified` one.
  - Its "fail closed" rule is the one we adopt for the status field: a check that cannot be
    evaluated is a failed check, never a pass.
  - Its first theorem is a warning for the GPU port. A field can be accurate in value to any
    tolerance and still have a gradient that points almost sideways, so a witness obtained by
    stepping along the gradient cannot be trusted from a value error bound alone. Our leaves
    therefore supply the nearest point directly (closed form for primitives, from the motion
    parameter for sweeps) with its own position error, and do not derive it from a gradient.
  - Its assumptions are too narrow for us as stated, and it says so. It needs the winning shape to
    have a smooth surface with positive reach, which excludes boxes, cylinders and cones, that is,
    most of our primitives and every flat-end tool. It also needs a gradient error bound, because
    it is written for approximate operands.
  - For exact operands the situation is simpler than the paper's general case, and the argument
    needs neither smoothness nor gradients: any nearest point on the winning primitive that lies
    strictly outside every other operand is on the union surface, so the depth equals the field
    value. The same argument carries to intersection and difference by taking complements, and to
    mixed trees by requiring every sibling on the path from the winning leaf to the root to be
    strictly inactive at the witness. This is my own derivation, written out in ARCHITECTURE.md.
    It is not a result of the paper and it must be covered by the M1 and M2 property tests before
    it is relied on.
  - It cites two papers that bear directly on our culling and on our lower-bound tracking
    (Lipschitz pruning of primitive trees, and operations on signed-distance estimates). Both are
    followed up in the "added by Claude" section. For the second, an earlier open-access paper by
    the same authors was read instead of the one cited.
- **Brief section 4, verified:**
  - "Per-query certificates that return Unknown": **confirmed.**
  - "It proves hard union only": **confirmed.** There is a theorem for the union of two operands
    and a corollary for the union of any finite number. Intersection and difference are tested
    numerically and explicitly not claimed as theorems. Trees that mix operators are not claimed.
  - "Single-author 2026 preprint, framed around implicit CAD": **confirmed.**
  - "Treat it as an idea source, not an authority": **agreed**, for the reasons above. Its reported
    experiments (about 91% of narrow-band samples certified, none wrongly) are on smooth shapes
    only and say nothing about sharp-edged parts.

###### Wang, Zhang, Zhang, Zeng, Yu, Xu, Xu, Gao. Implicit Swept Volume SDF: Enabling Continuous Collision-Free Trajectory Generation for Arbitrary Shapes

- **Venue / year:** ACM Transactions on Graphics 43(4), SIGGRAPH 2024. arXiv 2405.00362.
- **Link:** https://arxiv.org/abs/2405.00362
- **File:** `Wang-2024-ImplicitSweptVolumeSDF.pdf`
- **Status:** Read (the swept-volume sections, implementation notes, results and limitations in
  full; the robot trajectory-optimization sections were skimmed, they are not relevant to us).
- **Phase it matters for:** Phase 2: C3 (one pruning idea for the inverted-trajectory sweep). Phase
  3: M4.
- **Sign convention:** Negative inside. Same as ours.
- **Summary:** The usual swept-volume field, the smallest tool distance over the whole motion, is a
  true distance outside the swept volume and under-reports depth inside it. The paper recovers the
  true depth inside by shrinking a ball around the query point until no sample inside the ball
  lies outside the swept volume.
- **What it means for our design:**
  - It confirms the distance class of our sweep node: the inverted-trajectory minimum is EXACT
    outside the swept volume and a LOWER BOUND on depth inside. In the stock model the sweeps are
    subtracted, so "inside the sweep" is the air side of the stock. Material-side distances are
    the exact ones, and air-side distances are lower bounds, which is what collision needs.
  - Their repair for the inside is iterative and sample-based: sample the ball, find the worst
    violation, shrink the radius by it, repeat. It converges in the limit but a finite sample set
    gives no bound, and they report it is far from real time in 3D. For us it is a possible
    fallback when a certified air-side distance is needed, not a core method. The witness test
    from the previous entry is cheaper and gives a certificate at most points: take the nearest
    point on the tool at the minimizing instant, and check that it is not inside the tool at any
    other instant.
  - One idea is worth taking for M4. To find the global minimum over the motion parameter they
    first replace the tool by a bounding sphere, whose distance along the motion has a closed
    form, and use it to discard the time intervals that cannot contain the minimum. Turned into an
    interval bound, this is a rigorous pruning rule for our branch-and-bound over the motion
    parameter. Their own search inside the remaining intervals uses a fixed time resolution and
    gradient descent, which is not guaranteed.
  - Neighbouring query points give good starting values, which they report as a 4 to 5 times
    speed-up. Coherent batches matter for our evaluation API as well.
- **Brief section 4:** No claim in section 4 concerns this paper. The brief lists it in M4 as an
  alternative sweep method to "evaluate or stub". Recommendation: stub it behind the sweep
  interface as an optional exact-interior refinement and do not put it on the critical path.

###### Sellán, Aigerman, Jacobson. Swept Volumes via Spacetime Numerical Continuation

- **Venue / year:** ACM Transactions on Graphics 40(4), SIGGRAPH 2021.
- **Link:** https://www.dgp.toronto.edu/projects/swept-volumes/swept-volumes.pdf (the host refused
  connections on 2026-12-03; the copy read here is the Internet Archive capture of that same
  author-hosted file)
- **File:** `Sellan-2021-SweptVolumesSpacetime.pdf`
- **Status:** Read.
- **Phase it matters for:** Phase 2: C3 (reusing the neighbouring answer). Phase 3: M4.
- **Sign convention:** Negative inside. Same as ours.
- **Summary:** To mesh the surface of a swept volume, the method grows outward from a few seed
  points on that surface across a sparse voxel grid, and carries along the instant at which the
  moving shape was closest, re-optimizing that instant locally at each step so that no global
  search over time is needed.
- **What it means for our design:**
  - It states the distance class of the sweep field directly: the minimum over time of the
    shape's signed distance is exact outside the swept volume and under-reports depth inside.
    This is the same finding as Wang 2024 and it is what our sweep node declares.
  - The valuable idea is coherence of the minimizing instant: it is piecewise continuous over
    space, so a neighbour's value is an excellent starting point. Our sweep evaluation should
    accept a hint for the motion parameter, and the cache should store the minimizing instant
    per brick, both as a warm start and as the source of the "first move that cut this cell"
    record.
  - It is a surface-extraction method, and its output is a mesh at a chosen grid resolution. It
    does not provide a field that can be queried anywhere with a bound, so it cannot be our
    primary sweep evaluator. Its place behind the sweep interface is as a fast way to find which
    bricks a 5-axis sweep touches, if interval culling over the motion turns out to be too slow.
  - It carries no guarantee, and the authors say so: there is no proof of correctness, and a run
    of missed global minima could in principle drop or wrongly keep whole patches. They report
    never having seen it. Anything it produces would need to be checked by our own interval
    tests before it is trusted.
  - Sampling the motion at fixed time steps ("stamping") is their baseline and they show its
    cost: the number of time samples needed grows with the grid resolution, and the work scales
    with volume, not surface. This is the weakness of the Schnös-style voxel simulator and of
    the baseline we will build in M3.
  - They note that R-function sweeps avoid the minimization but distort values away from the
    surface, which rules out offsets. That matters when R-functions are evaluated for blends in
    M7.
  - The authors consider it too slow for interactive use and call GPU parallelization
    non-trivial. Timings are from a laptop CPU.
- **Brief section 4:** No section 4 claim concerns this paper. It is listed in M4 as an alternative
  to "evaluate or stub". Recommendation: stub.

###### Behandish, Nelaturi, de Kleer. Automated Process Planning for Hybrid Manufacturing

- **Venue / year:** Computer-Aided Design, 2018 (SPM 2018 special issue). arXiv 1805.07035.
- **Link:** https://arxiv.org/abs/1805.07035
- **File:** `Behandish-2018-HybridManufacturingPlanning.pdf`
- **Status:** Read (sections 1 to 5 and the results and conclusion in full; the Boolean-algebra
  proofs in sections 6 to 8 were skimmed).
- **Phase it matters for:** Phase 3: M6.
- **Sign convention:** Not applicable. Shapes are point sets and indicator functions.
- **Summary:** Each additive or subtractive capability, in each setup, contributes one
  "primitive": the best shape that capability alone can make. A process plan is a Boolean
  expression over those primitives, and because a finite set of primitives cuts space into a
  finite set of cells, both the manufacturability test and the search for a cheap plan can be
  done symbolically on those cells.
- **What it means for our design:**
  - This is the baseline for M6. Accessibility is a configuration-space question: the set of tool
    placements that do not collide with the part, and the region the cutting portion can reach
    while staying in that set (the maximal removable region). They compute it for all placements
    at once by convolving sampled indicator functions with the FFT.
  - A field kernel answers the same question one placement at a time with a bound: the tool is
    collision-free at a placement when the part's field is positive, with margin, over the tool.
    For M6 the comparison is therefore accuracy and time: the FFT gives every placement at grid
    resolution, the field gives chosen placements with certified clearance.
  - A plan as a Boolean expression of shapes is the same object as our field graph, so plans,
    intermediate workpiece states and removal volumes can all be nodes in one graph. Their plan
    cost is volume removed or deposited, which is our mass-properties query with a bound.
  - Their interchangeability test uses a global tolerance, and partly cut cells are handled by
    splitting. Certified bounds on cell volumes and distances would make that test rigorous.
- **Brief section 4, verified:**
  - "C-space accessibility via FFT convolution": **confirmed.** Minkowski sums and differences are
    computed as level sets of convolutions of indicator functions, evaluated by FFT in
    O(n log n), and the paper notes this is well suited to GPUs. It speaks of samples, and the
    grid is a voxel grid in effect.
  - "A*/IDA* over Boolean plans": **partly confirmed.** This paper names A* best-first search as
    an example of the standard search it uses. It does not mention IDA*. See the Harabin 2022
    entry for whether the later papers do.
  - "Baseline for feature-free planning": **confirmed.** It positions itself against feature
    recognition and builds on the group's earlier machining-only planner.


---

##### Priority B

The brief asks for these to be skimmed. For this section "Skimmed" means: the abstract, the
conclusion and the passages found by searching for the terms that matter to us were read. Where
less than that was read, the entry says so.

###### Swept volumes

###### Wang, Yang, Chen, Xin, Tu, Wang. Swept Volume Computation with Enhanced Geometric Detail Preservation

- **Venue / year:** arXiv 2509.09325, 2025 (typeset for Computer Graphics Forum).
- **Link:** https://arxiv.org/abs/2509.09325
- **File:** `Wang-2025-SweptVolumeDetailPreservation.pdf`
- **Status:** Skimmed.
- **Phase it matters for:** Phase 3: M4.
- **Summary:** Keeps the moving object still and follows each point of space backward along the
  motion, then stores several distance fields in each tetrahedral cell so that the sharp detail
  created where different instants of the motion meet is not rounded off.
- **What it means for our design:** Independent support for making the inverted trajectory the
  first sweep method in M4. Their "several fields per cell" is the same remedy as Sullivan's
  per-cell reference list and our per-region expression. Output is a mesh with no certified
  bound, so it is a comparison point and not something to adopt.
- **Brief section 4:** No claim concerns it.

###### von Dziegielewski, Erbes, Schömer. Conservative Swept Volume Boundary Approximation

- **Venue / year:** ACM Symposium on Solid and Physical Modeling, 2010.
- **Link:** https://www.staff.uni-mainz.de/schoemer/publications/SPM10.pdf
- **File:** `vonDziegielewski-2010-ConservativeSweptVolume.pdf`
- **Status:** Skimmed.
- **Phase it matters for:** Phase 3: M4.
- **Summary:** Renders offset copies of the object's triangles, at every pose of a sampled
  trajectory, into depth buffers. The result is a voxel set guaranteed to contain the swept
  volume, from which a simplified mesh with a one-sided distance bound is extracted.
- **What it means for our design:** It is the "conservative depth-buffer sweep" alternative named
  in M4. A one-sided guarantee is exactly what collision checking needs and no more. It works on
  meshes and reports run times of tens to hundreds of minutes, so the recommendation is to stub
  it behind the sweep interface and not implement it unless a mesh-based tool has to be swept. I
  did not check in the skim how the gap between trajectory samples is covered.
- **Brief section 4:** No claim concerns it.

###### Peternell, Pottmann, Steiner, Zhao. Swept Volumes

- **Venue / year:** Computer-Aided Design and Applications, 2005.
- **Link:** https://webapps.math.uci.edu/~zhao/publication/mypapers/pdf/swept_volume.pdf
- **File:** `Peternell-2005-SweptVolumes.pdf`
- **Status:** Skimmed.
- **Phase it matters for:** Phase 3: M4.
- **Summary:** Finds the boundary of a swept volume from the points of the moving surface whose
  velocity is tangent to the surface at each instant, and marches over a grid to output a mesh, a
  spline surface or a point set. NC verification is named as an application.
- **What it means for our design:** The tangency condition is the stationarity condition of our
  minimum over the motion parameter. It gives a derivative test for the one-dimensional
  minimization inside the sweep node and an independent check on the closest points that node
  reports.
- **Brief section 4:** No claim concerns it.

###### Abdel-Malek, Blackmore, Joy. Swept Volumes: Foundations, Perspectives, and Applications

- **Venue / year:** Review article, 2006 (author-hosted copy).
- **Link:** https://user.engineering.uiowa.edu/~amalek/papers/swept-volume-review.pdf
- **File:** `AbdelMalek-2006-SweptVolumesReview.pdf`
- **Status:** Skimmed (abstract and opening sections only).
- **Phase it matters for:** Phase 3: M4.
- **Summary:** A review that brings the formulations of swept volumes used in solid modelling,
  robotics and NC verification under one vocabulary.
- **What it means for our design:** Vocabulary and history. In the classical formulations the hard
  part is finding and drawing the boundary. A field formulation does not need the boundary at
  all, because membership and distance come from a minimum over the motion.
- **Brief section 4:** No claim concerns it.

###### Intervals and Lipschitz bounds

###### Snyder. Interval Analysis for Computer Graphics

- **Venue / year:** SIGGRAPH 1992.
- **Link:** https://microsoft.com/en-us/research/wp-content/uploads/2017/01/snyder0_siggraph92.pdf
- **File:** `Snyder-1992-IntervalAnalysis.pdf`
- **Status:** Skimmed. Second pass: re-read the parts on range bounds, mean value forms, the
  uniqueness test and constrained minimization.
- **Phase it matters for:** Phase 1: P2 (ranges and the interval evaluator) and P5 (certified
  closest point on B-spline faces). Every later phase uses it.
- **Summary:** Shows that two generic algorithms, constraint solving and constrained global
  minimization, can be driven entirely by functions that return a guaranteed range over a box,
  and that the answers stay correct in floating point.
- **What it means for our design:**
  - The "range over a box" function is the interface every leaf and operator must provide. Leaves
    get hand-written tight ranges where the generic rule is loose.
  - Branch-and-bound minimization over boxes is the template for the certified closest point, for
    the minimum over the motion parameter in general sweeps, and for the certified cusp height
    in M1.
  - The guarantee only holds if every interval operation rounds outward, which we must do
    explicitly on the CPU and plan for on the GPU.
  - Second pass, for P5 (trimmed B-spline faces): its minimization keeps a lower and an upper
    bound on the minimum while it subdivides, and its uniqueness test (an interval Newton step
    that maps a box into itself) proves that a box holds exactly one solution. Together they are
    the plan for certified closest points on spline faces: the result stays LOWER BOUND until the
    two bounds are closer than the tolerance.
  - Mean value forms give tighter ranges than plain interval evaluation on small boxes. That is
    the same idea as the "centre value plus rate times radius" enclosure in the architecture.
- **Brief section 4:** No claim concerns it. It is the basis of the "interval arithmetic, not
  sampled culling" decision in section 2.

###### Galin, Guérin, Paris, Peytavie. Segment Tracing Using Local Lipschitz Bounds

- **Venue / year:** Computer Graphics Forum 39(2) (Eurographics 2020).
- **Link:** https://diglib7.eg.org/bitstream/handle/10.1111/cgf13951/v39i2pp545-554.pdf
  (bot-blocked for me; the file was fetched from an Internet Archive capture of the authors' HAL
  copy, see `sources.tsv`)
- **File:** `Galin-2020-SegmentTracing.pdf`
- **Status:** Skimmed.
- **Phase it matters for:** Phase 1: P2 and P3 (ranges from a bound on the rate of change).
- **Sign convention:** Their fields are not signed distances. Check before reusing any formula.
- **Summary:** Bounds how fast the field can change along a piece of a ray, per primitive and per
  operator, and uses that local bound to take longer safe steps than a single global bound
  allows. Implemented on the GPU.
- **What it means for our design:** A bound on the rate of change over a region is a cheaper
  substitute for full interval evaluation: value at the centre plus or minus the bound times the
  radius. Nodes that are not distance fields (blends, warps) can still take part in culling and
  ray casting if they supply such a bound. The node interface therefore carries an optional
  Lipschitz bound next to the distance class.
- **Brief section 4:** No claim concerns it.

###### Sparse grids for the cache

###### Museth. NanoVDB: A GPU-Friendly and Portable VDB Data Structure for Real-Time Rendering and Simulation

- **Venue / year:** SIGGRAPH 2021 Talks (2 pages).
- **Link:** https://research.nvidia.com/labs/prl/nanovdb/nanovdb2021.pdf
- **File:** `Museth-2021-NanoVDB.pdf`
- **Status:** Read (it is two pages).
- **Phase it matters for:** Phase 1: P3 (candidate for the brick cache). Phase 2: gate G1 (NanoVDB
  against a hash grid).
- **Summary:** A pointer-free copy of the VDB tree laid out in one block of memory, so the same
  bytes can be read from C++, CUDA and shader languages. In this version the tree's shape cannot
  be changed after it is built.
- **What it means for our design:** A candidate container for the brick cache in M3. The 2021
  version alone would not fit, because our stock changes with every move. See the next entry.
  The paper does not state a licence. The brief requires asking before adoption, and I have not
  checked the current licence terms.
- **Brief section 4:** No claim concerns it.

###### Sifakis, Williams, Horvath, Sawhney, Harris, Swartz, Museth. Dynamic GPU Sparse Grids and Voxel-sequential Processing in NanoVDB

- **Venue / year:** ACM Transactions on Graphics 45(6), December 2026. arXiv 2611.08665.
- **Link:** https://arxiv.org/abs/2611.08665
- **File:** `Sifakis-2026-DynamicGPUSparseGridsNanoVDB.pdf`
- **Status:** Skimmed.
- **Phase it matters for:** Phase 1: P3 (candidate for the brick cache). Phase 2: C2 and gate G1.
- **Summary:** Adds operations that change the tree's shape on the GPU (grow, merge, prune,
  change resolution), keeps the tree's shape separate from the data stored per voxel, and adds a
  way to stream over active voxels for stencil computations. Rebuilds of very large grids are
  reported in milliseconds, on hardware far above ours.
- **What it means for our design:**
  - It removes the "static only" objection to NanoVDB for a cache that changes as stock is cut.
  - The split between tree shape and side arrays fits what we store: the tree says which bricks
    exist, and side arrays hold each brick's pruned expression, local frame and bounds. We would
    use it as a sparse index, not as the representation of the field.
  - For M3 the comparison is this index against a plain hash grid, on build time, lookup time and
    memory, on the GTX 1080. Their numbers cannot be transferred to that card.
- **Brief section 4:** No claim concerns it. It bears on the M3 instruction to evaluate NanoVDB
  against a custom hash grid.

###### GPU voxel CAM (Georgia Tech)

###### Kurfess, Silberglied, Lynn, Saleeby, Tucker, Saldana. Multi-Axis Voxel-Based CNC Machining of Centrifugal Compressor Assemblies

- **Venue / year:** Conference paper, 2018 (NSF public access copy; venue not checked).
- **Link:** https://par.nsf.gov//servlets/purl/10064948
- **File:** `Kurfess-2018-VoxelCNCCompressor.pdf`
- **Status:** Skimmed.
- **Phase it matters for:** Phase 2: gate G1 (what the voxel competitor is). Phase 3: M6
  (accessibility maps).
- **Summary:** A case study: an impeller and its housing were planned with a GPU-accelerated
  voxel CAM system and cut on a 5-axis mill-turn machine. Tool orientations were chosen from
  accessibility maps, which mark, over the two orientation angles, where the tool can reach a
  point without collision.
- **What it means for our design:** This is the established competitor for "GPU CAM on a
  non-B-rep model". Its voxels are described as tens of microns on a side, which is the accuracy
  class a voxel baseline lives in. An accessibility map is a set of collision queries over
  orientations, which a field kernel answers with a clearance bound per orientation (M6). The
  paper notes the system cut only with the tip of a ball-end mill at the time. I saw no speed or
  accuracy measurements in the skim.
- **Brief section 4, verified:** "Kurfess/Saldana GPU voxel CAM uses 5-axis accessibility maps":
  **confirmed.**

###### Kurfess et al. Converting Multi-Axis Machine Tools into Subtractive 3D Printers by using Intelligent Discrete Geometry Data Structures

- **Status:** Not read. Not retrieved, see `MISSING.md`.
- **Phase it matters for:** Phase 2: gate G1 (context for the voxel baseline). Blocks no decision.

###### Miers, Tucker, Kurfess, Saldana. Voxel-Based Modeling of Transient Material Removal in Machining

- **Venue / year:** International Journal of Advanced Manufacturing Technology 116 (2021),
  1575-1589 (bibliographic data from a web search; the local file is the NSF public access copy).
- **Link:** https://par.nsf.gov/servlets/purl/10327432
- **File:** `Miers-VoxelTransientMaterialRemoval.pdf`
- **Status:** Skimmed.
- **Phase it matters for:** Phase 2: C3 (engagement) and gate G1.
- **Summary:** Models each cutting tooth sweeping through a voxel workpiece and casts rays from
  the cutting edge to read the instantaneous uncut chip thickness, then predicts cutting forces
  and compares them with measured ones.
- **What it means for our design:** Chip thickness along the cutting edge is a ray cast against
  the stock field, which is a query we already plan, with a bound instead of a voxel-size error.
  They tested voxels of 2.5, 10 and 100 um and found the prediction degrades when the voxel
  approaches the chip thickness, and they state the voxel must be much smaller than the scallop
  height for surface results. That supports comparing against voxels at equal accuracy and not at
  equal resolution. Force modelling itself is out of scope for us.
- **Brief section 4:** Context for "GPU voxel machining simulation already exists". The paper
  motivates voxels by their fit to GPUs. I did not confirm that this implementation ran on one.

###### Feature-free process planning (PARC)

###### Harabin, Behandish. Hybrid Manufacturing Process Planning for Arbitrary Part and Tool Shapes

- **Venue / year:** arXiv 2205.11805, 2022.
- **Link:** https://arxiv.org/abs/2205.11805
- **File:** `Harabin-2022-HybridPlanningArbitraryShapes.pdf`
- **Status:** Skimmed.
- **Phase it matters for:** Phase 3: M6.
- **Summary:** Defines each additive or subtractive action for arbitrary part and tool shapes by
  morphological operations computed as convolutions on voxel grids, allows plans that overshoot
  and then correct, scores plans by deposited and removed volume, and searches the plan space.
- **What it means for our design:** Same role as the 2018 paper: the M6 baseline. Plan cost is a
  volume, which is our mass-properties query. Their voxel edge length is the accuracy limit of
  every volume and every accessibility answer.
- **Brief section 4, verified:** "A*/IDA* over Boolean plans": **confirmed here.** This paper
  names iterative-deepening A* as its search algorithm and lists it as a contribution. The 2018
  paper names only A*. "FFT convolution on voxels": **confirmed**, and described as suitable for
  GPUs.

###### Behandish, Nelaturi, Verma, Allard. Automated Process Planning for Turning: A Feature-Free Approach

- **Venue / year:** arXiv 1905.09434, 2019.
- **Link:** https://arxiv.org/abs/1905.09434
- **File:** `Behandish-2019-TurningFeatureFree.pdf`
- **Status:** Skimmed.
- **Phase it matters for:** Phase 3: M6.
- **Summary:** Extends the feature-free planner from milling to turning. The largest volume a
  turning tool can remove in a given setup is computed by convolution on the axisymmetric cross
  section, and plans are found with standard search (A* and iterative deepening are both named).
- **What it means for our design:** Turning is axisymmetric, so turned stock and turning tools
  are both covered by the revolved-profile node the brief already requires for tools. Nothing
  else changes.
- **Brief section 4:** Supports the PARC claims above.

###### Harabin, Mirzendehdel, Behandish. Deep Neural Implicit Representation of Accessibility for Multi-Axis Manufacturing

- **Venue / year:** arXiv 2409.02115, 2024.
- **Link:** https://arxiv.org/abs/2409.02115
- **File:** `Harabin-2024-NeuralAccessibility.pdf`
- **Status:** Skimmed.
- **Phase it matters for:** Phase 3: M6.
- **Summary:** Trains a neural network to stand in for the collision measure over positions and
  tool orientations, because storing one voxel array per orientation becomes too large.
- **What it means for our design:** It states the weak point of the FFT baseline: time and memory
  grow with the number of orientations times the number of voxels. A field kernel stores nothing
  per orientation and evaluates on demand. A learned field has no error bound, so it is a
  comparison point only.
- **Brief section 4:** Supports the PARC claims above.

###### Constant engagement

###### Jacso, Matyasi, Szalay. The fast constant engagement offsetting method for generating milling tool paths

- **Venue / year:** International Journal of Advanced Manufacturing Technology 103 (2019). Open
  access.
- **Link:** https://link.springer.com/article/10.1007/s00170-019-03834-8
- **File:** `Jacso-2019-FastConstantEngagementOffsetting.pdf`
- **Status:** Skimmed.
- **Phase it matters for:** Phase 3: M5.
- **Summary:** Generates each new pass as a non-equidistant offset of the current workpiece
  contour so that the cutter engagement angle stays constant, using simple plane geometry in
  place of the pixel simulation that earlier general methods needed.
- **What it means for our design:** The 2.5D baseline for M5. It defines the quantity to hold
  constant (the engagement angle) and gives a method to compare against on planar contours.
- **Brief section 4, verified:** "Constant-engagement toolpaths are demonstrated in 2D/2.5D
  only": **confirmed for this paper.** It treats planar contours in 2.5D milling. It mentions a
  3D surface-finishing path built from a vector field by another group as related work, which I
  have not read and which should be checked before M5.

###### Ibaraki, Ikeda, Yamaji, Matsubara, Kakino, Nishida. Constant Engagement Tool Path Generation for Two-dimensional End Milling

- **Venue / year:** Japan-USA Symposium on Flexible Automation, 2004.
- **Link:** https://mecdes.hiroshima-u.ac.jp/~ibaraki.h0523/pubs/papers/jusfa04_ibaraki.pdf
- **File:** `Ibaraki-2004-ConstantEngagement2D.pdf`
- **Status:** Skimmed.
- **Phase it matters for:** Phase 3: M5.
- **Summary:** Two algorithms that modify contour-parallel offset paths so the engagement angle
  stays constant, with cutting tests on hardened steel showing a steadier force and a better
  finished contour.
- **What it means for our design:** The second 2.5D baseline for M5.
- **Brief section 4, verified:** **Confirmed.** The method is planar, and the authors leave the
  extension to ball-end finishing as future work.

###### Field-based toolpath and process planning

###### Dutta, Zhang, Liu, Chen, Wang. Implicit Neural Field-Based Process Planning for Multi-Axis Manufacturing

- **Venue / year:** arXiv 2511.17578 (version 2, April 2026).
- **Link:** https://arxiv.org/abs/2511.17578
- **File:** `Dutta-2025-NeuralFieldProcessPlanning.pdf`
- **Status:** Skimmed (abstract, introduction, the milling formulation and the conclusion, of 76
  pages).
- **Phase it matters for:** Phase 3: M5.
- **Sign convention:** Negative inside for the part's distance field, same as ours.
- **Summary:** Represents manufacturing layers and the toolpaths within them as level sets of
  neural networks and optimizes them together. Collision avoidance is a penalty evaluated at
  sample points on the tool against the part's distance field and the other layers. Shown for
  multi-axis printing and for 5-axis rough milling, with physical tests.
- **What it means for our design:** It is the nearest thing found to volumetric field-based
  subtractive planning, so M5 is less unexplored than the brief assumed. What it does not do is
  what we would add: its collision test is sampled and penalized with no guarantee, its fields
  are trained networks with no error bound, and it does not control engagement or report
  machined-surface accuracy. Layers as level sets of a field, and paths as level sets within a
  layer, is the formulation "curve tracing as field intersection" in M5 should start from.
- **Brief section 4, contradicted in part:** "Volumetric field-based subtractive toolpaths are not
  established" should be narrowed. Field-based 5-axis roughing layers have been demonstrated
  here. Engagement-controlled volumetric paths with guaranteed clearance have not been found.

###### Qu, Huang, Guo, Sun, Lyu, Dai, Yam, Fang. INF-3DP: Implicit Neural Fields for Collision-Free Multi-Axis 3D Printing

- **Venue / year:** ACM Transactions on Graphics 44(6), 2025. arXiv 2509.05345.
- **Link:** https://arxiv.org/abs/2509.05345
- **File:** `Qu-2025-INF3DP.pdf`
- **Status:** Skimmed.
- **Phase it matters for:** Phase 3: M5 and M6.
- **Summary:** Uses neural fields for the whole multi-axis printing pipeline: a distance field for
  the part, a guidance field whose level sets give toolpaths, and a distance field of the growing
  part that depends on time, used for collision-free motion planning.
- **What it means for our design:** The time-dependent field of the in-process part is the
  additive mirror of our stock field indexed by move number. It supports keeping "first move
  that cut this cell" as a first-class quantity. Collision is again sampled, with no bound.
- **Brief section 4:** No claim concerns it directly. It is additive, not subtractive.

###### Shen, Xu, Qi, Zhang, Ding. Topology-Preserving Scalar Field Optimization for Boundary-Conforming Spiral Toolpaths on Multiply Connected Freeform Surfaces

- **Venue / year:** arXiv 2512.22502, 2025.
- **Link:** https://arxiv.org/abs/2512.22502
- **File:** `Shen-2025-SpiralToolpathsScalarField.pdf`
- **Status:** Skimmed.
- **Phase it matters for:** Phase 3: M5.
- **Summary:** Toolpaths for finishing a freeform surface with holes are level sets of a scalar
  field on the surface mesh, initialized by a conformal map and optimized for even spacing,
  smoothness and boundary conformity. Validated by milling tests against an earlier method.
- **What it means for our design:** A candidate published baseline for the 3-axis scallop-height
  check in M5. It works on a surface mesh, so it is a finishing method and not a volumetric one.
  Our certified cusp-height measurement from M1 is the tool to verify such paths.
- **Brief section 4:** Consistent with the statement that field-based toolpaths in the sources
  are surface-bound or planar.

###### Inspection

###### Liu, Zhao, Sun, Yue. Optimal Path Planning for Automated Dimensional Inspection of Free-Form Surfaces

- **Venue / year:** Journal of Manufacturing Systems, 2020 (accepted manuscript). arXiv 2005.07823.
- **Link:** https://arxiv.org/abs/2005.07823
- **File:** `Liu-2020-InspectionPathPlanning.pdf`
- **Status:** Skimmed.
- **Phase it matters for:** Phase 4: Q5 (CMM).
- **Summary:** Plans the route of a five-axis touch-trigger measuring machine over a car body:
  collision detection in a volume around each local path, local paths that include stylus
  rotations, and a global visiting order found by simulated annealing.
- **What it means for our design:** It lists what a CMM planner asks of geometry: approach points
  at a safety distance along the surface normal, a stylus direction within an angle of the
  normal, and collision checks of the probe along each local move. All three are field queries
  (offset surface, gradient, swept probe against the part with a clearance bound). Their
  collision test works on points sampled from the CAD mesh and on bounding volumes.
- **Brief section 4:** "No distance-field CMM prior work was found": **nothing here contradicts
  it.** I did not search beyond the listed papers.

###### Engagement

###### Bank, Bugdayci. FusionCut: Boundary Representation (B-Rep) Based and Cloud-Ready Cutter Workpiece Engagement (CWE) for Virtual Machining

- **Venue / year:** arXiv 2603.03504, 2026.
- **Link:** https://arxiv.org/abs/2603.03504
- **File:** `Bank-2026-FusionCut.pdf`
- **Status:** Skimmed.
- **Phase it matters for:** Phase 2: C3 (engagement).
- **Summary:** Computes cutter-workpiece engagement with a commercial B-rep kernel through its
  scripting interface: build the swept volume of each move, subtract it from the in-process
  workpiece, and extract the contact region. Offered as a reproducible exact-geometry baseline
  against dexel and mesh methods.
- **What it means for our design:** Force and stability models consume the engagement region on
  the cutter surface, not only the removed volume. Our engagement query should therefore return
  the engaged region of the tool surface (by axial position and angle) as well as the volume.
  This is recorded in the query interface. The paper is also a possible reference for validating
  that query.
- **Brief section 4:** No claim concerns it.

###### Review

###### Chen, Zheng, Zhu. A review of intelligent decision-making and planning methods for machining process routes

- **Venue / year:** Frontiers in Mechanical Engineering, 23 July 2026 (mini review).
- **Link:** https://www.frontiersin.org/journals/mechanical-engineering/articles/10.3389/fmech.2026.1842661/full
- **File:** `Chen-2026-MachiningRoutePlanningReview.pdf`
- **Status:** Skimmed.
- **Phase it matters for:** Phase 3: M6.
- **Summary:** Surveys knowledge-based, optimization-based, data-driven and hybrid methods for
  choosing machining process routes, and the supporting roles of model-based definition,
  knowledge graphs and digital twins.
- **What it means for our design:** Nothing for the kernel. A keyword search of the text found no
  discussion of implicit geometry, distance fields or geometric accessibility. It is context for
  M6: route planning research is mostly about knowledge and search, and assumes a geometric
  oracle that we would provide.
- **Brief section 4:** No claim concerns it.

###### Historical

###### Van Hook. Real-time shaded NC milling display

- **Status:** Not read. Not retrieved (paywalled as the brief expected), see `MISSING.md`.
- **Phase it matters for:** None. Historical background. Blocks no decision.

###### R-functions

###### Shapiro. Semi-Analytic Geometry with R-Functions

- **Venue / year:** Acta Numerica (2007), 65 pages.
- **Link:** https://ftp1.cs.wisc.edu/pub/users/prem/rfuns.pdf
- **File:** `Shapiro-2007-SemiAnalyticGeometryRFunctions.pdf`
- **Status:** Skimmed (the definitions, the normalization section and the blending section).
  Second pass: the parts on trimming, joining, and turning a boundary representation into a
  Boolean expression.
- **Phase it matters for:** Phase 3: M7 (blends). Re-read for Phase 1 because it also covers turning
  a B-rep into a Boolean expression, a route P2 does not take.
- **What the linked file is:** The brief asked to verify this. The file at that address is the
  author's copy of the Acta Numerica 2007 survey itself, not separate notes. So the survey is not
  missing.
- **Sign convention:** POSITIVE inside (a shape is where the function is non-negative).
- **Summary:** An R-function is a real function whose sign depends only on the signs of its
  arguments, which makes it a real-valued stand-in for a logical operation. Replacing min and max
  by R-functions turns a Boolean expression of primitives into one function that is smooth
  everywhere except at the corners of the shape. A "normalized" function matches the distance to
  a chosen order near the boundary, and only there. Blends are R-functions modified near the
  corner.
- **What it means for our design:**
  - For M7 blends this is the candidate with stated differentiability. The result is not a
    distance and not a lower bound on one, so such a node declares UNKNOWN.
  - My own observation, not from the paper and still to be tested: the common form (sum of the
    two arguments plus or minus the square root of the sum of their squares), applied to two
    fields that each change by at most 1 per unit length, changes by at most 2 + sqrt(2) per unit
    length. Dividing by that constant gives a guaranteed lower bound on distance. So an
    R-function node can declare a Lipschitz bound and still take part in culling and casting,
    at the price of looser bounds.
  - Second pass, for STEP import: the survey describes two ways to get one function from a
    boundary. The first joins per-face functions, each trimmed to its face. The result is an
    approximate normalized function, not a distance. The second converts the B-rep into a
    Boolean expression of half-spaces, which in general needs extra separating half-spaces that
    are not faces of the model. Neither gives an exact distance with the face that owns it, so
    P2 computes the distance to the trimmed faces directly. The conversion is recorded as an
    alternative that was considered and not taken.
- **Brief section 4, verified:** "A route to smoother Boolean composition with guaranteed
  differential properties": **confirmed.**

###### Later CAD import

###### Zhang, Jayaraman, Xu, Furukawa. B-Rep Distance Functions (BR-DF)

- **Venue / year:** arXiv 2511.14870, 2025.
- **Link:** https://arxiv.org/abs/2511.14870
- **File:** `Zhang-2025-BRepDistanceFunctions.pdf`
- **Status:** Skimmed. Second pass: keyword check only, nothing new.
- **Phase it matters for:** Phase 1: P2 (context only: it is not a route to exact import).
- **Summary:** Encodes a B-rep as one signed distance grid for the shape plus one unsigned
  distance grid per face, and converts back to a watertight faceted model with an extended
  marching-cubes step. Built for generative models.
- **What it means for our design:** One distance field per face, with "which face is nearest"
  carrying the identity, is the same idea as our patch identity. It is sampled and aimed at
  machine learning, as the brief says, so it is not a route to exact import.
- **Brief section 4:** No claim concerns it.

###### Spainhour, Whitlock, Weiss. Spatially Accelerated Winding Numbers for Curved Geometry

- **Venue / year:** arXiv 2605.19200, 2026.
- **Link:** https://arxiv.org/abs/2605.19200
- **File:** `Spainhour-2026-WindingNumbersCurvedGeometry.pdf`
- **Status:** Skimmed. Second pass: re-read in depth (the method, the accuracy controls, the STEP
  test set and its failures).
- **Phase it matters for:** Phase 1: P2 (independent check of the sign) and P5 (trimmed B-spline
  faces).
- **Summary:** Makes the generalized winding number fast for trimmed NURBS models by integrating
  nearby patches numerically to a tolerance and approximating distant clusters through a
  hierarchy. The result is an approximate winding number that is rounded to decide containment,
  and it stays usable for models with gaps.
- **What it means for our design:**
  - It answers inside or outside only. It gives no distance and no bound on one. So it cannot be
    the P2 leaf by itself, and the exact distance to trimmed faces is our own work.
  - Its role in P2 is an independent check of our sign. Our primary sign comes from the nearest
    face, edge or vertex and from the topology that STEP states explicitly, which is local and
    exact for a valid closed shell. A winding number is global and tolerant of gaps, which makes
    it the right cross-check in tests and the candidate fallback for shells that fail validation.
  - Cost is why it is not the primary path. One of the paper's own accelerated examples takes
    about two seconds for 125,000 query points on 14 CPU threads.
  - Two warnings for P1 and P6. The paper reads STEP through an existing B-rep kernel and still
    reports that roughly 800 of 10,000 files of a public CAD collection failed to load. And
    trimming loops that are not closed break the method. Our reader must validate every loop
    and report what it finds.
- **Brief section 4, verified:** "addresses inside/outside on curved B-reps" and does not give a
  certified distance: **confirmed.**

---

##### Papers the brief expected to be local already

None of the six was in `docs/refs/` when the work started. Sullivan 2012 is in priority A. For
three of the others an open copy was found. The last two, Hasegawa 2018 and Kabaldin 2020, were
supplied by the user before the second pass.

###### Frisken, Perry, Rockwood, Jones. Adaptively Sampled Distance Fields: A General Representation of Shape for Computer Graphics

- **Venue / year:** SIGGRAPH 2000. MERL TR2000-15.
- **Link:** https://www.merl.com/publications/docs/TR2000-15.pdf
- **File:** `Frisken-2000-AdaptivelySampledDistanceFields.pdf`
- **Status:** Skimmed.
- **Phase it matters for:** Phase 1: P3 (what a sampled brick may and may not be used for).
- **Summary:** Samples a distance field into an octree whose cells are refined until
  reconstruction from the cell's corner samples is within a tolerance of the true field.
- **What it means for our design:** This is the sampled cache that the brief calls "ADF/bricks".
  Its error control is a measured tolerance at test points, not a bound, and interpolation from
  corner samples cannot be bounded across a crease. So sampled bricks can only serve where a
  bound is available (for example far from the surface, as a lower bound), and cells near the
  surface evaluate the analytic expression. That is the split the architecture adopts.
- **Brief section 4:** No claim concerns it.

###### Frisken, Perry. Designing with Distance Fields

- **Venue / year:** SIGGRAPH 2006 course notes. MERL TR2006-054.
- **Link:** https://www.merl.com/publications/docs/TR2006-054.pdf
- **File:** `Frisken-2006-DesigningWithDistanceFields.pdf`
- **Status:** Skimmed (abstract only).
- **Phase it matters for:** Phase 3: M7.
- **Summary:** An overview of distance fields in digital design, from their early use for offsets,
  rounds and fillets to freeform sculpting with adaptively sampled fields.
- **What it means for our design:** Using distance fields for offsets and fillets in CAD is old.
  Any CAD-side differentiator has to be the certified bound and the persistent identity, not the
  representation.
- **Brief section 4:** Consistent with "field-based modeling already exists".

###### Karakoç. A Toolpath Generator Based on Signed Distance Fields and Clustering Algorithms for Optimized Additive Manufacturing

- **Venue / year:** Journal of Manufacturing and Materials Processing 8(5), 199, 2024. Open
  access.
- **Link:** https://doi.org/10.3390/jmmp8050199
- **File:** `Karakoc-2024-SDFToolpathGeneratorAM.pdf`
- **Status:** Skimmed (abstract only).
- **Phase it matters for:** None in particular. Background.
- **Summary:** Builds infill toolpaths for filament printing from a signed distance field of each
  layer, groups the path points into clusters and orders the clusters to shorten travel.
- **What it means for our design:** Little. It is planar and additive. It is one more example of
  level sets of a distance field used directly as toolpaths.
- **Brief section 4:** No claim concerns it.

###### Hasegawa, Rosso, Tsuzuki. Interactive CNC simulation using distance fields

- **Venue / year:** International Journal of Computer Integrated Manufacturing, published online
  30 June 2018.
- **Link:** https://doi.org/10.1080/0951192X.2018.1481298 (paywalled; the copy was supplied by the
  user)
- **File:** `Hasegawa-2018-InteractiveCNCSimulationDistanceFields.pdf`
- **Status:** Skimmed (the swept-volume and Boolean method, the results and the conclusions).
- **Phase it matters for:** Phase 2: C3 (playback) and gate G1 (a sampled-field CPU baseline and
  the accuracy class it lives in).
- **Sign convention:** POSITIVE inside (union = max). The opposite of ours.
- **Summary:** A three-axis milling simulator on one CPU. Each linear move of a ball-end or
  flat-end tool becomes a sampled signed distance field in a sparse narrow-band grid (VDB), and
  that field is subtracted from the sampled stock field. The accuracy it states is the voxel
  spacing. It reports running up to about 4.8 times faster than the open-source simulator it
  compares with, and names a GPU version as future work.
- **What it means for our design:**
  - It is the closest published relative of the Phase 2 playback: distance fields for stock and
    swept tool, combined by a Boolean. The difference is the one we claim. Its fields are samples
    on a grid, so its accuracy is the grid spacing (0.039 mm in its finest case, at 2048 cells
    per side and about 2.2 GB of memory). Ours are analytic and carry a bound.
  - Its time profile says where the work is. Computing distance samples of the swept tool
    dominates and combining fields is cheap. That supports spending the effort on evaluating and
    culling swept-tool distances, not on the Boolean.
  - Linear moves and three axes only.
- **Brief section 4, verified:** "Boolean operations about 1.4% of runtime. Swept-volume creation
  is 59.8% of runtime and 94% of that is distance sampling, so about 56% of the total":
  **confirmed** for the one case the paper profiles (its largest model at 2048 cells per side on
  a Core i7-4770K). The paper gives 59.8% and, inside it, 94% for distance samples and 6% for
  storing voxels. The 56% is the product of the two, as the brief says. The earlier "unverified"
  flag is removed.

###### Kabaldin, Shatagin. Artificial Intelligence and Cyberphysical Machining Systems in Digital Production

- **Venue / year:** Russian Engineering Research 40(4), 2020, 292-296 (translated from Vestnik
  Mashinostroeniya 2020, No. 1).
- **Link:** none recorded. The copy was supplied by the user.
- **File:** `Kabaldin-2020-AIAndCyberphysicalMachining.pdf`
- **Status:** Read.
- **Phase it matters for:** None of Phases 1 to 3. Background for Phase 4 at most.
- **Summary:** A position paper on machine tools as cyber-physical systems: neural-network models
  for monitoring and adaptive control of cutting, neuromorphic controllers, and a distributed
  ledger for production data.
- **What it means for our design:** Nothing for the geometry engine. It has no geometry or
  distance-field content. Adaptive control and controller firmware are outside the brief's scope.
- **Brief section 4:** No claim concerns it.

---

##### Added by Claude

Nine papers found during the first pass. Barbier 2025 and Hart 1996 were retrieved and read in
the second pass. Saye was retrieved from the author's own page on 2026-12-04 and is not read yet.
Dekkers and Farjana still could not be downloaded from an open source. All three are marked "Not
read". They matter for M7 only. Nine more papers, found in the second pass for the STEP-first plan,
have their own section after this one.

###### Bálint, Valasek, Gergó. Operations on Signed Distance Functions

- **Venue / year:** Acta Cybernetica 24(1), 2019, 17-28. Open access.
- **Link:** https://cyber.bibl.u-szeged.hu/index.php/actcybern/article/view/4004
- **File:** `Balint-2019-OperationsOnSDFs.pdf`
- **Status:** Skimmed (the offset theorem, its corollary and the remarks).
- **Phase it matters for:** Phase 1: P2 (the offset rows of the distance-class table).
- **Summary:** Proves that subtracting a constant from an exact signed distance function gives an
  exact signed distance function of the offset shape only on the far side of the offset surface,
  and shows by counterexample that it fails on the near side at convex features.
- **What it means for our design:** It confirms the offset rule in our distance-class algebra,
  which I had derived separately: growing a shape keeps the outside exact and makes the inside a
  lower bound, and shrinking does the reverse. The pre-print in priority A cites a 2023 follow-up
  by the same authors on distance estimates, which I did not obtain.
- **Brief section 4:** Supports "min/max composition gives bounds elsewhere" for the offset case.

###### Barbier, Sanchez, Paris, Michel, Lambert, Boubekeur, Paulin, Thonat. Lipschitz Pruning: Hierarchical Simplification of Primitive-Based SDFs

- **Venue / year:** Computer Graphics Forum 44(2) (Eurographics 2025). Open access (CC BY).
- **Link:** https://diglib.eg.org/handle/10.1111/cgf70057
- **File:** `Barbier-2025-LipschitzPruning.pdf`, retrieved in the second pass.
  (`Barbier-2025-LipschitzPruningSlides.pdf` is a talk deck with almost no extractable text.)
- **Status:** Skimmed (the method, the pruning rule, the far-field treatment, the comparison with
  interval and affine arithmetic, the limitations).
- **Phase it matters for:** Phase 1: P2 (range rule) and P3 (culling on the GPU). Phase 2: C2.
- **Summary:** For each cell of a grid hierarchy over a tree of distance primitives joined by
  Boolean or smooth operators, builds a smaller tree that gives the same value inside the cell.
  A branch is judged from values at the cell centre and the cell radius, using only the fact that
  each field changes by at most a known amount per unit length. It runs on the GPU and splits a
  cell into 4 x 4 x 4 children per level.
- **What it means for our design:**
  - It confirms the pruning rule of the architecture from an independent source. For a union, a
    branch is dropped over a cell when its value at the centre exceeds the smallest value there
    by more than twice the cell radius times the rate bound. With ranges formed as centre value
    plus and minus rate times radius, that is our rule "lower bound above the smallest upper
    bound". The pruned tree gives the same value inside the cell, which is the property the
    "identical with and without culling" criterion rests on.
  - It reports that these centre-based bounds prune about as well as interval or affine
    arithmetic for trees of distance primitives. Consequence for P3: the GPU can form ranges
    from one point evaluation per leaf plus a rounding margin, and needs interval kernels only
    where no rate bound exists. The CPU reference keeps both enclosures and intersects them.
  - It also replaces far-away parts of the tree by a constant. That keeps a lower bound, not the
    same value. In our terms it may classify cells and step rays, and it may not answer a value
    query that is reported as certified.
  - It names sweeps as future work, so the sweep leaves of Phase 2 are not covered by it.
- **Brief section 4:** Extends the Keeter claim (a simplified expression per region, on the GPU)
  to distance trees without interval arithmetic. It does not address certified error bounds or
  identity.

###### Keeter. Implicit kernels for solid modeling

- **Venue / year:** Talk slides, January 2018, author's site.
- **Link:** https://www.mattkeeter.com/research/kernels.pdf
- **File:** `Keeter-ImplicitKernelsSolidModeling.pdf`
- **Status:** Skimmed (slide text only).
- **Phase it matters for:** Phase 3: M7, and the review of libfive that the brief requires before
  any external claim.
- **Sign convention:** Negative inside, same as ours.
- **Summary:** Design notes for the libfive kernel: shapes are trees of arithmetic operations,
  deduplicated and simplified, flattened into tapes for evaluation, with interval evaluation used
  to prune the tree per region. It lists "features are implicit" and the difficulty of working
  with B-rep tools as the downsides.
- **What it means for our design, and for the libfive/nTop check the brief asks for:** In the
  material I could reach (these slides, the MPR paper, and search summaries of the libfive and
  Fidget documentation and of nTop's public pages) interval arithmetic is used for pruning and
  subdivision, meshing uses dual contouring with gradients to place vertices on sharp features,
  and I found no stated certified error bound on distances or meshes and no mechanism for
  persistent identity. The arithmetic-level tree has no notion of "which primitive". This is
  weak evidence: no source code was reviewed and vendor documentation was not read in full. It
  must be checked properly before any public claim of a differentiator.

###### Ju, Losasso, Schaefer, Warren. Dual Contouring of Hermite Data

- **Venue / year:** SIGGRAPH 2002.
- **Link:** https://www.cs.wustl.edu/~taoju/research/dualContour.pdf
- **File:** `Ju-2002-DualContouringHermiteData.pdf`
- **Status:** Skimmed (abstract and method outline).
- **Phase it matters for:** Phase 1: P4 (meshes for the viewer). Phase 3: M7.
- **Summary:** Places one mesh vertex per cell at the point that best fits the surface crossings
  and normals found on the cell's edges, which reproduces sharp edges and corners, and extends
  this to adaptive octrees without crack patching.
- **What it means for our design:** The natural starting point for feature-preserving mesh
  extraction in M7. Our evaluation API already returns what it needs (exact crossings with a
  bound, and gradients taken from the active primitive). Because we also know which primitive
  is active on each side of a crease, a feature vertex can be placed on the intersection of the
  named primitives instead of by least squares. The method gives no error bound on the mesh, so
  ours needs a separate certification pass using interval evaluation over each triangle.

###### Kobbelt, Botsch, Schwanecke, Seidel. Feature Sensitive Surface Extraction from Volume Data

- **Venue / year:** SIGGRAPH 2001.
- **Link:** https://www.graphics.rwth-aachen.de/media/papers/feature1.pdf
- **File:** `Kobbelt-2001-FeatureSensitiveSurfaceExtraction.pdf`
- **Status:** Skimmed (abstract and conclusion).
- **Phase it matters for:** Phase 1: P4 (meshes for the viewer). Phase 3: M7.
- **Summary:** Extends marching cubes to detect cells that contain a sharp feature from the
  spread of surface normals and to insert an extra vertex on the feature.
- **What it means for our design:** The alternative to dual contouring for M7. Both need normals
  and a feature test. With patch identity the feature test is exact, not a threshold on normals.

###### Hart. Sphere Tracing: A Geometric Method for the Antialiased Ray Tracing of Implicit Surfaces

- **Venue / year:** The Visual Computer 12 (1996), 527-545.
- **Link:** https://doi.org/10.1007/s003710050084 (the open copy used is on a university course
  page, see `sources.tsv`)
- **File:** `Hart-1996-SphereTracing.pdf`, retrieved in the second pass.
- **Status:** Skimmed (the definition of distance bounds, the rules for operations and
  transformations, the primitive list).
- **Phase it matters for:** Phase 1: P2 (distance-class rules) and P4 (ray casting for picking).
- **Summary:** Defines a signed distance bound as a function whose magnitude never exceeds the
  true distance, shows that dividing a function by a bound on its rate of change gives one, gives
  the rules by which such bounds pass through union, intersection, complement and
  transformations, and uses them to step along rays safely.
- **What it means for our design:**
  - It is the classical precedent for our LOWER BOUND class and for treating an UNKNOWN node with
    a finite rate bound as usable after dividing by that bound. Its rules for union,
    intersection, complement and difference agree with our table.
  - One addition. Uniform scaling by a factor `s` keeps the class when the value is multiplied by
    `s`. Our table had rigid transforms only. A uniform-scale transform is now listed in the
    architecture as class-preserving.
  - One caution. The cone distance it gives does not treat the region nearest the apex
    separately, so there it is a bound and not the exact distance. Our cone kernel must handle
    the apex region to declare EXACT, and the P2 kernel tests compare it with brute force.
  - It does not track the two sides separately and has no certificate. The per-side classes and
    the witness check remain our own derivation, with Bálint 2019 for offsets and Pei 2026 for
    the idea of a certificate.
- **Brief section 4:** No claim concerns it. It supports "min/max composition gives an exact zero
  surface but only bounds elsewhere".

###### Dekkers, van Overveld, Golsteijn. Combining CSG modeling with soft blending using Lipschitz-based implicit surfaces

- **Venue / year:** The Visual Computer 20(6), 2004, 380-391.
- **Link:** https://doi.org/10.1007/s00371-002-0198-3
- **Status:** Not read (abstract via search only).
- **Phase it matters for:** Phase 3: M7 (blends). Blocks no decision before then.
- **Why it is listed:** Blends that keep a Lipschitz property would let M7 fillets stay in the
  LOWER BOUND class instead of UNKNOWN.

###### Saye. High-Order Quadrature Methods for Implicitly Defined Surfaces and Volumes in Hyperrectangles

- **Venue / year:** SIAM Journal on Scientific Computing 37(2), 2015, A993-A1019.
- **Link:** https://math.lbl.gov/saye/96629.pdf (the author's own copy). Publisher:
  https://doi.org/10.1137/140966290
- **File:** `Saye-2015-ImplicitQuadrature.pdf`
- **Status:** Not read (retrieved on 2026-12-04; only the title page was checked, to confirm that
  it is the right paper).
- **Phase it matters for:** Phase 3: M7 (mass properties). Blocks no decision before then.
- **Why it is listed:** Mass properties of implicit solids. It integrates over the inside of an
  implicit surface to high order by reducing to one-dimensional root finding. Our plan is a
  certified but low-order enclosure by interval subdivision. This is the candidate for making the
  boundary cells converge faster.

###### Farjana, Han. Mechanisms of Persistent Identification of Topological Entities in CAD Systems: A Review

- **Venue / year:** Alexandria Engineering Journal 57(4), 2018, 2837-2849.
- **Link:** https://doaj.org/article/bf42fdae16584d0ba2d824137aba6599
- **Status:** Not read (abstract via search only; publisher download refused).
- **Phase it matters for:** Phase 3: M7 (naming of split faces). Phase 4: Q1. Blocks no decision
  before then.
- **Why it is listed:** "Identity must survive edits" is the persistent-naming problem of
  history-based CAD. In a field graph the primitive that owns a patch is stable by construction.
  What can still split, merge or vanish under an edit is the set of separate patches one
  primitive contributes, which is the same problem one level down. This review is the entry point
  to how B-rep systems handle it.

---

##### Added by Claude, second pass

Nine papers found for the STEP-first plan, on the topics brief section 11 names. Six further
additions are still allowed. Read status is stated honestly: four of the nine were not read
beyond the abstract.

###### Bærentzen, Aanæs. Signed Distance Computation Using the Angle Weighted Pseudonormal

- **Venue / year:** IEEE Transactions on Visualization and Computer Graphics 11(3), 2005, 243-253.
- **Link:** https://doi.org/10.1109/TVCG.2005.49 (open copy: the university's repository, see
  `sources.tsv`)
- **File:** `Baerentzen-2005-AngleWeightedPseudonormal.pdf`
- **Status:** Skimmed (the theorem, the idea of its proof, the edge and vertex cases).
- **Phase it matters for:** Phase 1: P2 (the sign of the face-set leaf).
- **Summary:** For a closed triangle mesh, proves that the sign of the distance at a point is the
  sign of the dot product between the direction to the closest surface point and a normal chosen
  by where that closest point lies: the face normal inside a face, the sum of the two face
  normals on an edge, and at a vertex the sum of the incident face normals weighted by each
  face's corner angle. It shows that other weightings can give the wrong sign.
- **What it means for our design:**
  - This is the basis of the primary sign rule in P2. STEP gives the same information
    explicitly: which faces meet at each edge and vertex, and their surface normals.
  - Extension to curved faces, my own argument and to be validated by the P2 tests: the sign
    depends only on the tangent planes at the closest point, so the rule applies with the face
    normals taken at the closest point and the corner angles measured between the edge tangents
    at the vertex.
  - Known failure case, also to be tested: where two faces meet with opposite normals (a knife
    edge of the solid) the summed normal vanishes. The leaf must detect this and take the sign
    from the fallback, or report the sign as not certified.
- **Brief section 4:** No claim concerns it.

###### Bao, Shen, Wang. Fast and Robust Point Containment Queries on Trimmed Surface

- **Venue / year:** arXiv 2510.25159, 2025.
- **Link:** https://arxiv.org/abs/2510.25159
- **File:** `Bao-2025-PointContainmentTrimmedSurface.pdf`
- **Status:** Skimmed (the parameter-domain method, the periodic case, the tolerance near the
  boundary).
- **Phase it matters for:** Phase 1: P2 (the test "is this surface point inside the face") and P5.
- **Summary:** Decides whether a point of a surface lies inside the trimmed region by computing
  the winding number of the trimming curves in the surface's parameter domain. Periodic surfaces
  such as cylinders and tori are handled by unrolling the curves onto the covering plane.
- **What it means for our design:**
  - This is the test P2 needs to decide whether a closest point on the untrimmed surface belongs
    to the face. For our analytic surfaces the common trim curves have exact images in the
    parameter domain (lines and sinusoids on a cylinder, coordinate lines on a torus), which
    makes the test cheap.
  - The paper treats points within a tolerance of the trim boundary as on the boundary. We go
    one step further, by my own argument: a wrong decision can only happen within a band of
    width `delta` around the boundary, and then the distance error is at most `delta`, because
    the boundary edges are always candidates too. So `delta` is added to the reported error
    bound and no decision near the boundary has to be exact.
- **Brief section 4:** No claim concerns it.

###### Pujol, Chica. Triangle Influence Supersets for Fast Distance Computation

- **Venue / year:** Computer Graphics Forum 42(6), 2023.
- **Link:** https://doi.org/10.1111/cgf.14861
- **File:** `Pujol-2023-TriangleInfluenceSupersets.pdf`
- **Status:** Skimmed (the structure and the rule for discarding triangles per node).
- **Phase it matters for:** Phase 1: P3 (per-cell face lists).
- **Summary:** Stores in each node of an octree the triangles that can be closest for some point
  of the node, so a distance query reads one short list. A triangle is discarded for a node when
  another triangle is provably closer for every point of the node.
- **What it means for our design:** The same structure as our per-cell face list, for meshes. Its
  discarding test is tighter than comparing one face's lower bound with another's upper bound
  over the cell, and costs more per test. P3 starts with the bound comparison, which is the
  value-preserving rule we already have, and keeps this test as a refinement to measure.
- **Brief section 4:** No claim concerns it.

###### Koch, Matveev, Jiang, Williams and others. ABC: A Big CAD Model Dataset For Geometric Deep Learning

- **Venue / year:** arXiv 1812.06216, 2019.
- **Link:** https://arxiv.org/abs/1812.06216
- **File:** `Koch-2019-ABCDataset.pdf`
- **Status:** Skimmed (keyword check only: where the models come from, the licence statement, the
  lists of surface and curve types).
- **Phase it matters for:** Phase 1: P6 (a possible public test corpus).
- **Why it is listed:** A collection of about a million CAD models taken from a public online CAD
  service, with exact B-rep geometry. The paper states a permissive licence for the dataset and a
  copyleft one for its processing code. Before any file is used, the licence of the files must
  be checked at the source, and they stay out of git in any case. Its statistics on how often
  each surface type occurs were not read.
- **Brief section 4:** No claim concerns it.

###### Johnson, Cohen. Distance Extrema for Spline Models Using Tangent Cones

- **Venue / year:** Graphics Interface 2005 (taken from the name of the authors' copy; not checked
  in the text).
- **Link:** https://users.cs.utah.edu/~dejohnso/GraphicsInterface2005_splinecones.pdf
- **File:** `Johnson-2005-DistanceExtremaTangentCones.pdf`
- **Status:** Skimmed (abstract only).
- **Phase it matters for:** Phase 1: P5.
- **Why it is listed:** Finds all local distance extrema from a point to a spline curve or surface
  by subdividing patches and discarding those whose cone of normals cannot contain the direction
  to the point. A candidate pruning test for the P5 closest-point search, next to interval
  bounds.
- **Brief section 4:** No claim concerns it.

###### Krishnamurthy, Khardekar, McMains, Haller, Elber. Performing Efficient NURBS Modeling Operations on the GPU

- **Venue / year:** IEEE Transactions on Visualization and Computer Graphics 15(4), 2009.
- **Link:** https://mcmains.me.berkeley.edu/pubs/TVCG09krishnamurthyMcMainsEtAl.pdf
- **File:** `Krishnamurthy-2009-NURBSModelingOperationsGPU.pdf`
- **Status:** Skimmed (abstract only).
- **Phase it matters for:** Phase 1: P5.
- **Why it is listed:** Evaluating NURBS surfaces and their normals on a GPU, and finding the
  parameters of a given point. Background for evaluating trimmed B-spline faces on the GPU. A
  later paper from the same group on minimum distance between NURBS models on the GPU was looked
  for and no open copy was found.
- **Brief section 4:** No claim concerns it.

###### Jacobson, Kavan, Sorkine-Hornung. Robust Inside-Outside Segmentation using Generalized Winding Numbers

- **Venue / year:** SIGGRAPH 2013.
- **Link:** https://igl.ethz.ch/projects/winding-number/
- **File:** `Jacobson-2013-GeneralizedWindingNumbers.pdf`
- **Status:** Not read (title page only; what it does is known from the two Spainhour papers).
- **Phase it matters for:** Phase 1: P2 (the independent sign check).
- **Why it is listed:** The origin of the generalized winding number as an inside/outside measure
  that degrades gracefully on meshes with holes and self-intersections. The P2 tests use a
  winding-number computation as the independent reference for the sign.
- **Brief section 4:** No claim concerns it.

###### Spainhour, Weiss. Robust Containment Queries over Collections of Trimmed NURBS Surfaces via Generalized Winding Numbers

- **Venue / year:** arXiv 2504.11435 (version 3, February 2026).
- **Link:** https://arxiv.org/abs/2504.11435
- **File:** `Spainhour-2025-WindingNumbersTrimmedNURBS.pdf`
- **Status:** Not read (abstract only).
- **Phase it matters for:** Phase 1: P2 (sign check and fallback) and P5.
- **Why it is listed:** The method paper behind Spainhour 2026. From the abstract: the winding
  number of a trimmed patch is turned into a line integral over the patch boundary and evaluated
  with adaptive quadrature to a tolerance, so it works on CAD faces directly, without meshing and
  without needing a watertight model. It is the candidate for the fallback sign on shells that
  fail validation.
- **Brief section 4:** No claim concerns it.

###### Karras. Maximizing Parallelism in the Construction of BVHs, Octrees, and k-d Trees

- **Venue / year:** High Performance Graphics 2012.
- **Link:** https://research.nvidia.com/sites/default/files/pubs/2012-06_Maximizing-Parallelism-in/karras2012hpg_paper.pdf
- **File:** `Karras-2012-ParallelBVHConstruction.pdf`
- **Status:** Not read (abstract only).
- **Phase it matters for:** Phase 1: P3. Phase 2: C2.
- **Why it is listed:** The standard way to build a bounding volume hierarchy on a GPU, all levels
  at once from an ordering along a space-filling curve. Our face hierarchy per part is built once
  on the CPU in P2. This is the reference if P3 or Phase 2 has to build hierarchies on the GPU.
- **Brief section 4:** No claim concerns it.

---

##### Added after the second pass

One paper. It was looked for in the second pass, when its download failed, and was retrieved on
2026-12-04 in a third try for the missing documents. Five further additions are still allowed.

###### Barill, Dickson, Schmidt, Levin, Jacobson. Fast Winding Numbers for Soups and Clouds

- **Venue / year:** ACM Transactions on Graphics 37, Article 43, SIGGRAPH 2018.
- **Link:** https://www.dgp.toronto.edu/projects/fast-winding-numbers/fast-winding-numbers-for-soups-and-clouds-siggraph-2018-barill-et-al.pdf
- **File:** `Barill-2018-FastWindingNumbers.pdf`
- **Status:** Not read (only the title, the authors and the venue were checked).
- **Phase it matters for:** None at present. Background for the winding-number sign check of P2.
- **Why it is listed:** By its title, a fast way to evaluate generalized winding numbers for
  triangle soups and point clouds. Nothing depends on it: Spainhour 2026, which was read,
  describes the same kind of hierarchy for curved patches.
- **Brief section 4:** No claim concerns it.

---

##### Added on 2026-12-10, named by you

Nine documents that you named on 2026-12-10, with the 22 steps you added to the plan that day
(#1 to #22 in `../ROADMAP.md`). On your word of the same day ("yes read", `../OPEN_QUESTIONS.md`,
D4) seven were fetched from open copies and read: four from arXiv, two from their first authors'
own pages (one of them as kept by the Internet Archive) and one from the wiki of a renderer that
uses its method. Two could not be fetched by a program and are in `MISSING.md`: Duff 1992 and Roth
1982. The nine were named by you, so they do not count against the 15 additions of brief section
11, of which five are still open. No claim of brief section 4 concerns any of them, because the
brief was written before they were named. `../REFERENCES.md` states for each what is in use, what
is planned and where fieldgeom differs.

**What the reading changed, in short.** The detail is under each entry.

1. Kensler's method is not the algebra of ray spans. It is the alternative to it. Plan A of step #8
   therefore has two ways to combine leaves along a ray, and they ask different things of a
   leaf.
2. Neither Knoll 2009 nor Sharp and Jacobson 2022 rounds outward, and both say so. Their guarantees
   hold in exact arithmetic. Step #3 is what would turn such ranges into bounds.
3. A hit in Knoll's tracer is a short piece of the ray that may hold a root, not a proven root. A
   narrow gap can be drawn closed. The spring case of step #8 measures exactly this.
4. The occupancy bits of Müller 2022 are estimates from random samples, and the paper has no update
   of only the boxes that changed. That part of step #8 is the plan's own design.
5. Drawing one splat per sample left pinholes in Mark 1997, and Huang 2024 keeps an edge-on disc
   alive with a blur on the screen. The witnesses of Plan B need their coverage proven from the
   field.
6. Fayolle and Maltsev 2025 use POSITIVE inside. Their fit minimises the raw value of the field,
   and gradient descent alone ended far from the data in their example.
7. Mark 1997 names the "rubber sheet" itself and calls its own result an approximation. The wording
   of decision X1 was made exact after reading it.

###### Kensler. Ray Tracing CSG Objects Using Single Hit Intersections

- **Venue / year:** A note of three pages, dated 10 April 2006. It carries no report series and no
  number.
- **Link:** None at the author's address, which no longer serves it. The copy read is attached to
  the wiki of the XRT renderer, which uses the method: http://xrt.wikidot.com/doc:csg (the same
  page lists corrections to the note's tables).
- **File:** `Kensler-2006-CSGSingleHitIntersections.pdf`, retrieved on 2026-12-10.
- **Status:** Read.
- **Phase it matters for:** Phase 1.5 (step #8, Plan A).
- **Sign convention:** None. The note has no field: a solid is known by where a ray enters and
  leaves it.
- **Summary:** Finds the nearest hit of a ray on the union, the difference or the intersection of
  two solids by asking each solid only for its nearest hit beyond a given distance. Each hit is
  classed as entering, leaving or missing, from the direction of the ray against the normal. For
  each operation a table of three by three cases then says what to do: return this hit, report a
  miss, or move one solid past its hit and ask again. Nothing is stored or sorted along the ray.
  The tables are given without a derivation.
- **What it means for our design:**
  - It is not the algebra of ray spans, and its introduction argues against that approach: all
    crossings have to be found, kept and ordered. You named it beside Roth 1982 as one
    precedent. They are two different ways to do Plan A. Spans need every crossing of every leaf,
    stored for each ray. This method needs one question per leaf, "your nearest hit beyond `t`",
    and no storage, which suits a GPU thread with few registers.
  - Its stated condition: both solids are closed, do not pass through themselves and have normals
    that point one way. The ten coil springs of the P6 census whose surface passes through itself
    do not meet it (`../reports/P6.md`).
  - A returned hit belongs to one of the two solids, so the face of the hit comes with it.
  - The published tables hold errors, by the account of the XRT wiki. They would be derived again
    and tested against the field, not taken over.
  - It treats two operands. Our `min` and `max` nodes take many, so the tables would be nested or
    generalised.

###### Knoll, Hijazi, Kensler, Schott, Hansen, Hagen. Fast Ray Tracing of Arbitrary Implicit Surfaces with Interval and Affine Arithmetic

- **Venue / year:** Computer Graphics Forum 28(1), 2009, 26-40.
- **Link:** https://doi.org/10.1111/j.1467-8659.2008.01189.x (the copy read is the first author's
  own, the version submitted in July 2008, see `sources.tsv`)
- **File:** `Knoll-2009-ImplicitsIntervalAffineArithmetic.pdf`, retrieved on 2026-12-10.
- **Status:** Skimmed (abstract, introduction, the background on interval and affine arithmetic,
  the GPU library and its numerical notes, the traversal, the results on speed and error, the
  conclusion).
- **Phase it matters for:** Phase 1.5 (step #8, Plan A), and step #3.
- **Sign convention:** None that matters. A surface is the zero set of a general formula, and only
  "zero may lie in this range" is used.
- **Summary:** Traces rays against any implicit surface given as a formula, by halving the ray and
  dropping every piece on which a range of the formula excludes zero. Besides intervals it uses a
  reduced affine form of three numbers: a centre, one term that stays tied to the position along
  the ray, and one term that gathers everything else as a magnitude. The tie is what lets errors
  cancel where a variable occurs several times. On its GPU of 2008 the reduced form was 1.5 to 2
  times as fast as intervals on typical surfaces and 3 to 4 times on formulas with many products.
  On superquadrics intervals stayed faster, because they have an exact rule for powers. These are
  the paper's figures on its hardware.
- **What it means for our design:**
  - It confirms what the plan takes from it: a reduced affine form is small enough for a GPU
    thread and narrows the ranges of products. For us that concerns leaves in which a coordinate
    occurs many times, freeform patches and blends. Planes and quadrics have closed forms and do
    not need it.
  - It leaves out outward rounding on purpose and says so. Its ranges are inclusions in exact
    arithmetic only. Ours would need the directed rounding of step #3 to count as bounds.
  - Square roots, division and transcendental functions in affine form were not reliable in
    float32 on its GPU, and it falls back to intervals for them. Our distance kernels are full of
    square roots, so that fallback would be the common case until measured otherwise.
  - A hit is declared when a piece of the ray shorter than the tolerance still cannot exclude
    zero. That never misses a surface. It is not a proof that a surface is there: a narrow gap can
    be drawn closed. The spring case of step #8 tests exactly this, and a hit drawn this way must
    not be shown as a certified one.
  - At small tolerances the affine form is worse conditioned than intervals and the picture
    speckles.
  - It names Booleans of several implicits as future work. Our tree of `min` and `max` over leaves
    is that case.

###### Mark, McMillan, Bishop. Post-Rendering 3D Warping

- **Venue / year:** Proceedings of the 1997 Symposium on Interactive 3D Graphics, 7-16.
- **Link:** https://doi.org/10.1145/253284.253292 (the copy read is the first author's own of 1997,
  as kept by the Internet Archive, see `sources.tsv`)
- **File:** `Mark-1997-PostRendering3DWarping.pdf`, retrieved on 2026-12-10.
- **Status:** Skimmed (abstract, introduction, reconstruction and compositing, the choice of
  reference viewpoints, discussion, limitations, conclusion). Not read: the related work and the
  details of the test bed.
- **Phase it matters for:** None. It is the approach that decision X1 rules out
  (`../DECISIONS.md`).
- **Sign convention:** Not applicable.
- **Summary:** Makes most frames by moving the pixels of a few fully rendered frames to the new
  viewpoint, using their depth. Two rendered frames are warped and combined, one near a past
  viewpoint and one near a predicted future one, so that what one does not see the other may. In a
  simulation this raised 5 frames a second to 60. The work depends on the number of pixels and not
  on the scene. Your first citation gave the title of the first author's later
  dissertation. The paper's own title is the one above.
- **What it means for our design:**
  - It supports X1 and made its wording exact. The paper names the artefact itself: a mesh laid
    over a rendered frame stretches "rubber sheets" from the edge of a near object to the
    background. Its remedies are a test that marks such triangles, a second reference frame, and a
    heuristic fill for what neither frame saw. It calls its result an approximation.
  - Its guarantee is narrow: nothing is missing behind one convex occluder when the new viewpoint
    lies on the line through the two reference viewpoints. A bore, a pocket and the coils of a
    spring are not that case.
  - Its handling of outlines trims half a pixel from the edge of every object, so something one
    pixel wide can vanish. For a thin wall or a gap seen edge-on that is the wrong failure.
  - A caution for Plan B of step #8: drawing one splat per sample left pinholes and rough
    edges on surfaces seen at a slant. Witnesses drawn as discs carry the same risk and need their
    coverage proven from the field, not assumed.
  - Its aim is frame rate and latency in walkthroughs. It makes no claim about measuring.

###### Sharp, Jacobson. Spelunking the Deep: Guaranteed Queries on General Neural Implicit Surfaces via Range Analysis

- **Venue / year:** ACM Transactions on Graphics 41(4), Article 107, SIGGRAPH 2022.
- **Link:** https://arxiv.org/abs/2202.02444
- **File:** `Sharp-2022-SpelunkingTheDeep.pdf`, retrieved on 2026-12-10.
- **Status:** Skimmed (abstract, range analysis and its recommendation, the definition of
  correctness, ray casting, empty spheres, spatial hierarchies, bulk properties, intersection,
  closest points, conclusion). Not read: the application to inverse rendering and the appendices.
- **Phase it matters for:** Background for steps #8, #11 and #16.
- **Sign convention:** Negative inside, as ours: a box proven negative is inside the shape.
- **Summary:** Bounds the output of a neural network over a box by range arithmetic and builds
  queries on that one primitive, which answers positive, negative or unknown: ray casting with
  steps that are taken only when proven free, empty spheres, a tree over space, volume and
  inertia, the intersection of two shapes, closest points. On networks plain intervals were close
  to useless and affine forms worked: a cheap variant for rays, the full one for boxes in space.
- **What it means for our design:**
  - Its three-valued answer over a box and its branch and bound are the scheme we already have
    from Snyder 1992 (`../ARCHITECTURE.md`, section 6.3). It is independent support for decision
    X3: a step along a ray is taken only when a range over the whole step excludes zero.
  - Its volume and inertia are what step #16 plans: cells proven inside are added up, and
    the cells that stay unknown give the largest and the smallest possible value. One difference:
    for its estimate it samples the unknown cells. Step #16 would report the interval.
  - Its guarantee is of another kind than ours. An answer is right for some surface within a small
    distance of the true one, and floating-point rounding is not treated, which it states as a
    limit. It gives no distance with an error bound and no status on an answer.
  - That intervals fail and affine forms work is a finding about networks, where every input feeds
    every unit. Our leaves are closed forms, on which intervals are tight. Where affine forms
    could pay for us is the same place as in Knoll 2009: freeform patches and blends.

###### Müller, Evans, Schied, Keller. Instant Neural Graphics Primitives with a Multiresolution Hash Encoding

- **Venue / year:** ACM Transactions on Graphics 41(4), Article 102, SIGGRAPH 2022.
- **Link:** https://arxiv.org/abs/2201.05989
- **File:** `Mueller-2022-InstantNeuralGraphicsPrimitives.pdf`, retrieved on 2026-12-10.
- **Status:** Skimmed (abstract, the section on signed distance functions, the discussion, the
  appendix on ray marching and occupancy grids). Not read: the encoding in detail and the other
  experiments.
- **Phase it matters for:** Phase 1.5 (step #8).
- **Sign convention:** Not checked. Nothing of its distance functions is used.
- **Summary:** Trains small networks quickly by giving them features looked up in hash tables at
  several resolutions. To skip empty space while marching rays it keeps occupancy grids: up to
  five, each of 128 cells a side with one bit a cell, each covering twice the extent of the one
  before, stored along a space-filling curve. A sample is skipped when the bit of its cell is off.
  During training the bits are refreshed from densities sampled at random places, decayed and
  compared with a threshold.
- **What it means for our design:**
  - The structure that step #8 takes is there as described: one bit a cell, several scales,
    cheap to walk. One grid is 128^3 bits, which is 256 KiB (arithmetic).
  - Its bits are estimates. A cell counts as empty because random samples found little in it. For
    us a bit may be cleared only when a range proves that the field stays away from zero over the
    whole cell. Otherwise a thin wall can be skipped.
  - Updating only the boxes that an edit changed is not in the paper. Its grids are refreshed all
    over, at random, while training. That part of step #8 is the plan's own design and has no
    measured precedent here.
  - The paper notes that detail finer than a cell keeps the space around it from being skipped.
    The cell size has to follow the smallest gap that matters.
  - It reports a grainy surface on its learned distance functions, from hash collisions. That is
    the paper's own evidence for decision X8.

###### Huang, Yu, Chen, Geiger, Gao. 2D Gaussian Splatting for Geometrically Accurate Radiance Fields

- **Venue / year:** ACM SIGGRAPH 2024 Conference Papers.
- **Link:** https://arxiv.org/abs/2403.17888
- **File:** `Huang-2024-2DGaussianSplatting.pdf`, retrieved on 2026-12-10.
- **Status:** Skimmed (abstract, introduction, the model of a disc, the meeting of a ray with a
  disc, the two training terms, limitations). Not read: the experiments and comparisons.
- **Phase it matters for:** Phase 1.5 (step #8, Plan B).
- **Sign convention:** Not applicable.
- **Summary:** Represents a scene by flat elliptical discs, each with a centre, two tangent
  directions and two sizes, so that a disc has a normal. The ray of a pixel meets a disc at one
  point, found in closed form as the meeting of three planes. That stays correct in perspective,
  where the usual projected blob does not. The discs are fitted to photographs, and two further
  terms pull them onto one thin surface and align their normals.
- **What it means for our design:**
  - The primitive is what Plan B needs and no more: a disc in the tangent plane, met by a ray in
    closed form, with its own normal. Ours would be placed from the exact field, with the gradient
    as its normal and the face it lies on.
  - The rest is fitting and does not carry over. The discs are partly transparent and blended, and
    the surface is taken where the blended opacity reaches a half. A witness is opaque and lies
    where the field says.
  - A disc seen edge-on shrinks to a line and can be missed. The paper keeps it alive with a fixed
    blur on the screen. For us an outline has to come from asking the field again where a surface
    comes into view.
  - Its stated limits: fine geometric structure is sometimes lost, because discs are added where
    the picture has texture, and its smoothing terms can round things off. Both follow from
    fitting to pictures (decision X8).

###### Fayolle, Maltsev. PyFRep: Shape Modeling with Differentiable Function Representation

- **Venue / year:** arXiv preprint 2504.14216, April 2025.
- **Link:** https://arxiv.org/abs/2504.14216
- **File:** `Fayolle-2025-PyFRep.pdf`, retrieved on 2026-12-10.
- **Status:** Read, except the section on related work.
- **Phase it matters for:** Q5 and Q2 (step #21). Step #10, as a cross-check.
- **Sign convention:** POSITIVE inside. The opposite of ours.
- **Summary:** A Python framework in which a solid is a program for a function, built from
  primitives and operations, and every derivative comes from automatic differentiation: in space,
  or with respect to the parameters of the shape. It shows four uses: curvature from second
  derivatives, two classical normalisations that approximate the distance near the surface, a
  distance function learned by a network, and fitting the parameters of a model to a cloud of
  points.
- **What it means for our design:**
  - It confirms the point that step #21 takes from it: derivatives in space and derivatives
    by parameter are separate things, and a field can have the second where it lacks the first, as
    on a crease.
  - Its fit minimises the squared value of the field at the measured points. That value is a
    distance only for a true distance function, which the paper itself says a mixed model is not.
    Our residual would be the certified distance with its status.
  - In its example gradient descent alone ended far from the data, and an evolutionary search had
    to find the starting point first. Fitting a machined part starts from the nominal design,
    which is close. Step #21 should still test a start that is not.
  - Its curvature comes from differentiating through the whole tree. Decision X4 rules that out
    for the GPU kernels. On the processor it is a convenient independent check for the closed-form
    curvatures of step #10.
  - It gives no bounds. Its distance estimates are approximations, one of them a trained network,
    and its picture is a marching-cubes mesh.

###### Duff. Interval Arithmetic and Recursive Subdivision for Implicit Functions and Constructive Solid Geometry

- **Venue / year:** ACM SIGGRAPH Computer Graphics 26(2), 1992, 131-138. The publisher's record
  gives the title without its first "and".
- **Link:** https://doi.org/10.1145/142920.134027
- **File:** None. See `MISSING.md`.
- **Status:** Not read. The publisher's site refuses automated requests. Its articles of that year
  are free to read in a browser, by its announcement of 2022.
- **Phase it matters for:** P3, as background. Culling by ranges is built, and its method was
  taken from Snyder 1992 and Keeter 2020, which are in this list, not from this paper.
- **Why it is listed:** By its title, intervals and recursive subdivision applied to CSG. It
  appeared in the same proceedings as Snyder 1992. Sharp and Jacobson 2022, which was read, name it
  as an early use of range arithmetic for casting rays at implicit surfaces.

###### Roth. Ray Casting for Modeling Solids

- **Venue / year:** Computer Graphics and Image Processing 18(2), 1982, 109-144.
- **Link:** https://doi.org/10.1016/0146-664X%2882%2990169-1
- **File:** None. See `MISSING.md`.
- **Status:** Not read. No open copy was found, and the publisher's site refuses automated
  requests.
- **Phase it matters for:** Phase 1.5 (step #8, Plan A).
- **Why it is listed:** You named it for the set algebra of the spans a ray spends inside
  each solid. What is known here is second-hand: Kensler 2006, which was read, describes the
  classical approach as finding every crossing of a ray with each primitive and combining the
  intervals, and argues that this costs memory and sorting.

---

##### Brief section 4, claim by claim

Claims as worded in brief version 2.

| Claim in the brief | Result |
|---|---|
| Sullivan 2012: cusp accuracy near float precision on one CPU core | Confirmed. About 4 nm, read from a rendered depth buffer. Precision type not stated |
| Sullivan 2012: 25-ray culling differed from a 625-ray reference by up to 2 um | Confirmed. The counts are per direction |
| Hasegawa 2018: Boolean operations about 1.4% of runtime; swept-volume creation 59.8%, of which 94% is distance sampling, so about 56% of the total | Confirmed for the one case the paper profiles (2048 cells per side, one CPU). The 56% is derived, as the brief says |
| Schnös 2021: about 25x (big tool) and 18x (small tool) on a Tesla V100 over sequential CPU code; about 1.8x on a laptop GPU; 0.66x on one small part | Confirmed against the paper's two timing tables. The times give 62.54 s / 2.55 s = 24.5, 34.61 s / 1.82 s = 19.0 (the paper's text says about 18), 62.54 s / 33.99 s = 1.8 and 0.40 s / 0.61 s = 0.66 |
| Kurfess/Saldana GPU voxel CAM uses 5-axis accessibility maps | Confirmed (Kurfess 2018) |
| Keeter MPR: intervals over a hierarchy with a per-region expression; C0 only; no distance exactness | Confirmed |
| Pei 2026: per-query certificates that can return Unknown; proves hard union only | Confirmed |
| B-rep to field: BR-DF is approximate and ML-focused; the winding-number paper addresses inside/outside; neither gives certified distance | Confirmed for both (Zhang 2025, Spainhour 2026). Exact distance to trimmed analytic faces is our own work |
| libfive and nTop: what they do for error bounds and persistent identity | Partly checked. Nothing found for either. Evidence is weak, see the Keeter slides entry |
| R-functions give smoother Booleans with guaranteed differential properties | Confirmed (Shapiro 2007). The "notes" file is the Acta Numerica survey itself |
| Constant-engagement toolpaths only in 2D/2.5D (Ibaraki, Jacso) | Confirmed for both papers |
| Dutta 2025 shows sampled, unguaranteed field-based 5-axis roughing layers; volumetric toolpaths with certified bounds or engagement control are not established in the sources found | Agrees with the reading. This is the narrower wording the first pass asked for |
| PARC: C-space accessibility by FFT convolution on voxels | Confirmed |
| PARC: A*/IDA* over Boolean plans | Confirmed across two papers: A* in the 2018 paper, IDA* in Harabin and Behandish 2022 |
| No distance-field CMM prior work was found | Nothing in the listed papers contradicts it. No further search was done |
<!-- context:end -->

## Connections
- [[Added after the second pass]] - `references` [EXTRACTED]
- [[Added by Claude (first pass)]] - `references` [EXTRACTED]
- [[Added by Claude, second pass (nine papers for the STEP-first plan)]] - `references` [EXTRACTED]
- [[Brief section 4, claim by claim confirmed, confirmed in part, or narrowed]] - `references` [EXTRACTED]
- [[Papers the brief expected to be local already]] - `references` [EXTRACTED]
- [[Priority A papers]] - `references` [EXTRACTED]
- [[Priority B papers]] - `references` [EXTRACTED]
- [[REFERENCES_1]] - `references` [EXTRACTED]
- [[ROADMAP]] - `references` [EXTRACTED]
- [[Reading list in priority A (read fully) and B (skim)]] - `references` [INFERRED]
- [[Reading split by phase Phase 1 papers read now, the rest when their phase begins]] - `references` [INFERRED]
- [[Reading-list rules own words only, the sign convention of each paper, read status, phase it matters for]] - `references` [EXTRACTED]
- [[Second pass (brief version 2) what was asked and what was done]] - `references` [EXTRACTED]
- [[Sign convention warning several papers use positive inside]] - `references` [EXTRACTED]
- [[referencesREADME]] - `references` [EXTRACTED]
- [[refsMISSING]] - `references` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Community_84