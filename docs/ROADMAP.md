# Engineering roadmap

**Status: planned.** The owner gave these 22 items, their phases and their order on 2026-12-10
([DECISIONS.md](DECISIONS.md), U34). None is started. As for every plan item, the pass marks of
each are explained and confirmed before it starts, and it ends with a report of what was measured.

**Sign convention: NEGATIVE inside (union = min). Units: millimetres.**

Two labels are used on this page and in the [README](../README.md). They are never mixed:

- **Implemented & Measured**: built, with a test or a benchmark that was run. Each figure names its
  report.
- **Planned / Roadmap (Modelled, not yet measured)**: not built. A figure under this label is
  arithmetic or an estimate, and says which.

## How this fits the plan

The plan items of the [brief](PROJECT_BRIEF.md) keep their names: P0 to P6 and Gate 1 (Phase 1), C1
to C4 and gate G1 (Phase 2), M4 to M7 (Phase 3), Q1 to Q5 (Phase 4). The items here are numbered #1
to #22 and sit beside them. Each says which plan item it prepares or belongs with.

| Phase | Items | What they are for |
|---|---|---|
| 1 | #1 to #7 | Contracts and housekeeping that are cheap to fix now and costly once more depends on them |
| 1.5 (new) | #8 to #12 | After Gate 1 and before the cutting work of Phase 2: a live surface without a display mesh, inspection and DFM queries |
| 2 | #13 to #17 | With C1 to C4: calibrated tools, checking G-code before the machine runs it, integrals with bounds |
| 3 | #18 to #20 | Before M5 and M7: proofs about topology, exact distance through Boolean cuts, authoring in Python |
| 4 | #21, #22 | With Q1 to Q5: derivatives by parameter, certified exports |

