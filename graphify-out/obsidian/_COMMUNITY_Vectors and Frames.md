---
type: community
members: 26
---

# Vectors and Frames

**Members:** 26 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:

- [[vec.h|include/fieldgeom/core/vec.h]]: 16
- [[tessellate.h|include/fieldgeom/brep/tessellate.h]]: 6
- [[tessellate.cpp|src/brep/tessellate.cpp]]: 2
- [[vec.cpp|src/core/vec.cpp]]: 2
<!-- context:end -->

## Members
- [[Extent]] - code - include/fieldgeom/brep/tessellate.h
- [[Frame3]] - code - include/fieldgeom/core/vec.h
- [[Vec3]] - code - include/fieldgeom/core/vec.h
- [[any_perpendicular()]] - code - src/core/vec.cpp
- [[compose()]] - code - include/fieldgeom/core/vec.h
- [[cross()_1]] - code - include/fieldgeom/core/vec.h
- [[edges_not_measured]] - code - include/fieldgeom/brep/tessellate.h
- [[faces_beyond_edges]] - code - include/fieldgeom/brep/tessellate.h
- [[grow()]] - code - src/brep/tessellate.cpp
- [[is_finite()]] - code - include/fieldgeom/core/vec.h
- [[make_frame()_1]] - code - src/core/vec.cpp
- [[max]] - code - include/fieldgeom/brep/tessellate.h
- [[merge()]] - code - src/brep/tessellate.cpp
- [[min]] - code - include/fieldgeom/brep/tessellate.h
- [[operator+()]] - code - include/fieldgeom/core/vec.h
- [[origin_1]] - code - include/fieldgeom/core/vec.h
- [[rotate()]] - code - include/fieldgeom/core/vec.h
- [[to_local()]] - code - include/fieldgeom/core/vec.h
- [[to_world()]] - code - include/fieldgeom/core/vec.h
- [[valid_1]] - code - include/fieldgeom/brep/tessellate.h
- [[x]] - code - include/fieldgeom/core/vec.h
- [[x_1]] - code - include/fieldgeom/core/vec.h
- [[y]] - code - include/fieldgeom/core/vec.h
- [[y_1]] - code - include/fieldgeom/core/vec.h
- [[z]] - code - include/fieldgeom/core/vec.h
- [[z_1]] - code - include/fieldgeom/core/vec.h

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Vectors_and_Frames
SORT file.name ASC
```

## Connections to other communities
- 12 edges to [[_COMMUNITY_Core Headers and Tests]]
- 11 edges to [[_COMMUNITY_Edge Tessellation]]
- 11 edges to [[_COMMUNITY_Topology Checks]]
- 7 edges to [[_COMMUNITY_Bounding Box Reach]]
- 7 edges to [[_COMMUNITY_Geometry Reader]]
- 4 edges to [[_COMMUNITY_Inspect Report Writer]]
- 3 edges to [[_COMMUNITY_Assembly Reader]]
- 3 edges to [[_COMMUNITY_Reader Test Helpers]]
- 3 edges to [[_COMMUNITY_B-spline Forms]]
- 2 edges to [[_COMMUNITY_Model Extent]]
- 2 edges to [[_COMMUNITY_Spline and Edge Tests]]
- 2 edges to [[_COMMUNITY_B-rep Model Geometry]]
- 2 edges to [[_COMMUNITY_Core Unit Tests]]
- 1 edge to [[_COMMUNITY_Model Check Results]]
- 1 edge to [[_COMMUNITY_Reader Main Pass]]
- 1 edge to [[_COMMUNITY_B-rep Topology Types]]
- 1 edge to [[_COMMUNITY_Python Tools and Fixtures]]
- 1 edge to [[_COMMUNITY_Expected Geometry Checks]]
- 1 edge to [[_COMMUNITY_fg Tool Build]]

## Top bridge nodes
- [[Vec3]] - degree 46, connects to 15 communities
- [[Frame3]] - degree 19, connects to 8 communities
- [[Extent]] - degree 15, connects to 5 communities
- [[compose()]] - degree 8, connects to 4 communities
- [[make_frame()_1]] - degree 8, connects to 3 communities