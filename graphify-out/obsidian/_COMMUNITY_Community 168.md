---
type: community
members: 68
---

# Community 168

**Members:** 68 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:
<!-- context:end -->

## Members
- [[A3 should B-spline edge curves be handled before P5 Recommendation yes]] - concept - docs/OPEN_QUESTIONS.md
- [[Bao, Shen, Wang 2025 Point Containment Queries on Trimmed Surfaces]] - paper - docs/refs/READING_LIST.md
- [[Bærentzen, Aanæs 2005 Signed Distance Computation Using the Angle Weighted Pseudonormal]] - paper - docs/refs/READING_LIST.md
- [[Checks at import every edge used twice, Euler characteristic, outward normals]] - concept - docs/ARCHITECTURE.md
- [[Closed-form foot points on plane, sphere, cylinder, cone and torus]] - concept - docs/ARCHITECTURE.md
- [[Closest point on an edge curve line and circle in closed form, ellipse by an interval-isolated quartic]] - concept - docs/ARCHITECTURE.md
- [[Distance classes (section 3.2) EXACT, LOWER BOUND, UNKNOWN per side, with a Lipschitz bound]] - concept - docs/ARCHITECTURE.md
- [[Distance classes per side EXACT, LOWER BOUND, UNKNOWN]] - concept - docs/PROJECT_BRIEF.md
- [[Distance to one trimmed face the interior term (foot points) and the boundary term (edges)]] - concept - docs/ARCHITECTURE.md
- [[E2 a hyperbola is one rational piece of degree 2 in s = tanh(u  2), a parabola one polynomial piece of degree 2; only add, subtract, multiply, divide and square root]] - rationale - docs/DECISIONS.md
- [[Entity groups and their treatment read, recognized for P5, unsupported, ignored by design]] - concept - docs/specs/P1.md
- [[Every result carries an error bound]] - rationale - docs/PROJECT_BRIEF.md
- [[F16 the Python bindings (P2 criterion 19) are not built in step 2]] - rationale - docs/DECISIONS.md
- [[Face hierarchy (a BVH per solid), nearest-first point query and ranges over a box]] - concept - docs/ARCHITECTURE.md
- [[Faces grouped into nested boxes, split at the median along the longer side, at most four faces per box]] - concept - docs/interactives/w04-bvh.html
- [[Faces that cannot be evaluated exactly yet are kept as bound-only faces with a certified bounding volume]] - rationale - docs/ARCHITECTURE.md
- [[Floating point (section 6.4) float64, no fast-math, outward rounding with nextafter, degenerate intervals]] - concept - docs/ARCHITECTURE.md
- [[GPU backend plan CUDA 12.x behind the compute-backend interface; Vulkan compute and SYCL are later candidates]] - rationale - docs/ENVIRONMENT.md
- [[Hook P1 and P2 engine facade, job context and command log exist from the first import; the project file has a schema version]] - concept - docs/PRODUCT_ROADMAP.md
- [[Hook P2 selections are stored as lists of PatchId, not as screen state]] - concept - docs/PRODUCT_ROADMAP.md
- [[Imported geometry B-rep face-set leaf with a face BVH and exact closest point on trimmed analytic faces]] - concept - docs/PROJECT_BRIEF.md
- [[In-trim test is a surface point inside the face Three-valued, decided along the surface's coordinate curves]] - concept - docs/ARCHITECTURE.md
- [[Interval arithmetic for bounds and culling, not sampled culling]] - rationale - docs/PROJECT_BRIEF.md
- [[Karras 2012 Maximizing Parallelism in the Construction of BVHs]] - paper - docs/refs/READING_LIST.md
- [[N10 the sign of an imported solid comes from the nearest face, edge or vertex; ray parity is the fallback]] - rationale - docs/DECISIONS.md
- [[N11 the tolerance of a file is measured at import and 2 x tau is part of every error bound]] - rationale - docs/DECISIONS.md
- [[N12 a face that cannot be evaluated exactly yet is kept as a bound-only face with a certified bounding volume]] - rationale - docs/DECISIONS.md
- [[N13 the in-trim test is three-valued (inside, outside, undecided), computed on intervals]] - rationale - docs/DECISIONS.md
- [[N1 the distance class is tracked per side (outside, inside), with a Lipschitz bound]] - rationale - docs/DECISIONS.md
- [[N3 intervals round outward with nextafter; the rounding mode is never changed]] - rationale - docs/DECISIONS.md
- [[N4 the CPU reference evaluates points as degenerate intervals]] - rationale - docs/DECISIONS.md
- [[N5 kernels use only correctly rounded operations]] - rationale - docs/DECISIONS.md
- [[N6 no fast-math and no fused multiply-add contraction, checked by a test]] - rationale - docs/DECISIONS.md
- [[N9 an imported solid is one leaf whose value is the exact distance to its trimmed faces]] - rationale - docs/DECISIONS.md
- [[Not in P2 spatial cache, GPU, display, B-spline evaluation, sweeps]] - concept - docs/specs/P2.md
- [[Numerics decisions (N1 to N14)]] - concept - docs/DECISIONS.md
- [[P2 criteria 13 and 14 special positions, and the fallback]] - concept - docs/specs/P2.md
- [[P2 criteria 20 and 21 determinism, and a clean build on both compilers]] - concept - docs/specs/P2.md
- [[P2 criteria 8 and 9 distance against closed forms and against brute force]] - concept - docs/specs/P2.md
- [[P2 criterion 10 the largest error bound on the test models is at most 1 nm (a target until measured)]] - concept - docs/specs/P2.md
- [[P2 criterion 11 the in-trim test against the slow method]] - concept - docs/specs/P2.md
- [[P2 criterion 12 face and instance identity equals the brute-force nearest face]] - concept - docs/specs/P2.md
- [[P2 criterion 15 file tolerance, the bound holds on perturbed models]] - concept - docs/specs/P2.md
- [[P2 criterion 16 bound-only faces never give a confident wrong answer]] - concept - docs/specs/P2.md
- [[P2 criterion 17 the hierarchy changes nothing, bit for bit]] - concept - docs/specs/P2.md
- [[P2 criterion 19 Python equals C++ bit for bit]] - concept - docs/specs/P2.md
- [[P2 criterion 22 on real files the normal rule agrees with ray parity]] - concept - docs/specs/P2.md
- [[P2 pass criteria (22 checks)]] - concept - docs/specs/P2.md
- [[P2 B-rep to field, CPU float64 reference]] - concept - docs/PROJECT_BRIEF.md
- [[P5 freeform faces (trimmed B-spline surfaces with certified lower bounds)]] - concept - docs/PROJECT_BRIEF.md
- [[Part 2a criteria 1 to 18 and 20 to 22 pass; 306 of 306 tests on each compiler at the full tier]] - concept - docs/reports/P2.md
- [[Pipeline importers, project, graph, compile to a program (flat tape), evaluator, spatial cache, queries]] - concept - docs/ARCHITECTURE.md
- [[Real files (criterion 22) 0 disagreements between the sign and the ray count]] - concept - docs/reports/P2.md
- [[Robust sign strategy for imported solids (pseudo-normals, winding numbers, or both)]] - concept - docs/PROJECT_BRIEF.md
- [[Sign from the nearest face, edge or vertex (angle-weighted pseudo-normals)]] - concept - docs/ARCHITECTURE.md
- [[Slimmed P2 criteria 1 to 18 and 22, no Python bindings]] - concept - docs/COST_PLAN.md
- [[Status early development; P1 and fg are done; the engine does not produce a field yet]] - concept - README.md
- [[The design in one page every solid is a field, and the graph of fields is the model]] - rationale - docs/ARCHITECTURE.md
- [[The error bound of a face-set result rounding + in-trim + file tolerance (2 x tau)]] - concept - docs/specs/P2.md
- [[The face-set leaf (section 4) an imported solid is one leaf with the exact distance to its trimmed faces]] - rationale - docs/ARCHITECTURE.md
- [[The face-set leaf is built in ten steps, each with its tests first]] - concept - docs/specs/P2.md
- [[The fourteen positions that needed approval]] - concept - docs/ARCHITECTURE.md
- [[The probe measures its distance to all five faces (four planes, one cylinder) and the smallest wins]] - concept - docs/interactives/w03-face-set.html
- [[The tolerance of the file is measured on import and 2 x tau is part of every error bound]] - rationale - docs/ARCHITECTURE.md
- [[Tolerance per part stated by the file against measured (the largest gap between pieces the file joins)]] - concept - apps/fg/view_page.html
- [[What the tests must show before the face set is relied on (section 4.11)]] - concept - docs/ARCHITECTURE.md
- [[Why small errors in the in-trim test are harmless delta is added to the error bound]] - rationale - docs/ARCHITECTURE.md
- [[specsP2]] - document - docs/specs/P2.md

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Community_168
SORT file.name ASC
```

## Connections to other communities
- 34 edges to [[_COMMUNITY_Community 2]]
- 20 edges to [[_COMMUNITY_Community 33]]
- 18 edges to [[_COMMUNITY_Community 204]]
- 18 edges to [[_COMMUNITY_Community 173]]
- 8 edges to [[_COMMUNITY_Community 16]]
- 8 edges to [[_COMMUNITY_Community 5]]
- 7 edges to [[_COMMUNITY_Community 84]]
- 5 edges to [[_COMMUNITY_Community 78]]
- 5 edges to [[_COMMUNITY_Community 3]]
- 4 edges to [[_COMMUNITY_Community 36]]
- 4 edges to [[_COMMUNITY_Community 47]]
- 3 edges to [[_COMMUNITY_Community 356]]
- 1 edge to [[_COMMUNITY_Community 61]]
- 1 edge to [[_COMMUNITY_Community 241]]
- 1 edge to [[_COMMUNITY_Community 88]]
- 1 edge to [[_COMMUNITY_Community 117]]
- 1 edge to [[_COMMUNITY_Community 276]]
- 1 edge to [[_COMMUNITY_Community 6]]
- 1 edge to [[_COMMUNITY_Real Files Tests]]
- 1 edge to [[_COMMUNITY_Community 12]]
- 1 edge to [[_COMMUNITY_Community 76]]
- 1 edge to [[_COMMUNITY_Community 294]]

## Top bridge nodes
- [[P2 B-rep to field, CPU float64 reference]] - degree 19, connects to 6 communities
- [[The fourteen positions that needed approval]] - degree 15, connects to 6 communities
- [[P5 freeform faces (trimmed B-spline surfaces with certified lower bounds)]] - degree 13, connects to 6 communities
- [[The face-set leaf (section 4) an imported solid is one leaf with the exact distance to its trimmed faces]] - degree 19, connects to 5 communities
- [[specsP2]] - degree 16, connects to 5 communities