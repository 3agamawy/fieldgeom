---
type: community
members: 17
---

# Topology Checks

**Members:** 17 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:

- [[check.cpp|src/brep/check.cpp]]: 10
- names from outside the repository: 2
- [[vec.h|include/fieldgeom/core/vec.h]]: 2
- [[model.cpp|src/brep/model.cpp]]: 1
- [[vec.cpp|src/core/vec.cpp]]: 1
- [[spline_test.cpp|tests/spline_test.cpp]]: 1
<!-- context:end -->

## Members
- [[check()]] - code - src/brep/check.cpp
- [[check.cpp]] - code - src/brep/check.cpp
- [[check_shell()]] - code - src/brep/check.cpp
- [[distance_to()]] - code - src/brep/check.cpp
- [[distance_to_segment()]] - code - tests/spline_test.cpp
- [[dot()_1]] - code - include/fieldgeom/core/vec.h
- [[is_exact()_1]] - code - src/brep/model.cpp
- [[norm()_1]] - code - include/fieldgeom/core/vec.h
- [[number()]] - code - src/brep/check.cpp
- [[numeric]] - concept
- [[orthonormality_error()]] - code - src/core/vec.cpp
- [[parameter_of()_1]] - code - src/brep/check.cpp
- [[planar_area()]] - code - src/brep/check.cpp
- [[point_at()_1]] - code - src/brep/check.cpp
- [[ref()]] - code - src/brep/check.cpp
- [[string_15]] - code
- [[valid()]] - code - src/brep/check.cpp

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Topology_Checks
SORT file.name ASC
```

## Connections to other communities
- 11 edges to [[_COMMUNITY_Vectors and Frames]]
- 8 edges to [[_COMMUNITY_B-rep Model Geometry]]
- 8 edges to [[_COMMUNITY_Core Headers and Tests]]
- 5 edges to [[_COMMUNITY_B-rep Topology Types]]
- 5 edges to [[_COMMUNITY_Edge Tessellation]]
- 2 edges to [[_COMMUNITY_Model Check Results]]
- 2 edges to [[_COMMUNITY_Diagnostics Counts]]
- 2 edges to [[_COMMUNITY_Topology Scratch State]]
- 2 edges to [[_COMMUNITY_Assembly Reader]]
- 2 edges to [[_COMMUNITY_Spline and Edge Tests]]
- 2 edges to [[_COMMUNITY_B-spline Forms]]
- 2 edges to [[_COMMUNITY_Library Sources and Version]]
- 1 edge to [[_COMMUNITY_Geometry Reader]]
- 1 edge to [[_COMMUNITY_Reader Main Pass]]
- 1 edge to [[_COMMUNITY_View Page Builder]]
- 1 edge to [[_COMMUNITY_Face-Set Leaf and Numerics]]
- 1 edge to [[_COMMUNITY_P1 Work Items]]
- 1 edge to [[_COMMUNITY_Inspect Report Contract]]
- 1 edge to [[_COMMUNITY_JSON Writer]]

## Top bridge nodes
- [[norm()_1]] - degree 17, connects to 8 communities
- [[check()]] - degree 17, connects to 6 communities
- [[check_shell()]] - degree 9, connects to 5 communities
- [[check.cpp]] - degree 17, connects to 4 communities
- [[dot()_1]] - degree 14, connects to 4 communities