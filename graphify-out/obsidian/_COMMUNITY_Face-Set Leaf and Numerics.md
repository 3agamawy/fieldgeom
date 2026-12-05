---
type: community
members: 64
---

# Face-Set Leaf and Numerics

**Members:** 64 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:

- [[docsARCHITECTURE|docs/ARCHITECTURE.md]]: 23
- [[specsP2|docs/specs/P2.md]]: 16
- [[docsDECISIONS|docs/DECISIONS.md]]: 11
- [[docsPROJECT_BRIEF|docs/PROJECT_BRIEF.md]]: 11
- [[fgview_page.html|apps/fg/view_page.html]]: 1
- [[docsCOST_PLAN|docs/COST_PLAN.md]]: 1
- [[interactivesw03-face-set.html|docs/interactives/w03-face-set.html]]: 1
<!-- context:end -->

## Members
- [[CertifyExact a failed check escalates to a branch-and-bound closest-point search]] - concept - docs/ARCHITECTURE.md
- [[Checks at import every edge used twice, Euler characteristic, outward normals]] - concept - docs/ARCHITECTURE.md
- [[Closed-form foot points on plane, sphere, cylinder, cone and torus]] - concept - docs/ARCHITECTURE.md
- [[Closest point on an edge curve line and circle in closed form, ellipse by an interval-isolated quartic]] - concept - docs/ARCHITECTURE.md
- [[Compute backends (section 11) the CPU reference is the definition of correct; CUDA must match it within the bound]] - rationale - docs/ARCHITECTURE.md
- [[Deterministic, seeded, no hidden global state]] - rationale - docs/PROJECT_BRIEF.md
- [[Distance classes (section 3.2) EXACT, LOWER BOUND, UNKNOWN per side, with a Lipschitz bound]] - concept - docs/ARCHITECTURE.md
- [[Distance classes per side EXACT, LOWER BOUND, UNKNOWN]] - concept - docs/PROJECT_BRIEF.md
- [[Distance to one trimmed face the interior term (foot points) and the boundary term (edges)]] - concept - docs/ARCHITECTURE.md
- [[Evaluation API (section 6) Sample with value, error_bound, gradient, PatchId and Status]] - concept - docs/ARCHITECTURE.md
- [[Evaluation API value, gradient, error_bound, patch_id and status (certified, bound-only, unknown)]] - concept - docs/PROJECT_BRIEF.md
- [[Every result carries an error bound]] - rationale - docs/PROJECT_BRIEF.md
- [[Face hierarchy (a BVH per solid), nearest-first point query and ranges over a box]] - concept - docs/ARCHITECTURE.md
- [[Floating point (section 6.4) float64, no fast-math, outward rounding with nextafter, degenerate intervals]] - concept - docs/ARCHITECTURE.md
- [[Imported geometry B-rep face-set leaf with a face BVH and exact closest point on trimmed analytic faces]] - concept - docs/PROJECT_BRIEF.md
- [[In-trim test is a surface point inside the face Three-valued, decided along the surface's coordinate curves]] - concept - docs/ARCHITECTURE.md
- [[Interval arithmetic for bounds and culling, not sampled culling]] - rationale - docs/PROJECT_BRIEF.md
- [[Leaf-level instructions the tape is made of whole leaves, not arithmetic]] - rationale - docs/ARCHITECTURE.md
- [[N10 the sign of an imported solid comes from the nearest face, edge or vertex; ray parity is the fallback]] - rationale - docs/DECISIONS.md
- [[N11 the tolerance of a file is measured at import and 2 x tau is part of every error bound]] - rationale - docs/DECISIONS.md
- [[N13 the in-trim test is three-valued (inside, outside, undecided), computed on intervals]] - rationale - docs/DECISIONS.md
- [[N1 the distance class is tracked per side (outside, inside), with a Lipschitz bound]] - rationale - docs/DECISIONS.md
- [[N2 tape instructions are whole primitives, not arithmetic operations]] - rationale - docs/DECISIONS.md
- [[N3 intervals round outward with nextafter; the rounding mode is never changed]] - rationale - docs/DECISIONS.md
- [[N4 the CPU reference evaluates points as degenerate intervals]] - rationale - docs/DECISIONS.md
- [[N5 kernels use only correctly rounded operations]] - rationale - docs/DECISIONS.md
- [[N6 no fast-math and no fused multiply-add contraction, checked by a test]] - rationale - docs/DECISIONS.md
- [[N9 an imported solid is one leaf whose value is the exact distance to its trimmed faces]] - rationale - docs/DECISIONS.md
- [[Not in P2 spatial cache, GPU, display, B-spline evaluation, sweeps]] - concept - docs/specs/P2.md
- [[Numerics decisions (N1 to N14)]] - concept - docs/DECISIONS.md
- [[P2 criteria 1 to 6 (foundation) intervals enclose, kernels, lower bound, declared classes, Booleans and offsets, witness check]] - concept - docs/specs/P2.md
- [[P2 criteria 13 and 14 special positions, and the fallback]] - concept - docs/specs/P2.md
- [[P2 criteria 20 and 21 determinism, and a clean build on both compilers]] - concept - docs/specs/P2.md
- [[P2 criteria 8 and 9 distance against closed forms and against brute force]] - concept - docs/specs/P2.md
- [[P2 criterion 10 the largest error bound on the test models is at most 1 nm (a target until measured)]] - concept - docs/specs/P2.md
- [[P2 criterion 11 the in-trim test against the slow method]] - concept - docs/specs/P2.md
- [[P2 criterion 15 file tolerance, the bound holds on perturbed models]] - concept - docs/specs/P2.md
- [[P2 criterion 16 bound-only faces never give a confident wrong answer]] - concept - docs/specs/P2.md
- [[P2 criterion 17 the hierarchy changes nothing, bit for bit]] - concept - docs/specs/P2.md
- [[P2 criterion 19 Python equals C++ bit for bit]] - concept - docs/specs/P2.md
- [[P2 criterion 22 on real files the normal rule agrees with ray parity]] - concept - docs/specs/P2.md
- [[P2 pass criteria (22 checks)]] - concept - docs/specs/P2.md
- [[P2 B-rep to field, CPU float64 reference]] - concept - docs/PROJECT_BRIEF.md
- [[Robust sign strategy for imported solids (pseudo-normals, winding numbers, or both)]] - concept - docs/PROJECT_BRIEF.md
- [[Sign from the nearest face, edge or vertex (angle-weighted pseudo-normals)]] - concept - docs/ARCHITECTURE.md
- [[Slimmed P2 criteria 1 to 18 and 22, no Python bindings]] - concept - docs/COST_PLAN.md
- [[Spatial cache behind an interface (uniform octree or hash grid first)]] - concept - docs/PROJECT_BRIEF.md
- [[Technical requirements (brief section 3)]] - concept - docs/PROJECT_BRIEF.md
- [[The design in one page every solid is a field, and the graph of fields is the model]] - rationale - docs/ARCHITECTURE.md
- [[The error bound of a face-set result rounding + in-trim + file tolerance (2 x tau)]] - concept - docs/specs/P2.md
- [[The facade Engine and Project; one facade with three faces, no global state, versioned]] - rationale - docs/ARCHITECTURE.md
- [[The face-set leaf (section 4) an imported solid is one leaf with the exact distance to its trimmed faces]] - rationale - docs/ARCHITECTURE.md
- [[The face-set leaf is built in ten steps, each with its tests first]] - concept - docs/specs/P2.md
- [[The fourteen positions that needed approval]] - concept - docs/ARCHITECTURE.md
- [[The probe measures its distance to all five faces (four planes, one cylinder) and the smallest wins]] - concept - docs/interactives/w03-face-set.html
- [[The tolerance of the file is measured on import and 2 x tau is part of every error bound]] - rationale - docs/ARCHITECTURE.md
- [[The witness check a bound becomes a certified distance when the siblings are tested at the closest point]] - concept - docs/ARCHITECTURE.md
- [[Tolerance per part stated by the file against measured (the largest gap between pieces the file joins)]] - concept - apps/fg/view_page.html
- [[Tool sweeps behind an interface stock = base shape minus the union of swept tools]] - concept - docs/PROJECT_BRIEF.md
- [[What a result from a face set promises certified, with rounding, in-trim and tolerance terms]] - concept - docs/ARCHITECTURE.md
- [[What each status promises certified, bound-only, unknown]] - concept - docs/ARCHITECTURE.md
- [[What the tests must show before the face set is relied on (section 4.11)]] - concept - docs/ARCHITECTURE.md
- [[Why small errors in the in-trim test are harmless delta is added to the error bound]] - rationale - docs/ARCHITECTURE.md
- [[specsP2]] - document - docs/specs/P2.md

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Face-Set_Leaf_and_Numerics
SORT file.name ASC
```

## Connections to other communities
- 25 edges to [[_COMMUNITY_Reading List Papers]]
- 22 edges to [[_COMMUNITY_Community 10]]
- 17 edges to [[_COMMUNITY_GPU Plan and Thesis Check]]
- 12 edges to [[_COMMUNITY_Brief, Phases and Plan]]
- 11 edges to [[_COMMUNITY_Product Readiness and Identity]]
- 10 edges to [[_COMMUNITY_Explainer Pages]]
- 8 edges to [[_COMMUNITY_Community 51]]
- 5 edges to [[_COMMUNITY_Community 18]]
- 5 edges to [[_COMMUNITY_Reference Rules and Papers]]
- 5 edges to [[_COMMUNITY_CAM, CMM and Queries]]
- 3 edges to [[_COMMUNITY_Web Stack Licences]]
- 2 edges to [[_COMMUNITY_Engine Facade]]
- 2 edges to [[_COMMUNITY_Community 121]]
- 2 edges to [[_COMMUNITY_Community 124]]
- 2 edges to [[_COMMUNITY_Format Sources and Process]]
- 1 edge to [[_COMMUNITY_Community 128]]
- 1 edge to [[_COMMUNITY_Model Check Results]]
- 1 edge to [[_COMMUNITY_Topology Checks]]
- 1 edge to [[_COMMUNITY_Reader and CLI Tests]]
- 1 edge to [[_COMMUNITY_View Page Builder]]
- 1 edge to [[_COMMUNITY_Build Script and M0]]
- 1 edge to [[_COMMUNITY_Community 30]]
- 1 edge to [[_COMMUNITY_Community 94]]

## Top bridge nodes
- [[P2 B-rep to field, CPU float64 reference]] - degree 19, connects to 10 communities
- [[specsP2]] - degree 16, connects to 6 communities
- [[The fourteen positions that needed approval]] - degree 15, connects to 5 communities
- [[Evaluation API (section 6) Sample with value, error_bound, gradient, PatchId and Status]] - degree 9, connects to 5 communities
- [[The face-set leaf (section 4) an imported solid is one leaf with the exact distance to its trimmed faces]] - degree 19, connects to 4 communities