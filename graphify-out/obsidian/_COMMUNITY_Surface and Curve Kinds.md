---
type: community
members: 18
---

# Surface and Curve Kinds

**Members:** 18 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:

- [[model.h|include/fieldgeom/brep/model.h]]: 17
- [[model.cpp|src/brep/model.cpp]]: 1
<!-- context:end -->

## Members
- [[BSpline]] - code - include/fieldgeom/brep/model.h
- [[BSpline_1]] - code - include/fieldgeom/brep/model.h
- [[Circle]] - code - include/fieldgeom/brep/model.h
- [[Cone]] - code - include/fieldgeom/brep/model.h
- [[CurveKind]] - code - include/fieldgeom/brep/model.h
- [[Cylinder]] - code - include/fieldgeom/brep/model.h
- [[Ellipse]] - code - include/fieldgeom/brep/model.h
- [[Extrusion]] - code - include/fieldgeom/brep/model.h
- [[Line_2]] - code - include/fieldgeom/brep/model.h
- [[Plane]] - code - include/fieldgeom/brep/model.h
- [[Revolution]] - code - include/fieldgeom/brep/model.h
- [[Sphere]] - code - include/fieldgeom/brep/model.h
- [[SurfaceKind]] - code - include/fieldgeom/brep/model.h
- [[Torus]] - code - include/fieldgeom/brep/model.h
- [[Unsupported_1]] - code - include/fieldgeom/brep/model.h
- [[Unsupported_2]] - code - include/fieldgeom/brep/model.h
- [[is_exact()]] - code - include/fieldgeom/brep/model.h
- [[to_string()_1]] - code - src/brep/model.cpp

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Surface_and_Curve_Kinds
SORT file.name ASC
```

## Connections to other communities
- 3 edges to [[_COMMUNITY_Core Headers and Tests]]
- 2 edges to [[_COMMUNITY_B-rep Model Geometry]]
- 2 edges to [[_COMMUNITY_Geometry Reader]]
- 1 edge to [[_COMMUNITY_Library Sources and Version]]

## Top bridge nodes
- [[SurfaceKind]] - degree 14, connects to 3 communities
- [[CurveKind]] - degree 10, connects to 3 communities
- [[is_exact()]] - degree 3, connects to 1 community
- [[to_string()_1]] - degree 3, connects to 1 community