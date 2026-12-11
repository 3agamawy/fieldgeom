---
type: community
members: 106
---

# Community 168

**Members:** 106 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:
<!-- context:end -->

## Members
- [[A3 should B-spline edge curves be handled before P5 Recommendation yes]] - concept - docs/OPEN_QUESTIONS.md
- [[Assemblies a union of Transform nodes over shared FaceSet nodes; touching parts report bound-only]] - concept - docs/ARCHITECTURE.md
- [[B1 CUDA Toolkit install, before P3]] - concept - docs/OPEN_QUESTIONS.md
- [[Bao, Shen, Wang 2025 Point Containment Queries on Trimmed Surfaces]] - paper - docs/refs/READING_LIST.md
- [[Bærentzen, Aanæs 2005 Signed Distance Computation Using the Angle Weighted Pseudonormal]] - paper - docs/refs/READING_LIST.md
- [[CPU float64 reference first; the GPU must match it within the stated bound]] - rationale - docs/PROJECT_BRIEF.md
- [[CUDA must be a 12.x release 12.6 Update 1 or 2 fits the installed driver 560.94]] - rationale - docs/ENVIRONMENT.md
- [[CertifyExact a failed check escalates to a branch-and-bound closest-point search]] - concept - docs/ARCHITECTURE.md
- [[Checks at import every edge used twice, Euler characteristic, outward normals]] - concept - docs/ARCHITECTURE.md
- [[Closed-form foot points on plane, sphere, cylinder, cone and torus]] - concept - docs/ARCHITECTURE.md
- [[Closest point on an edge curve line and circle in closed form, ellipse by an interval-isolated quartic]] - concept - docs/ARCHITECTURE.md
- [[Compute backends (section 11) the CPU reference is the definition of correct; CUDA must match it within the bound]] - rationale - docs/ARCHITECTURE.md
- [[Considered and not taken converting a B-rep to a Boolean expression]] - rationale - docs/ARCHITECTURE.md
- [[Decisions inside the P2 spec that the user may change sign method, B-spline edge curves, inside-out shells, contacts]] - concept - docs/specs/P2.md
- [[Development machine Windows 10, i7-8700K (6 cores), 16 GB RAM, GTX 1080 with 8 GB]] - concept - docs/ENVIRONMENT.md
- [[Distance classes (section 3.2) EXACT, LOWER BOUND, UNKNOWN per side, with a Lipschitz bound]] - concept - docs/ARCHITECTURE.md
- [[Distance classes per side EXACT, LOWER BOUND, UNKNOWN]] - concept - docs/PROJECT_BRIEF.md
- [[Distance to one trimmed face the interior term (foot points) and the boundary term (edges)]] - concept - docs/ARCHITECTURE.md
- [[Entity groups and their treatment read, recognized for P5, unsupported, ignored by design]] - concept - docs/specs/P1.md
- [[Evaluation API (section 6) Sample with value, error_bound, gradient, PatchId and Status]] - concept - docs/ARCHITECTURE.md
- [[Evaluation API value, gradient, error_bound, patch_id and status (certified, bound-only, unknown)]] - concept - docs/PROJECT_BRIEF.md
- [[Every result carries an error bound]] - rationale - docs/PROJECT_BRIEF.md
- [[F16 the Python bindings (P2 criterion 19) are not built in step 2]] - rationale - docs/DECISIONS.md
- [[Face hierarchy (a BVH per solid), nearest-first point query and ranges over a box]] - concept - docs/ARCHITECTURE.md
- [[Faces grouped into nested boxes, split at the median along the longer side, at most four faces per box]] - concept - docs/interactives/w04-bvh.html
- [[Faces that cannot be evaluated exactly yet are kept as bound-only faces with a certified bounding volume]] - rationale - docs/ARCHITECTURE.md
- [[Floating point (section 6.4) float64, no fast-math, outward rounding with nextafter, degenerate intervals]] - concept - docs/ARCHITECTURE.md
- [[From graph to program (section 5) compile gives an immutable program of leaves and a tape]] - concept - docs/ARCHITECTURE.md
- [[GPU backend plan CUDA 12.x behind the compute-backend interface; Vulkan compute and SYCL are later candidates]] - rationale - docs/ENVIRONMENT.md
- [[GPU bricks and local frames (P3) data is re-expressed relative to the brick origin in float64, then rounded to FP32]] - concept - docs/ARCHITECTURE.md
- [[Hook P1 and P2 engine facade, job context and command log exist from the first import; the project file has a schema version]] - concept - docs/PRODUCT_ROADMAP.md
- [[Hook P2 selections are stored as lists of PatchId, not as screen state]] - concept - docs/PRODUCT_ROADMAP.md
- [[Imported geometry B-rep face-set leaf with a face BVH and exact closest point on trimmed analytic faces]] - concept - docs/PROJECT_BRIEF.md
- [[In-trim test is a surface point inside the face Three-valued, decided along the surface's coordinate curves]] - concept - docs/ARCHITECTURE.md
- [[Interval arithmetic for bounds and culling, not sampled culling]] - rationale - docs/PROJECT_BRIEF.md
- [[Karras 2012 Maximizing Parallelism in the Construction of BVHs]] - paper - docs/refs/READING_LIST.md
- [[Layer 3 building and checking the B-rep (topology and geometry checks, measured tolerance, assembly tree)]] - concept - docs/specs/P1.md
- [[Leaf-level instructions the tape is made of whole leaves, not arithmetic]] - rationale - docs/ARCHITECTURE.md
- [[Local coordinate frame per brick for FP32 precision on the GPU]] - rationale - docs/PROJECT_BRIEF.md
- [[MinRange and MaxRange take a contiguous run of leaves (assembly occurrences, stock moves)]] - concept - docs/ARCHITECTURE.md
- [[N10 the sign of an imported solid comes from the nearest face, edge or vertex; ray parity is the fallback]] - rationale - docs/DECISIONS.md
- [[N11 the tolerance of a file is measured at import and 2 x tau is part of every error bound]] - rationale - docs/DECISIONS.md
- [[N12 a face that cannot be evaluated exactly yet is kept as a bound-only face with a certified bounding volume]] - rationale - docs/DECISIONS.md
- [[N13 the in-trim test is three-valued (inside, outside, undecided), computed on intervals]] - rationale - docs/DECISIONS.md
- [[N1 the distance class is tracked per side (outside, inside), with a Lipschitz bound]] - rationale - docs/DECISIONS.md
- [[N2 tape instructions are whole primitives, not arithmetic operations]] - rationale - docs/DECISIONS.md
- [[N3 intervals round outward with nextafter; the rounding mode is never changed]] - rationale - docs/DECISIONS.md
- [[N4 the CPU reference evaluates points as degenerate intervals]] - rationale - docs/DECISIONS.md
- [[N5 kernels use only correctly rounded operations]] - rationale - docs/DECISIONS.md
- [[N6 no fast-math and no fused multiply-add contraction, checked by a test]] - rationale - docs/DECISIONS.md
- [[N8 the GPU backend is CUDA 12.x behind the backend interface]] - rationale - docs/DECISIONS.md
- [[N9 an imported solid is one leaf whose value is the exact distance to its trimmed faces]] - rationale - docs/DECISIONS.md
- [[Not in P2 spatial cache, GPU, display, B-spline evaluation, sweeps]] - concept - docs/specs/P2.md
- [[Numerics decisions (N1 to N14)]] - concept - docs/DECISIONS.md
- [[One interface for every leaf leaf_eval and leaf_range]] - rationale - docs/ARCHITECTURE.md
- [[P2 criteria 1 to 6 (foundation) intervals enclose, kernels, lower bound, declared classes, Booleans and offsets, witness check]] - concept - docs/specs/P2.md
- [[P2 criteria 13 and 14 special positions, and the fallback]] - concept - docs/specs/P2.md
- [[P2 criteria 20 and 21 determinism, and a clean build on both compilers]] - concept - docs/specs/P2.md
- [[P2 criteria 8 and 9 distance against closed forms and against brute force]] - concept - docs/specs/P2.md
- [[P2 criterion 10 the largest error bound on the test models is at most 1 nm (a target until measured)]] - concept - docs/specs/P2.md
- [[P2 criterion 11 the in-trim test against the slow method]] - concept - docs/specs/P2.md
- [[P2 criterion 15 file tolerance, the bound holds on perturbed models]] - concept - docs/specs/P2.md
- [[P2 criterion 16 bound-only faces never give a confident wrong answer]] - concept - docs/specs/P2.md
- [[P2 criterion 17 the hierarchy changes nothing, bit for bit]] - concept - docs/specs/P2.md
- [[P2 criterion 18 assemblies, with contacts reported as bound-only]] - concept - docs/specs/P2.md
- [[P2 criterion 19 Python equals C++ bit for bit]] - concept - docs/specs/P2.md
- [[P2 criterion 22 on real files the normal rule agrees with ray parity]] - concept - docs/specs/P2.md
- [[P2 goal turn the B-rep data into a signed distance field on the CPU in float64, with a rigorous error bound, identity and status]] - concept - docs/specs/P2.md
- [[P2 pass criteria (22 checks)]] - concept - docs/specs/P2.md
- [[P2 B-rep to field, CPU float64 reference]] - concept - docs/PROJECT_BRIEF.md
- [[P3 GPU evaluation]] - concept - docs/PROJECT_BRIEF.md
- [[P5 freeform faces (trimmed B-spline surfaces with certified lower bounds)]] - concept - docs/PROJECT_BRIEF.md
- [[Part 2a criteria 1 to 18 and 20 to 22 pass; 306 of 306 tests on each compiler at the full tier]] - concept - docs/reports/P2.md
- [[Pipeline importers, project, graph, compile to a program (flat tape), evaluator, spatial cache, queries]] - concept - docs/ARCHITECTURE.md
- [[Python 3.12.0 (py launcher), 3.10, and Miniconda 3.11.4 first on PATH]] - concept - docs/ENVIRONMENT.md
- [[Q1.5 Imported parts as a base feature]] - concept - docs/PRODUCT_ROADMAP.md
- [[Ranges (section 6.3) the leaf's own range intersected with the centre value plus or minus the rate bound]] - concept - docs/ARCHITECTURE.md
- [[Real files (criterion 22) 0 disagreements between the sign and the ray count]] - concept - docs/reports/P2.md
- [[Robust sign strategy for imported solids (pseudo-normals, winding numbers, or both)]] - concept - docs/PROJECT_BRIEF.md
- [[Sign from the nearest face, edge or vertex (angle-weighted pseudo-normals)]] - concept - docs/ARCHITECTURE.md
- [[Slimmed P2 criteria 1 to 18 and 22, no Python bindings]] - concept - docs/COST_PLAN.md
- [[Spatial cache behind an interface (uniform octree or hash grid first)]] - concept - docs/PROJECT_BRIEF.md
- [[Status early development; P1 and fg are done; the engine does not produce a field yet]] - concept - README.md
- [[Technical requirements (brief section 3)]] - concept - docs/PROJECT_BRIEF.md
- [[The CUDA Toolkit is not installed; it needs approval, asked when P3 is next]] - concept - docs/ENVIRONMENT.md
- [[The design in one page every solid is a field, and the graph of fields is the model]] - rationale - docs/ARCHITECTURE.md
- [[The error bound of a face-set result rounding + in-trim + file tolerance (2 x tau)]] - concept - docs/specs/P2.md
- [[The face-set leaf (section 4) an imported solid is one leaf with the exact distance to its trimmed faces]] - rationale - docs/ARCHITECTURE.md
- [[The face-set leaf is built in ten steps, each with its tests first]] - concept - docs/specs/P2.md
- [[The fourteen positions that needed approval]] - concept - docs/ARCHITECTURE.md
- [[The outward normal at the closest point decides inside or outside; at a corner the two faces' normals are added]] - concept - docs/interactives/w03-face-set.html
- [[The probe measures its distance to all five faces (four planes, one cylinder) and the smallest wins]] - concept - docs/interactives/w03-face-set.html
- [[The tolerance of the file is measured on import and 2 x tau is part of every error bound]] - rationale - docs/ARCHITECTURE.md
- [[The witness check a bound becomes a certified distance when the siblings are tested at the closest point]] - concept - docs/ARCHITECTURE.md
- [[Ties are broken by the lower leaf index, and inside a face set by the lower face index]] - rationale - docs/ARCHITECTURE.md
- [[Tolerance per part stated by the file against measured (the largest gap between pieces the file joins)]] - concept - apps/fg/view_page.html
- [[Transforms are folded into leaves, so evaluation never walks a transform stack]] - concept - docs/ARCHITECTURE.md
- [[U10 CUDA is not installed until it is approved when P3 is next (12.x on D or E)]] - rationale - docs/DECISIONS.md
- [[U6 ties on coincident and tangent surfaces are broken by index and reported as bound-only]] - rationale - docs/DECISIONS.md
- [[What a result from a face set promises certified, with rounding, in-trim and tolerance terms]] - concept - docs/ARCHITECTURE.md
- [[What each status promises certified, bound-only, unknown]] - concept - docs/ARCHITECTURE.md
- [[What the tests must show before the face set is relied on (section 4.11)]] - concept - docs/ARCHITECTURE.md
- [[Why small errors in the in-trim test are harmless delta is added to the error bound]] - rationale - docs/ARCHITECTURE.md
- [[docsENVIRONMENT]] - document - docs/ENVIRONMENT.md
- [[float64 runs at 132 of the float32 rate on the GTX 1080]] - concept - docs/interactives/w06-cpu-gpu-fields.html
- [[specsP2]] - document - docs/specs/P2.md

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Community_168
SORT file.name ASC
```

## Connections to other communities
- 53 edges to [[_COMMUNITY_Community 2]]
- 28 edges to [[_COMMUNITY_Community 9]]
- 17 edges to [[_COMMUNITY_Community 84]]
- 14 edges to [[_COMMUNITY_Community 5]]
- 12 edges to [[_COMMUNITY_Community 16]]
- 11 edges to [[_COMMUNITY_Community 47]]
- 10 edges to [[_COMMUNITY_Community 3]]
- 9 edges to [[_COMMUNITY_Community 36]]
- 7 edges to [[_COMMUNITY_Community 33]]
- 6 edges to [[_COMMUNITY_Community 78]]
- 2 edges to [[_COMMUNITY_Community 117]]
- 2 edges to [[_COMMUNITY_Community 356]]
- 1 edge to [[_COMMUNITY_Community 8]]
- 1 edge to [[_COMMUNITY_Community 135]]
- 1 edge to [[_COMMUNITY_Community 61]]
- 1 edge to [[_COMMUNITY_Community 309]]
- 1 edge to [[_COMMUNITY_Community 212]]
- 1 edge to [[_COMMUNITY_Community 311]]
- 1 edge to [[_COMMUNITY_Community 12]]
- 1 edge to [[_COMMUNITY_Community 144]]
- 1 edge to [[_COMMUNITY_Community 173]]
- 1 edge to [[_COMMUNITY_Community 307]]
- 1 edge to [[_COMMUNITY_Community 80]]
- 1 edge to [[_COMMUNITY_Community 6]]

## Top bridge nodes
- [[docsENVIRONMENT]] - degree 15, connects to 6 communities
- [[P2 B-rep to field, CPU float64 reference]] - degree 19, connects to 5 communities
- [[The fourteen positions that needed approval]] - degree 15, connects to 5 communities
- [[A3 should B-spline edge curves be handled before P5 Recommendation yes]] - degree 14, connects to 5 communities
- [[The face-set leaf (section 4) an imported solid is one leaf with the exact distance to its trimmed faces]] - degree 19, connects to 4 communities