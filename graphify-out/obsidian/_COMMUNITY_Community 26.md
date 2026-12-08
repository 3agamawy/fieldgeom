---
type: community
members: 43
---

# Community 26

**Members:** 43 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:
<!-- context:end -->

## Members
- [[Bao, Shen, Wang 2025 Point Containment Queries on Trimmed Surfaces]] - paper - docs/refs/READING_LIST.md
- [[Bærentzen, Aanæs 2005 Signed Distance Computation Using the Angle Weighted Pseudonormal]] - paper - docs/refs/READING_LIST.md
- [[Checks at import every edge used twice, Euler characteristic, outward normals]] - concept - docs/ARCHITECTURE.md
- [[Closed-form foot points on plane, sphere, cylinder, cone and torus]] - concept - docs/ARCHITECTURE.md
- [[Closest point on an edge curve line and circle in closed form, ellipse by an interval-isolated quartic]] - concept - docs/ARCHITECTURE.md
- [[Distance to one trimmed face the interior term (foot points) and the boundary term (edges)]] - concept - docs/ARCHITECTURE.md
- [[F16 the Python bindings (P2 criterion 19) are not built in step 2]] - rationale - docs/DECISIONS.md
- [[Face hierarchy (a BVH per solid), nearest-first point query and ranges over a box]] - concept - docs/ARCHITECTURE.md
- [[Faces grouped into nested boxes, split at the median along the longer side, at most four faces per box]] - concept - docs/interactives/w04-bvh.html
- [[Imported geometry B-rep face-set leaf with a face BVH and exact closest point on trimmed analytic faces]] - concept - docs/PROJECT_BRIEF.md
- [[In-trim test is a surface point inside the face Three-valued, decided along the surface's coordinate curves]] - concept - docs/ARCHITECTURE.md
- [[Karras 2012 Maximizing Parallelism in the Construction of BVHs]] - paper - docs/refs/READING_LIST.md
- [[Layer 3 building and checking the B-rep (topology and geometry checks, measured tolerance, assembly tree)]] - concept - docs/specs/P1.md
- [[N10 the sign of an imported solid comes from the nearest face, edge or vertex; ray parity is the fallback]] - rationale - docs/DECISIONS.md
- [[N11 the tolerance of a file is measured at import and 2 x tau is part of every error bound]] - rationale - docs/DECISIONS.md
- [[N9 an imported solid is one leaf whose value is the exact distance to its trimmed faces]] - rationale - docs/DECISIONS.md
- [[Not in P2 spatial cache, GPU, display, B-spline evaluation, sweeps]] - concept - docs/specs/P2.md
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
- [[Part 2a criteria 1 to 18 and 20 to 22 pass; 306 of 306 tests on each compiler at the full tier]] - concept - docs/reports/P2.md
- [[Real files (criterion 22) 0 disagreements between the sign and the ray count]] - concept - docs/reports/P2.md
- [[Robust sign strategy for imported solids (pseudo-normals, winding numbers, or both)]] - concept - docs/PROJECT_BRIEF.md
- [[Sign from the nearest face, edge or vertex (angle-weighted pseudo-normals)]] - concept - docs/ARCHITECTURE.md
- [[Slimmed P2 criteria 1 to 18 and 22, no Python bindings]] - concept - docs/COST_PLAN.md
- [[The error bound of a face-set result rounding + in-trim + file tolerance (2 x tau)]] - concept - docs/specs/P2.md
- [[The face-set leaf (section 4) an imported solid is one leaf with the exact distance to its trimmed faces]] - rationale - docs/ARCHITECTURE.md
- [[The face-set leaf is built in ten steps, each with its tests first]] - concept - docs/specs/P2.md
- [[The probe measures its distance to all five faces (four planes, one cylinder) and the smallest wins]] - concept - docs/interactives/w03-face-set.html
- [[The tolerance of the file is measured on import and 2 x tau is part of every error bound]] - rationale - docs/ARCHITECTURE.md
- [[Tolerance per part stated by the file against measured (the largest gap between pieces the file joins)]] - concept - apps/fg/view_page.html
- [[What the tests must show before the face set is relied on (section 4.11)]] - concept - docs/ARCHITECTURE.md
- [[Why small errors in the in-trim test are harmless delta is added to the error bound]] - rationale - docs/ARCHITECTURE.md
- [[specsP2]] - document - docs/specs/P2.md

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Community_26
SORT file.name ASC
```

## Connections to other communities
- 20 edges to [[_COMMUNITY_Community 2]]
- 13 edges to [[_COMMUNITY_Community 133]]
- 9 edges to [[_COMMUNITY_Community 97]]
- 8 edges to [[_COMMUNITY_Community 16]]
- 7 edges to [[_COMMUNITY_Community 5]]
- 7 edges to [[_COMMUNITY_Community 96]]
- 6 edges to [[_COMMUNITY_Community 47]]
- 5 edges to [[_COMMUNITY_Community 144]]
- 5 edges to [[_COMMUNITY_Community 43]]
- 2 edges to [[_COMMUNITY_Community 117]]
- 2 edges to [[_COMMUNITY_Community 36]]
- 1 edge to [[_COMMUNITY_Community 8]]
- 1 edge to [[_COMMUNITY_Community 61]]
- 1 edge to [[_COMMUNITY_Community 137]]
- 1 edge to [[_COMMUNITY_Real Files Tests]]
- 1 edge to [[_COMMUNITY_Community 138]]
- 1 edge to [[_COMMUNITY_Community 250]]
- 1 edge to [[_COMMUNITY_Community 3]]

## Top bridge nodes
- [[P2 B-rep to field, CPU float64 reference]] - degree 19, connects to 7 communities
- [[specsP2]] - degree 16, connects to 6 communities
- [[P2 pass criteria (22 checks)]] - degree 19, connects to 5 communities
- [[The face-set leaf (section 4) an imported solid is one leaf with the exact distance to its trimmed faces]] - degree 19, connects to 5 communities
- [[Imported geometry B-rep face-set leaf with a face BVH and exact closest point on trimmed analytic faces]] - degree 11, connects to 5 communities