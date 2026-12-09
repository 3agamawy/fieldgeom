---
type: community
members: 22
---

# Community 238

**Members:** 22 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:
<!-- context:end -->

## Members
- [[As built in part 2d edges on B-spline curves, hyperbolas and parabolas; a crossing counts only when it is certain; known places on spheres and tori come from the nearest boundary point; three_0fa2389e]] - concept - docs/ARCHITECTURE.md
- [[Criterion 30 passes on both compilers with the same numbers 100,000 points on 1,000 curves, widest distance interval 1.24e-9 mm; 104,072 certain crossings, 20.45% of planes with a place left unsure]] - concept - docs/reports/P2.md
- [[Criterion 31 passes 269,621 points on the faces of 20 models, no confident wrong answer, 0 cannot tell]] - concept - docs/reports/P2.md
- [[Criterion 32 passes 20 models at 100,000 points each; the cross hole's bound is 6.16e-5 mm for a measured gap of 1.54e-5 mm, the cut cone's 1.87e-12 mm]] - concept - docs/reports/P2.md
- [[Criterion 35 passes the digests of five new models written by MSVC are what clang-cl computes]] - concept - docs/reports/P2.md
- [[Determinism]] - code
- [[E4 a crossing of a path with such an edge counts only when it is certain (one simple root strictly inside a piece); the rest is settled by the ends of the stretch or the path answers cannot tell]] - rationale - docs/DECISIONS.md
- [[E5 on a sphere or a torus a face with such edges gets its known point from the boundary point nearest to a probe; on a torus only below 0.9 of the smaller of the tube's radius and the hole's]] - rationale - docs/DECISIONS.md
- [[E6 a torus face that is no rectangle in its two angles is tested with three rings; the rectangle reading is tried first]] - rationale - docs/DECISIONS.md
- [[F14 determinism is checked against stored digests, written by one compiler and checked by both]] - rationale - docs/DECISIONS.md
- [[P2 criterion 30, the curve kernel the nearest point of such a curve and its crossings with a plane are enclosed, at 100,000 seeded points against a slow dense search]] - concept - docs/specs/P2.md
- [[P2 criterion 31, in-trim a surface point is on the right side of such an edge; cannot tell is allowed, a confident wrong answer fails]] - concept - docs/specs/P2.md
- [[P2 criterion 32, twins a cylinder with a cross hole and a cone cut by two planes give the same field as the same shapes made of primitives]] - concept - docs/specs/P2.md
- [[P2 criterion 35, same everywhere the stored digests of the new models are equal on MSVC and clang-cl]] - concept - docs/specs/P2.md
- [[Pass criteria 30 to 35 for part 2d, confirmed on 2026-12-06]] - concept - docs/specs/P2.md
- [[Sha256Sha256()]] - code - src/core/sha256.cpp
- [[TEST()_10]] - code - tests/determinism_test.cpp
- [[TheFieldIsTheSameBitsOnEveryRunWithAnyThreadsAndFromBothCompilers]] - code
- [[bit]] - concept
- [[determinism_test.cpp]] - code - tests/determinism_test.cpp
- [[sha256.cpp]] - code - src/core/sha256.cpp
- [[update_wanted()_1]] - code - tests/determinism_test.cpp

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Community_238
SORT file.name ASC
```

## Connections to other communities
- 8 edges to [[_COMMUNITY_Community 40]]
- 6 edges to [[_COMMUNITY_Community 38]]
- 6 edges to [[_COMMUNITY_Community 92]]
- 4 edges to [[_COMMUNITY_Community 96]]
- 4 edges to [[_COMMUNITY_Community 44]]
- 3 edges to [[_COMMUNITY_Community 225]]
- 2 edges to [[_COMMUNITY_Community 12]]
- 2 edges to [[_COMMUNITY_Community 169]]
- 1 edge to [[_COMMUNITY_Community 201]]
- 1 edge to [[_COMMUNITY_Community 87]]
- 1 edge to [[_COMMUNITY_Community 258]]
- 1 edge to [[_COMMUNITY_Community 163]]
- 1 edge to [[_COMMUNITY_Community 167]]
- 1 edge to [[_COMMUNITY_Community 204]]
- 1 edge to [[_COMMUNITY_Community 9]]

## Top bridge nodes
- [[determinism_test.cpp]] - degree 24, connects to 6 communities
- [[sha256.cpp]] - degree 9, connects to 4 communities
- [[bit]] - degree 6, connects to 4 communities
- [[Pass criteria 30 to 35 for part 2d, confirmed on 2026-12-06]] - degree 7, connects to 3 communities
- [[As built in part 2d edges on B-spline curves, hyperbolas and parabolas; a crossing counts only when it is certain; known places on spheres and tori come from the nearest boundary point; three_0fa2389e]] - degree 5, connects to 2 communities