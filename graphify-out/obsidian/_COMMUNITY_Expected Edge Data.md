---
type: community
members: 18
---

# Expected Edge Data

**Members:** 18 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:

- [[importer.h|include/fieldgeom/io/importer.h]]: 9
- [[report_test.cpp|tests/report_test.cpp]]: 5
- names from outside the repository: 2
- [[vec.h|include/fieldgeom/core/vec.h]]: 1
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
- [[Line]] - code - include/fieldgeom/brep/model.h
- [[Plane]] - code - include/fieldgeom/brep/model.h
- [[Revolution]] - code - include/fieldgeom/brep/model.h
- [[Sphere]] - code - include/fieldgeom/brep/model.h
- [[SurfaceKind]] - code - include/fieldgeom/brep/model.h
- [[Torus]] - code - include/fieldgeom/brep/model.h
- [[Unsupported]] - code - include/fieldgeom/brep/model.h
- [[Unsupported_1]] - code - include/fieldgeom/brep/model.h
- [[is_exact()]] - code - include/fieldgeom/brep/model.h
- [[to_string()]] - code - src/brep/model.cpp

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Expected_Edge_Data
SORT file.name ASC
```

## Connections to other communities
- 3 edges to [[_COMMUNITY_Community 115]]
- 2 edges to [[_COMMUNITY_Diagnostics Test Helpers]]
- 2 edges to [[_COMMUNITY_Community 33]]
- 2 edges to [[_COMMUNITY_Community 10]]
- 2 edges to [[_COMMUNITY_Community 198]]
- 1 edge to [[_COMMUNITY_Product Readiness and Identity]]
- 1 edge to [[_COMMUNITY_Community 32]]

## Top bridge nodes
- [[CurveKind]] - degree 13, connects to 6 communities
- [[SurfaceKind]] - degree 16, connects to 5 communities
- [[is_exact()]] - degree 3, connects to 1 community
- [[to_string()]] - degree 3, connects to 1 community