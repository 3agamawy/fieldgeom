---
type: community
members: 60
---

# Brief, Phases and Plan

**Members:** 60 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:

- [[kernel.cpp|src/brep/kernel.cpp]]: 25
- [[kernel.h|include/fieldgeom/brep/kernel.h]]: 15
- [[interval.h|include/fieldgeom/core/interval.h]]: 8
- [[kernels.h|include/fieldgeom/prim/kernels.h]]: 8
- names from outside the repository: 1
- [[ivec.h|include/fieldgeom/core/ivec.h]]: 1
- [[face_set_build.cpp|src/brep/face_set_build.cpp]]: 1
- [[primitive.cpp|src/prim/primitive.cpp]]: 1
<!-- context:end -->

## Members
- [[dot-Interval()]] - code - include/fieldgeom/core/interval.h
- [[dot-invalid()]] - code - include/fieldgeom/core/interval.h
- [[Ends]] - code - src/brep/kernel.cpp
- [[Full]] - code - include/fieldgeom/brep/kernel.h
- [[Half]] - code - include/fieldgeom/brep/kernel.h
- [[Major]] - code - include/fieldgeom/brep/kernel.h
- [[Minor]] - code - include/fieldgeom/brep/kernel.h
- [[Nearest_2]] - code
- [[Stretch]] - code - include/fieldgeom/brep/kernel.h
- [[Sweep]] - code - include/fieldgeom/brep/kernel.h
- [[a]] - code - include/fieldgeom/brep/kernel.h
- [[aim()]] - code - src/brep/kernel.cpp
- [[aim_radial()]] - code - src/brep/kernel.cpp
- [[b]] - code - include/fieldgeom/brep/kernel.h
- [[box_of()]] - code - src/brep/kernel.cpp
- [[box_value()]] - code - include/fieldgeom/prim/kernels.h
- [[capsule_value()]] - code - include/fieldgeom/prim/kernels.h
- [[cone_value()]] - code - include/fieldgeom/prim/kernels.h
- [[cylinder_value()]] - code - include/fieldgeom/prim/kernels.h
- [[d0]] - code - include/fieldgeom/brep/kernel.h
- [[d1]] - code - include/fieldgeom/brep/kernel.h
- [[down()]] - code - include/fieldgeom/core/interval.h
- [[e0]] - code - src/brep/kernel.cpp
- [[e1]] - code - src/brep/kernel.cpp
- [[end_of()]] - code - src/brep/kernel.cpp
- [[ends_of()]] - code - src/brep/kernel.cpp
- [[extent()]] - code - src/brep/kernel.cpp
- [[foot()_1]] - code - src/brep/kernel.cpp
- [[frame]] - code - include/fieldgeom/brep/kernel.h
- [[from_frame()]] - code - src/brep/kernel.cpp
- [[kernel.cpp]] - code - src/brep/kernel.cpp
- [[kernels.h]] - code - include/fieldgeom/prim/kernels.h
- [[kind_4]] - code - include/fieldgeom/brep/kernel.h
- [[local()]] - code - src/brep/kernel.cpp
- [[nearest_on()]] - code - src/brep/kernel.cpp
- [[nearest_on_circle()]] - code - src/brep/kernel.cpp
- [[nearest_on_ellipse()]] - code - src/brep/kernel.cpp
- [[nearest_on_line()]] - code - src/brep/kernel.cpp
- [[normal_at()]] - code - src/brep/kernel.cpp
- [[offer_ends()]] - code - src/brep/kernel.cpp
- [[on_stretch()]] - code - src/brep/kernel.cpp
- [[operator-()]] - code - include/fieldgeom/core/interval.h
- [[p0]] - code - src/brep/kernel.cpp
- [[p1]] - code - src/brep/kernel.cpp
- [[plane_value()]] - code - include/fieldgeom/prim/kernels.h
- [[point_at()]] - code - src/brep/kernel.cpp
- [[product()]] - code - include/fieldgeom/core/interval.h
- [[rad()]] - code - include/fieldgeom/core/ivec.h
- [[range()]] - code - src/prim/primitive.cpp
- [[sphere_value()]] - code - include/fieldgeom/prim/kernels.h
- [[sqr()]] - code - include/fieldgeom/core/interval.h
- [[sqrt()]] - code - include/fieldgeom/core/interval.h
- [[start_of()]] - code - src/brep/kernel.cpp
- [[stretch_box()]] - code - src/brep/face_set_build.cpp
- [[sweep_2]] - code - include/fieldgeom/brep/kernel.h
- [[t0]] - code - include/fieldgeom/brep/kernel.h
- [[t1]] - code - include/fieldgeom/brep/kernel.h
- [[torus_value()]] - code - include/fieldgeom/prim/kernels.h
- [[turned()]] - code - src/brep/kernel.cpp
- [[up()]] - code - include/fieldgeom/core/interval.h

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Brief_Phases_and_Plan
SORT file.name ASC
```

## Connections to other communities
- 50 edges to [[_COMMUNITY_Community 60]]
- 34 edges to [[_COMMUNITY_Community 22]]
- 13 edges to [[_COMMUNITY_Community 30]]
- 12 edges to [[_COMMUNITY_Community 25]]
- 10 edges to [[_COMMUNITY_Community 6]]
- 6 edges to [[_COMMUNITY_Community 154]]
- 5 edges to [[_COMMUNITY_Community 110]]
- 5 edges to [[_COMMUNITY_Community 91]]
- 4 edges to [[_COMMUNITY_Community 40]]
- 3 edges to [[_COMMUNITY_Community 27]]
- 2 edges to [[_COMMUNITY_Community 89]]
- 2 edges to [[_COMMUNITY_Community 104]]
- 2 edges to [[_COMMUNITY_Community 86]]
- 2 edges to [[_COMMUNITY_Community 17]]
- 2 edges to [[_COMMUNITY_Community 232]]
- 2 edges to [[_COMMUNITY_B-spline Forms]]
- 1 edge to [[_COMMUNITY_Community 94]]
- 1 edge to [[_COMMUNITY_Community 29]]
- 1 edge to [[_COMMUNITY_Community 233]]
- 1 edge to [[_COMMUNITY_Community 51]]
- 1 edge to [[_COMMUNITY_Community 11]]

## Top bridge nodes
- [[Stretch]] - degree 37, connects to 11 communities
- [[sqrt()]] - degree 34, connects to 7 communities
- [[normal_at()]] - degree 15, connects to 7 communities
- [[sqr()]] - degree 40, connects to 6 communities
- [[stretch_box()]] - degree 11, connects to 5 communities