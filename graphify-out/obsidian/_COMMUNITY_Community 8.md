---
type: community
members: 56
---

# Community 8

**Members:** 56 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:
<!-- context:end -->

## Members
- [[A3 should B-spline edge curves be handled before P5 Recommendation yes]] - concept - docs/OPEN_QUESTIONS.md
- [[Bao, Shen, Wang 2025 Point Containment Queries on Trimmed Surfaces]] - paper - docs/refs/READING_LIST.md
- [[Bærentzen, Aanæs 2005 Signed Distance Computation Using the Angle Weighted Pseudonormal]] - paper - docs/refs/READING_LIST.md
- [[CPU float64 reference first; the GPU must match it within the stated bound]] - rationale - docs/PROJECT_BRIEF.md
- [[Checks at import every edge used twice, Euler characteristic, outward normals]] - concept - docs/ARCHITECTURE.md
- [[Closed-form foot points on plane, sphere, cylinder, cone and torus]] - concept - docs/ARCHITECTURE.md
- [[Closest point on an edge curve line and circle in closed form, ellipse by an interval-isolated quartic]] - concept - docs/ARCHITECTURE.md
- [[Distance classes (section 3.2) EXACT, LOWER BOUND, UNKNOWN per side, with a Lipschitz bound]] - concept - docs/ARCHITECTURE.md
- [[Distance classes per side EXACT, LOWER BOUND, UNKNOWN]] - concept - docs/PROJECT_BRIEF.md
- [[Distance to one trimmed face the interior term (foot points) and the boundary term (edges)]] - concept - docs/ARCHITECTURE.md
- [[Entity groups and their treatment read, recognized for P5, unsupported, ignored by design]] - concept - docs/specs/P1.md
- [[Evaluation API value, gradient, error_bound, patch_id and status (certified, bound-only, unknown)]] - concept - docs/PROJECT_BRIEF.md
- [[Every answer names the STEP face that produced it]] - concept - docs/interactives/w03-face-set.html
- [[Every result carries an error bound]] - rationale - docs/PROJECT_BRIEF.md
- [[Faces that cannot be evaluated exactly yet are kept as bound-only faces with a certified bounding volume]] - rationale - docs/ARCHITECTURE.md
- [[Floating point (section 6.4) float64, no fast-math, outward rounding with nextafter, degenerate intervals]] - concept - docs/ARCHITECTURE.md
- [[GPU backend plan CUDA 12.x behind the compute-backend interface; Vulkan compute and SYCL are later candidates]] - rationale - docs/ENVIRONMENT.md
- [[Imported geometry B-rep face-set leaf with a face BVH and exact closest point on trimmed analytic faces]] - concept - docs/PROJECT_BRIEF.md
- [[In-trim test is a surface point inside the face Three-valued, decided along the surface's coordinate curves]] - concept - docs/ARCHITECTURE.md
- [[Interval arithmetic for bounds and culling, not sampled culling]] - rationale - docs/PROJECT_BRIEF.md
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
- [[P1 criterion 8 the measured tolerance equals the constructed displacement]] - concept - docs/specs/P1.md
- [[P2 criterion 11 the in-trim test against the slow method]] - concept - docs/specs/P2.md
- [[P2 criterion 15 file tolerance, the bound holds on perturbed models]] - concept - docs/specs/P2.md
- [[P2 goal turn the B-rep data into a signed distance field on the CPU in float64, with a rigorous error bound, identity and status]] - concept - docs/specs/P2.md
- [[P2 B-rep to field, CPU float64 reference]] - concept - docs/PROJECT_BRIEF.md
- [[P5 freeform faces (trimmed B-spline surfaces with certified lower bounds)]] - concept - docs/PROJECT_BRIEF.md
- [[Robust sign strategy for imported solids (pseudo-normals, winding numbers, or both)]] - concept - docs/PROJECT_BRIEF.md
- [[Sign from the nearest face, edge or vertex (angle-weighted pseudo-normals)]] - concept - docs/ARCHITECTURE.md
- [[Stopped after part 2c for the user's go on part 2d, the B-spline edge curves, which have their own gate]] - concept - docs/TASKS.md
- [[Technical requirements (brief section 3)]] - concept - docs/PROJECT_BRIEF.md
- [[The error bound of a face-set result rounding + in-trim + file tolerance (2 x tau)]] - concept - docs/specs/P2.md
- [[The face-set leaf (section 4) an imported solid is one leaf with the exact distance to its trimmed faces]] - rationale - docs/ARCHITECTURE.md
- [[The face-set leaf is built in ten steps, each with its tests first]] - concept - docs/specs/P2.md
- [[The outward normal at the closest point decides inside or outside; at a corner the two faces' normals are added]] - concept - docs/interactives/w03-face-set.html
- [[The probe measures its distance to all five faces (four planes, one cylinder) and the smallest wins]] - concept - docs/interactives/w03-face-set.html
- [[The tolerance of the file is measured on import and 2 x tau is part of every error bound]] - rationale - docs/ARCHITECTURE.md
- [[Tolerance per part stated by the file against measured (the largest gap between pieces the file joins)]] - concept - apps/fg/view_page.html
- [[U20 B-spline edge curves are their own step right after step 2, behind its own gate and before step 3]] - rationale - docs/DECISIONS.md
- [[What each status promises certified, bound-only, unknown]] - concept - docs/ARCHITECTURE.md
- [[What the tests must show before the face set is relied on (section 4.11)]] - concept - docs/ARCHITECTURE.md
- [[Why small errors in the in-trim test are harmless delta is added to the error bound]] - rationale - docs/ARCHITECTURE.md
- [[imgface-set.png]] - image - docs/interactives/img/face-set.png
- [[interactivesw03-face-set.html]] - document - docs/interactives/w03-face-set.html
- [[specsP2]] - document - docs/specs/P2.md

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Community_8
SORT file.name ASC
```

## Connections to other communities
- 25 edges to [[_COMMUNITY_Community 0]]
- 25 edges to [[_COMMUNITY_Assembly Representation Mapping]]
- 20 edges to [[_COMMUNITY_JSON Writer]]
- 13 edges to [[_COMMUNITY_Explainer Pages]]
- 10 edges to [[_COMMUNITY_Community 16]]
- 7 edges to [[_COMMUNITY_Community 6]]
- 7 edges to [[_COMMUNITY_Geometry Reader]]
- 5 edges to [[_COMMUNITY_Community 64]]
- 4 edges to [[_COMMUNITY_Exchange-File Records]]
- 3 edges to [[_COMMUNITY_Community 50]]
- 2 edges to [[_COMMUNITY_B-rep Topology Types]]
- 2 edges to [[_COMMUNITY_Community 35]]
- 2 edges to [[_COMMUNITY_Diagnostic Severity]]
- 2 edges to [[_COMMUNITY_Community 96]]
- 1 edge to [[_COMMUNITY_Community 53]]
- 1 edge to [[_COMMUNITY_Web Stack Licences]]
- 1 edge to [[_COMMUNITY_Community 124]]
- 1 edge to [[_COMMUNITY_Community 153]]
- 1 edge to [[_COMMUNITY_Community 166]]
- 1 edge to [[_COMMUNITY_Community 176]]
- 1 edge to [[_COMMUNITY_Community 31]]
- 1 edge to [[_COMMUNITY_Community 95]]

## Top bridge nodes
- [[P2 B-rep to field, CPU float64 reference]] - degree 19, connects to 8 communities
- [[A3 should B-spline edge curves be handled before P5 Recommendation yes]] - degree 13, connects to 7 communities
- [[specsP2]] - degree 16, connects to 6 communities
- [[P5 freeform faces (trimmed B-spline surfaces with certified lower bounds)]] - degree 13, connects to 6 communities
- [[The face-set leaf (section 4) an imported solid is one leaf with the exact distance to its trimmed faces]] - degree 19, connects to 5 communities