Related pages: [PRODUCT_ROADMAP.md](PRODUCT_ROADMAP.md) (the breakdown of Phase 4 and what the
earlier phases must leave in place), [TASKS.md](TASKS.md) (status), [REFERENCES.md](REFERENCES.md)
(the prior art each item draws on), and [DECISIONS.md](DECISIONS.md), X1 to X8 (approaches that are
ruled out, so that later work does not bring them back). Where this roadmap goes beyond the brief
is listed [at the end](#where-this-roadmap-goes-beyond-the-brief).

## Overview

"Built today" is short for **Implemented & Measured**. The figures are under each item.

| # | Item | Phase | Belongs with | Of it, built today |
|---|---|---|---|---|
| 1 | Face ID and tool-role provenance record | 1 | P3, P4, then C1 to C3 and M7 | `PatchId` (node, face, instance) on every answer |
| 2 | Local-frame float32 precision guard | 1 | P3 | bricks in the frame of their own cell, with an error bound per cell |
| 3 | Directed rounding behind a trait, and Linux CI | 1 | P0, P3 | outward rounding by `nextafter` on the processor |
| 4 | Seam-free canonical primitives | 1 | P2, M7 | fingerprints that ignore seams, position and orientation |
| 5 | `.shape.json` frozen as a wire format | 1 | P2 (step 2b) | the shape file, version 1, deterministic |
| 6 | Field certification apart from process data and motion | 1 | C1 to C3, Q2 | the layering of the modules, checked in the build |
| 7 | Onboarding and reproducibility | 1 | P0 | build scripts, generated test models, example shape files |
| 8 | Live surface without a mesh: Plan A against Plan B | 1.5 | P4 | a mesh drawn by the engine, clicks cast through the field |
| 9 | Scan read-outs by status, coverage per face | 1.5 | P4, Q5 | the map from an STL scan to the part |
| 10 | Curvature on the winning leaf, crease checks by Face ID | 1.5 | C4, M7 | gradient and face on every answer |
| 11 | Relations between bodies, DFM queries | 1.5 | Q2, Q5 | least clearance of a tool against part and fixture |
| 12 | Dual contouring with sharp edges from Face IDs | 1.5 | M7 meshing | dual contouring, checked against the field |
| 13 | Calibrated tool twin with two envelopes | 2 | C3, Q2.2 | tools as sets of balls, in simulations |
| 14 | G-code certifier before cycle start | 2 | C3, Q3.3 | nothing |
| 15 | Cutter offsets by support functions | 2 | C4 | nothing |
| 16 | Integrals with bounds | 2 | C3, M7 | nothing |
| 17 | Tools that do not spin, and force per flute | 2 | C3 and later | nothing |
| 18 | Interval gradients | 3 | before M5 | value ranges over boxes |
| 19 | Exact distance through Boolean cuts | 3 | before M5 and M7 | exact for designs without offsets, by a table of faces and edges |
| 20 | Python authoring layer | 3 | M7 | Python loads parts and runs simulations |
| 21 | Derivatives by parameter, boundary integrals | 4 | Q5, Q2 | named parameters, many versions in one call |
| 22 | Meshes with a certified tolerance, selective STEP export | 4 | Q1, Q4 | display meshes checked against the field |

## Phase 1: foundations, contracts and repository readiness

The owner decided on 2026-12-10 that #1 to #7 run in Phase 1, before the Gate 1 review
([DECISIONS.md](DECISIONS.md), U36). What each item still needs from the owner is in
[OPEN_QUESTIONS.md](OPEN_QUESTIONS.md), B17.

### #1. Face ID and tool-role provenance record

- **Planned / Roadmap (Modelled, not yet measured):** one fixed-size provenance record replaces the
  flat face and instance integers in the answers of the processor and the GPU, in the brick caches
  and in the payloads of `fg_service`. It is the tuple `(surface_role, op_id, parent_a, parent_b)`,
  aligned to 16 bytes. Values of `surface_role` are reserved now, so that later phases do not break
  the binary interface: original CAD faces, swept cuts (Phase 2), blends (M7), and the zones of a
  tool assembly, `CUTTING_FLUTE`, `NON_CENTER_CORE`, `NECK_RELIEF`, `SHANK` and `HOLDER_TAPER`.
- **Implemented & Measured:** every answer carries a `PatchId` of 16 bytes: `node` (64 bits),
  `face` (32) and `instance` (32) (`include/fieldgeom/eval/evaluator.h`;
  [ARCHITECTURE.md](ARCHITECTURE.md), section 9). For an imported solid the face is the STEP face
  and the instance is the assembly occurrence. Ids are never given out twice. Step 2 criterion 12,
  face and occurrence identity, passes: the nearest face at between 2,480 and 100,000 points per
  test model, and 37,391 occurrences in each assembly file ([reports/P2.md](reports/P2.md)). There
  is no role, no operation id and no parent yet.
- **How it would be checked (proposal):** a test pins the size, the alignment and every reserved
  value. An id of every role goes through the processor, the GPU, the cache and the service and
  comes back with the same bits. Shape files and selections written before the change still
  resolve.
- **Open:** the widths of the four fields, and how today's `node`, `face` and `instance` map into
  them. Saved selections and the service protocol will hold whatever is chosen, so this is settled
  in the item's own spec and confirmed first.

### #2. Local-frame float32 precision guard

- **Planned / Roadmap (Modelled, not yet measured):** a query point is moved into the frame of its
  brick or of its primitive before any float32 coordinate is squared, in quadrics and in B-splines.
  The certified bound is widened by the rounding of that move. The check is a translation test: the
  same part and the same points, moved by +2,000 mm.
- **Implemented & Measured:** the bricks of an imported solid hold its faces, edges and corners
  relative to the centre of their own cell, and each cell carries an error bound worked out in
  float64 ([ARCHITECTURE.md](ARCHITECTURE.md), section 7.5; [DECISIONS.md](DECISIONS.md), G2 and
  G3). On five public parts the largest stated error is 0.00065 mm, the largest difference from the
  reference 0.00005 mm, and 0 of 2,000,000 checked points are wrong
  ([reports/STEP4.md](reports/STEP4.md)). Near freeform faces the widest bound is 0.000334 mm
  ([specs/FREEFORM_GPU.md](specs/FREEFORM_GPU.md), mark F2). For tool motions the bound is allowed
  to grow with distance, to 0.001 mm at 100 mm (G20). No test moves a part far from the origin.
- **Why it matters (arithmetic, not a measurement):** float32 numbers between 1,024 and 2,048 are
  0.00012 mm apart, and 0.00024 mm apart above 2,048. A point whose three coordinates are rounded
  there, before it is moved into a local frame, is off by up to 0.00011 mm below 2,048 mm and
  0.00021 mm above it. That is a sixth to a third of the 0.00065 mm that the bricks state today.
- **How it would be checked (proposal):** at +2,000 mm along each axis every answer stays within
  its stated bound of the unmoved answer, no bound understates the difference from the float64
  reference, and a status changes only where the bound says so.

### #3. Directed rounding behind a trait, and Linux CI

- **Planned / Roadmap (Modelled, not yet measured):** CUDA's arithmetic with a chosen rounding
  direction (`__fadd_rd`, `__fmul_ru` and the like) goes behind one portable header trait,
  `IntervalMath`. Targets without CUDA fall back to a step of one unit in the last place with
  `nextafter`. A headless Linux preset for Clang and CMake runs in CI.
- **Implemented & Measured:** on the processor, `Interval` rounds outward with `nextafter` and
  never changes the rounding mode ([DECISIONS.md](DECISIONS.md), N3). The largest error bound of
  the float64 reference on the test models is 1.87e-12 mm ([reports/P2.md](reports/P2.md)). The GPU
  code uses no directed-rounding intrinsic today (searched on 2026-12-10). Its bounds come from one
  float32 kernel that gives the same bits on the GPU and on the processor, with an error budget per
  cell worked out in float64 (G1, G3, G11), and they are tested against the reference. The build
  has two presets, MSVC and clang-cl, both on Windows. There is no CI.
- **How it would be checked (proposal):** on a seeded property test the two implementations of the
  trait enclose the same exact results, and the fallback is never narrower than the true result and
  at most one unit in the last place wider per operation. The Linux job builds without a GPU, which
  the build already allows (G9), and runs the unit tests.
- **Open:** which CI service. Sample files are never in the repository, so nothing private can
  reach it.

### #4. Seam-free, coordinate-invariant canonical primitives

- **Planned / Roadmap (Modelled, not yet measured):** every canonical primitive is defined by what
  does not depend on a coordinate system: centre, axis, radius, normal. A closed curve or surface
  has no arbitrary seam in its canonical form.
- **Implemented & Measured:** the kernels compare angles through sines and cosines taken from
  coordinates and never through inverse trigonometric functions
  ([ARCHITECTURE.md](ARCHITECTURE.md), section 6.4). The fingerprint of a part ignores seams, the
  order in the file and its unit, and stays the same when the part is moved or turned: all four of
  its marks pass ([reports/FINGERPRINT.md](reports/FINGERPRINT.md);
  [DECISIONS.md](DECISIONS.md), G21 to G24). In STEP input the seams are those the file writes, and
  the reader handles them case by case. One such case gave 31 wrong sides on a public file before
  it was fixed (E9).
- **How it would be checked (proposal):** the same solid written with its seams in other places and
  in other frames gives the same answers and the same fingerprint.

### #5. `.shape.json` frozen as a flat, versioned wire format

- **Planned / Roadmap (Modelled, not yet measured):** `.shape.json` is locked as a compiled wire
  format with a `schema_version`: flat, acyclic and deterministic, in the way SPIR-V is for
  shaders. It gives scripts, optimisers and automated verifiers an explicit status for bounds and
  certainty.
- **Implemented & Measured:** the shape file of step 2b is one fixed JSON form: version, units,
  root, parameters, then the nodes by increasing id, with datums and features beside them
  ([DECISIONS.md](DECISIONS.md), H1 to H10, L1). The same shape gives the same bytes, a number is
  written in the shortest form that reads back to the same float64, and the reader refuses
  everything it does not know. Of 20,000 copies with one random damage, 19,645 were refused and 355
  read as a whole shape, 211 of them a different one (H8). Criteria 23 and 24 pass
  ([reports/P2.md](reports/P2.md)).
- **What is missing for "frozen":** a published schema, a promise about which later versions read
  which files, and profiles and revolves, which the format reserves and does not accept yet.
- **Open:** the member that holds the version is `fieldgeom_shape` today, and renaming it to
  `schema_version` is a change of format. Status lives in the answers today
  (certified, bound-only, unknown). What the file itself should say about it, for example the
  distance class of each node, is decided in the item's spec.

### #6. Field certification apart from process data and trajectory kinematics

- **Planned / Roadmap (Modelled, not yet measured):** evaluating distances and intervals in space
  stays separate from manufacturing context (`op_id`, tool axes, scan tolerances) and from the time
  derivatives of CNC motion (`v`, `a`, `j`, `s`).
- **Implemented & Measured:** the modules are layered, the graph is pure data, and the build checks
  the layering ([ARCHITECTURE.md](ARCHITECTURE.md), section 2). A simulation takes the places of
  the tool tip and returns clearances. No module holds speeds or accelerations.
- **How it would be checked (proposal):** the layering check also refuses any process or motion
  type in `prim`, `brep`, `eval` and `cache`. An `op_id` travels only inside the provenance record
  of #1, as a number the evaluator does not interpret.

### #7. Repository onboarding and reproducibility

- **Planned / Roadmap (Modelled, not yet measured):** a compact `.shape.json` with a Python snippet
  in the README, an explicit `LICENSE`, and a helper script with checksums that fetches the public
  STEP files the measurements use.
- **Implemented & Measured:** one build script, generated test models and 30 shape files are in the
  repository, seven of them examples in `tests/data/shape`, and the README shows the commands. The public files are never committed:
  1,588 at step 2 (1,493 of the BenchCAD edit set, 33 NIST, 58 SolidCraft, 4 STEPcode) and 1,595 in
  the census of P6 ([reports/P2.md](reports/P2.md), [reports/P6.md](reports/P6.md)). There is no
  licence file ([DECISIONS.md](DECISIONS.md), U13).
- **Open:** which licence is the owner's decision, and the owner set it aside on 2026-12-10
  ([DECISIONS.md](DECISIONS.md), U37; [OPEN_QUESTIONS.md](OPEN_QUESTIONS.md), C9). No `LICENSE` is
  added until then, and the rest of this item does not wait for it. The
  script would fetch each set from its own source and redistribute nothing. The terms of each
  source are checked first. For the STEPcode files none are stated (P9).

## Phase 1.5: live surface without a mesh, inspection and DFM

New. It sits between Gate 1 and Phase 2.

### #8. Zero-mesh live surface: Plan A against Plan B

- **Planned / Roadmap (Modelled, not yet measured):** display meshes leave interactive viewing and
  live edits. Two plans are measured against each other on the same GPU:
  - **Plan A, direct field:** nothing is kept between views. Empty space is skipped with an
    occupancy structure, and each view is evaluated from the field: exact ray spans for planes and
    quadrics, and interval evaluation elsewhere.
  - **Plan B, surface witnesses:** a cache in object space holds
    `(position_3d, normal_3d, face_id, certitude/footprint)` for points of the surface. The page
    turns and cuts them at once. After an edit `fg_service` refills only the boxes that changed,
    `AABB_old U AABB_new`, and the regions that come into view.

  Both are run on two cases: a hole dragged across the edge of a drilled plate until it breaks out
  (time from the edit to the picture), and a freeform spring (gaps between coils seen at a grazing
  angle).
- **Implemented & Measured:** the picture is a triangle mesh that the engine draws from the field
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

  A parameter can be changed from the command line (`--set`) and from Python, not in the viewer.
- **How it would be checked (proposal):** edit-to-picture time on the drag. On the spring no gap is
  closed or opened wrongly, judged against certified probes along the outline. Memory on the GPU.
  The targets are set with the owner.
- **Open (our note):** where Plan A is evaluated. In the engine, every view still has to reach the
  page: colour alone is 0.50 GB a second at 1080p and 60 Hz, by the arithmetic of X1. In the page,
  it would be a second evaluator in float32, which V1 decided against. The shootout has to settle
  it.
- **Draws on:** Roth 1982, BRL-CAD, Keeter 2020, Hart 1996, Knoll 2009, Müller 2022, Huang 2024
  ([REFERENCES.md](REFERENCES.md)). Ruled out: warping depth images ([DECISIONS.md](DECISIONS.md),
  X1).

### #9. Scan read-outs by status, and coverage per face in both directions

- **Planned / Roadmap (Modelled, not yet measured):** heat maps and headline numbers keep certified
  deviations apart from samples where the field only gives a lower bound. A second pass runs the
  other way, from each CAD face to the scan, and reports how much of every `Face ID` the scan
  covers. A face with 0% is flagged: a boss that is missing, or a place the scanner did not see.
- **Implemented & Measured:** the viewer compares an STL scan with the part. Steps of +0.1 and
  -0.1 mm put into a scan of a test box show as +0.1 and -0.1 mm, within 0.001 mm
  ([reports/P4.md](reports/P4.md), mark 47). The map looks from the scan to the part only, so a
  piece that is missing from the scan shows only as a gap. How the map shows points whose distance
  is only a bound was not looked up for this page.
- **How it would be checked (proposal):** a scan of a test part with one boss removed reports that
  boss's faces at 0%. A scan with a known step reports it under "certified" only where the status
  is certified.

### #10. Principal curvature on the winning leaf, and crease checks by Face ID

- **Planned / Roadmap (Modelled, not yet measured):** the principal curvatures `k1` and `k2` are
  read in closed form on the analytic leaf that wins. A local second-order jet is worked out only
  on demand, at hit points on blends and NURBS. Where the `Face ID` changes, the dihedral angle is
  checked, so a sharp concave pocket corner of 90 degrees, where the curvature of both faces is
  zero, is caught together with tight smooth fillets.
- **Implemented & Measured:** every answer has the gradient of the winning leaf and its face. No
  curvature is computed anywhere.
- **How it would be checked (proposal):** closed-form values against the known radii of the
  generated test models. Every concave edge of a test pocket is reported with its angle.
- **Ruled out:** Hessians carried through the whole tree, third derivatives, and hole checks by
  integrating curvature ([DECISIONS.md](DECISIONS.md), X4 to X6).

### #11. Relations between bodies, and DFM queries

- **Planned / Roadmap (Modelled, not yet measured):** certified bounds on clearance and
  interference between a part and its fixture, local wall thickness between opposite faces, the
  radius of internal corners against an endmill, and maps of what a setup can reach, including
  undercuts, from rays in a cone. All are built on the queries of Phase 1.
- **Implemented & Measured:** a simulation returns the least clearance of a tool against part and
  fixture, with its bound: 837 versions of a design a second with 100 motions each on a simple
  block, 209 on a milled test part ([reports/SIMULATE.md](reports/SIMULATE.md)). The tool is a set
  of balls ([DECISIONS.md](DECISIONS.md), G18, G36). Wall thickness, corner radius and reach are
  not built.
- **Note:** where two parts touch, the engine certifies nothing and says so (bound-only). A
  clearance of zero is therefore reported as a bound, not as a number.

### #12. Dual contouring with sharp edges from Face IDs (for utility and export meshes only)

- **Planned / Roadmap (Modelled, not yet measured):** where a triangle mesh is asked for, a cell
  whose corners lie on different `Face ID`s gets its vertex from the intersection of the analytic
  tangent planes of those faces. Creases are no longer guessed from a threshold on normals. After
  #8 a mesh is an export, not the display.
- **Implemented & Measured:** the display mesh is dual contouring on an octree that is refined by
  the smooth pieces of the shape and checked against the field while it is made
  ([DECISIONS.md](DECISIONS.md), V2 and V3). Its triangles carry patch ids. What it costs is under
  #8.
- **Draws on:** Ju 2002 ([REFERENCES.md](REFERENCES.md)).

## Phase 2: calibrated CAM for the shop floor, tool twins and integrals

With C1 to C4. Nothing of #14 to #17 is built.

### #13. Calibrated tool twin with two envelopes

- **Planned / Roadmap (Modelled, not yet measured):** when a vendor's STEP of a tool and its holder
  is imported, the fluted 3D geometry is spun about the spindle axis `Z` and projected to 2D masks
  in `(r, z)`, one for what cuts and one for what does not. The raw helical flutes and clamp screws
  are never subtracted from the stock of a spinning tool ([DECISIONS.md](DECISIONS.md), X2). The
  gauge length `Z` and the cutting contour are then joined with, or replaced by, a presetter's
  optical or laser scan of the real tool (for example a DXF silhouette from a ZOLLER »smile«, or an
  ISO 13399 profile), with radial runout as an interval `[r_min(z), r_max(z)]`.
- **Implemented & Measured:** in simulations a tool is a set of balls. A ball-nosed tip is exact,
  and a holder is covered by balls up to 1.5 mm too large ([DECISIONS.md](DECISIONS.md), G36). The
  brief already plans the tool as a revolved profile (C3). No tool file and no presetter data is
  read.
- **Open:** sample data from the owner, a vendor tool STEP and a presetter export. Both would be
  private files and stay on this computer. A DXF reader is a new importer. What presetters export
  has not been checked against a real file.

### #14. G-code certifier before cycle start, with crash attribution

- **Planned / Roadmap (Modelled, not yet measured):** the calibrated tool assembly, widened by its
  runout, is swept over the stock and the fixture before the program runs on the machine. The
  result certifies the clearance of holder and shank, catches a plunge with the dead centre of a
  tool that does not cut there (`NON_CENTER_CORE`), and shows where a reground diameter or a worn
  corner moves a datum out of tolerance. Every finding names the zone of the tool and the move.
- **Depends on:** C1 to C3 (sweeps and the G-code reader), #1 (roles) and #13 (the tool).

### #15. Cutter offsets for general cutters, by convex support functions

- **Planned / Roadmap (Modelled, not yet measured):** closed-form tangent cutter locations (`CL`)
  for any convex `(r, z)` profile, flat, bull-nose, barrel or circle-segment, and tapered, from the
  first derivative of the surface, `grad f`. For barrel cutters the flank is matched to the
  curvature from #10. Every location is then checked globally against the field of the part, which
  removes gouges in concave corners.
- **Depends on:** C4, #10 and #13.

### #16. CAD and CAM integrals with bounds

- **Planned / Roadmap (Modelled, not yet measured):** volume, removed stock, mass and inertia from
  an octree pruned by intervals, with the divergence theorem. A cell that is certainly inside is
  integrated in closed form, so there is no voxel or sampling noise. Cells that the surface passes
  through set the width of the bound, and refining them narrows it. Cutter engagement and removal
  rate come from 1D rays and arcs along the cutter's envelope against the stock field. The motion
  planner, not the field engine (#6), couples curvature to the S-curve of a move (`v`, `a`, `j`,
  `s`) through `a_n = k_n * v^2`.
- **Depends on:** C2 and C3 for removed stock, and #10 for curvature.

### #17. Tools that do not spin, and force waves per flute

- **Planned / Roadmap (Modelled, not yet measured):** the raw 3D solid of a vendor tool is kept
  beside its spun `(r, z)` twin. It is used for operations where the tool does not spin: touch
  probes, broaching, and the oriented retract of a boring bar (`G76`, `G87`). It is also used for
  integrals of one flute against the stock over one revolution, which give the cutting force
  `F(t)`, the deflection of thin walls and chatter.
- **Beyond the brief:** the second half is cutting physics. Brief section 6 lists force and wear
  physics as not planned, and U29 of 2026-12-07 keeps them out "for now". It is on this roadmap as
  the owner's later word and is asked back before anything starts
  ([OPEN_QUESTIONS.md](OPEN_QUESTIONS.md), C8).

## Phase 3: proofs about topology, exact distance through cuts, modelling in code

Before M5 and M7.

### #18. Interval-valued gradients for topological certification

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

### #20. Composable Python layer: geometry as code

- **Planned / Roadmap (Modelled, not yet measured):** `python/` grows into an authoring layer with
  reusable sub-assemblies, constraints on parameters and bindings to processes. It compiles
  deterministically to the `.shape.json` of #5.
- **Implemented & Measured:** the Python package loads parts, asks distances and runs simulations
  through a small C interface with ctypes and NumPy ([DECISIONS.md](DECISIONS.md), G34;
  [reports/SIMULATE.md](reports/SIMULATE.md)). It does not write shapes. A shape file is written by
  hand or by a tool.
- **How it would be checked (proposal):** the same script gives the same bytes on every run and
  platform.

## Phase 4: sensitivities, boundary integrals and certified exports

With Q1 to Q5.

### #21. Derivatives by parameter, and Reynolds transport boundary integrals

- **Planned / Roadmap (Modelled, not yet measured):** derivatives with respect to the parameters
  of a shape, `df / dtheta`, are carried separately from the gradient in space, `grad_x f`. They
  drive the inverse fitting of Q5: the real diameter of a machined hole, a tool-wear offset or the
  tilt of an axis, solved from a cloud of scan points. They also give boundary integrals on `f = 0`
  by the Reynolds transport theorem, `d/dtheta` of `int g dV`, without the bias of a smoothed step,
  for optimising mass, wall thickness and toolpaths.
- **Implemented & Measured:** parameters have names and can be changed by command. 1,000 versions
  of a design are evaluated in one call from Python ([reports/SIMULATE.md](reports/SIMULATE.md)).
  No derivative with respect to a parameter is computed.
- **Draws on:** Fayolle and Maltsev 2025 ([REFERENCES.md](REFERENCES.md)).

### #22. Meshes with a certified tolerance, and selective analytic STEP export

- **Planned / Roadmap (Modelled, not yet measured):** 3MF and STL meshes with a bound on their
  Hausdorff distance from the field, grouped by `Face ID`. For STEP, the trimmed loops of analytic
  B-rep faces are rebuilt at export time by tracing the curves where fields meet (M5). Fields stay
  the only kernel inside.
- **Implemented & Measured:** the display mesh is checked against the field while it is made, and
  what is beyond its tolerance is drawn striped and counted ([DECISIONS.md](DECISIONS.md), V3). The
  engine reads STL and writes neither meshes for export nor STEP. For a design it already works out
  a read-only table of faces, edges and corners (U33).
- **Beyond the brief:** section 6 lists STEP export as not planned, and
  [PRODUCT_ROADMAP.md](PRODUCT_ROADMAP.md) says a design cannot leave as STEP. This item changes
  that for Phase 4 and is asked back before anything starts
  ([OPEN_QUESTIONS.md](OPEN_QUESTIONS.md), C8). The rule against a B-rep modelling kernel is not
  touched: nothing is modelled on the loops, they are written and forgotten.
- **How it would be checked (proposal):** the bound of a mesh is certified by the field in both
  directions. An exported STEP file, read back by our own reader, gives the same field within the
  stated bound, and an outside kernel reads it in tests.

## Where this roadmap goes beyond the brief

| Point | The brief or an earlier decision | This roadmap | Standing |
|---|---|---|---|
| STEP export | Brief section 6: not planned at all. [PRODUCT_ROADMAP.md](PRODUCT_ROADMAP.md), section 2. [OPEN_QUESTIONS.md](OPEN_QUESTIONS.md), C2 | #22: selective analytic STEP export in Phase 4 | Taken as the owner's later word. Asked back in C8 |
| Cutting force, deflection, chatter | Brief section 6: force and wear physics not planned. U29: out for now, can be added later | #17: force per flute, thin-wall deflection and chatter in Phase 2 | Asked back in C8 |
| A phase between Gate 1 and Phase 2 | Brief section 5: Phase 2 follows Gate 1 | Phase 1.5, #8 to #12 | New |
| Items #1 to #7 before Gate 1 | Brief section 9: Gate 1 follows P6 | #1 to #7 run in Phase 1 | Decided by the owner on 2026-12-10 (U36) |
| A licence | U13: no licence yet | #7: an explicit `LICENSE` | Set aside by the owner on 2026-12-10 (U37, C9) |
| Linux and CI | T2: MSVC and clang-cl on Windows | #3: a headless Linux preset and CI | New |
| Tool geometry | Brief section 3: a tool is a revolved 2D profile | #13 keeps that for spinning tools. #17 adds the raw 3D solid for tools that do not spin | Consistent |
| B-rep kernel | Brief section 2: no B-rep modelling kernel | Unchanged. #22 rebuilds loops only at export | Consistent. U33 draws the same line |

## What is ruled out

Recorded in [DECISIONS.md](DECISIONS.md), X1 to X8, and summarised in
[ARCHITECTURE.md](ARCHITECTURE.md), section 17: warping depth images for the live view, subtracting
a raw fluted tool, sphere tracing made safe by a gradient at one point, Hessians through the whole
tree, third derivatives of the field, hole checks by integrating curvature, voxel integrals with a
smoothed step, and neural weights in the kernel.
