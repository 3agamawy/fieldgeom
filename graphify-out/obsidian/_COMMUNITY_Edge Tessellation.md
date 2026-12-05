---
type: community
members: 20
---

# Edge Tessellation

**Members:** 20 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:

- [[tessellate.cpp|src/brep/tessellate.cpp]]: 11
- [[model.h|include/fieldgeom/brep/model.h]]: 5
- [[spline_test.cpp|tests/spline_test.cpp]]: 3
- names from outside the repository: 1
<!-- context:end -->

## Members
- [[BSplineCurve]] - code - include/fieldgeom/brep/model.h
- [[cubic()]] - code - tests/spline_test.cpp
- [[cut()]] - code - src/brep/tessellate.cpp
- [[degree]] - code - include/fieldgeom/brep/model.h
- [[edge_polyline()]] - code - src/brep/tessellate.cpp
- [[high()_1]] - code - src/brep/tessellate.cpp
- [[is_closed()]] - code - src/brep/tessellate.cpp
- [[knots]] - code - include/fieldgeom/brep/model.h
- [[low()_1]] - code - src/brep/tessellate.cpp
- [[parameter_of()]] - code - src/brep/tessellate.cpp
- [[point_at()]] - code - src/brep/tessellate.cpp
- [[points_2]] - code - include/fieldgeom/brep/model.h
- [[quarter()]] - code - tests/spline_test.cpp
- [[spline_polyline()]] - code - src/brep/tessellate.cpp
- [[stretch()]] - code - src/brep/tessellate.cpp
- [[tessellate.cpp]] - code - src/brep/tessellate.cpp
- [[uniform()]] - code - tests/spline_test.cpp
- [[usable()]] - code - src/brep/tessellate.cpp
- [[vector_23]] - code
- [[weights]] - code - include/fieldgeom/brep/model.h

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Edge_Tessellation
SORT file.name ASC
```

## Connections to other communities
- 13 edges to [[_COMMUNITY_Community 99]]
- 7 edges to [[_COMMUNITY_Spline and Edge Tests]]
- 6 edges to [[_COMMUNITY_Core Headers and Tests]]
- 5 edges to [[_COMMUNITY_Community 34]]
- 2 edges to [[_COMMUNITY_Community 30]]
- 2 edges to [[_COMMUNITY_Topology Checks]]
- 2 edges to [[_COMMUNITY_B-rep Topology Types]]
- 2 edges to [[_COMMUNITY_Community 61]]
- 2 edges to [[_COMMUNITY_Community 60]]
- 1 edge to [[_COMMUNITY_Reader Test Helpers]]
- 1 edge to [[_COMMUNITY_Topology Reader]]

## Top bridge nodes
- [[BSplineCurve]] - degree 28, connects to 7 communities
- [[tessellate.cpp]] - degree 20, connects to 5 communities
- [[edge_polyline()]] - degree 9, connects to 4 communities
- [[quarter()]] - degree 4, connects to 3 communities
- [[spline_polyline()]] - degree 11, connects to 2 communities