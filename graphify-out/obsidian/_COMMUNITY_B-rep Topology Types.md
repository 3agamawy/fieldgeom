---
type: community
members: 50
---

# B-rep Topology Types

**Members:** 50 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:

- [[model.h|include/fieldgeom/brep/model.h]]: 33
- names from outside the repository: 5
- [[brep_support.h|tests/brep_support.h]]: 4
- [[diagnostic.h|include/fieldgeom/core/diagnostic.h]]: 3
- [[docsARCHITECTURE|docs/ARCHITECTURE.md]]: 2
- [[specsP1|docs/specs/P1.md]]: 1
- [[face_set_test.cpp|tests/face_set_test.cpp]]: 1
- [[reader_test.cpp|tests/reader_test.cpp]]: 1
<!-- context:end -->

## Members
- [[CoEdge]] - code - include/fieldgeom/brep/model.h
- [[Every item keeps the id and type of its STEP entity (SourceRef)]] - rationale - docs/ARCHITECTURE.md
- [[Face]] - code - include/fieldgeom/brep/model.h
- [[Loop]] - code - include/fieldgeom/brep/model.h
- [[Model]] - code - include/fieldgeom/brep/model.h
- [[Neutral, read-only B-rep data (fgbrep) Surface, Curve, Vertex, Edge, CoEdge, Loop, Face, Shell, Solid, Model]] - concept - docs/ARCHITECTURE.md
- [[P1 goal read a STEP file into neutral B-rep data, check it, and say exactly what is in it]] - concept - docs/specs/P1.md
- [[Shell]] - code - include/fieldgeom/brep/model.h
- [[Solid]] - code - include/fieldgeom/brep/model.h
- [[SourceRef]] - code - include/fieldgeom/core/diagnostic.h
- [[Surface_3]] - code
- [[Vertex]] - code - include/fieldgeom/brep/model.h
- [[chart()]] - code - tests/brep_support.h
- [[closed]] - code - include/fieldgeom/brep/model.h
- [[coedges]] - code - include/fieldgeom/brep/model.h
- [[complete_2]] - code - include/fieldgeom/brep/model.h
- [[curves]] - code - include/fieldgeom/brep/model.h
- [[edge_2]] - code - include/fieldgeom/brep/model.h
- [[edges_1]] - code - include/fieldgeom/brep/model.h
- [[entity_id]] - code - include/fieldgeom/core/diagnostic.h
- [[entity_type]] - code - include/fieldgeom/core/diagnostic.h
- [[faces_1]] - code - include/fieldgeom/brep/model.h
- [[faces_2]] - code - include/fieldgeom/brep/model.h
- [[is_void]] - code - include/fieldgeom/brep/model.h
- [[loop_points()]] - code - tests/brep_support.h
- [[loops]] - code - include/fieldgeom/brep/model.h
- [[name_9]] - code - include/fieldgeom/brep/model.h
- [[name_10]] - code - include/fieldgeom/brep/model.h
- [[point_3]] - code - include/fieldgeom/brep/model.h
- [[refit_edges()]] - code - tests/face_set_test.cpp
- [[reversed]] - code - include/fieldgeom/brep/model.h
- [[same_cycle()]] - code - tests/reader_test.cpp
- [[same_sense]] - code - include/fieldgeom/brep/model.h
- [[shells]] - code - include/fieldgeom/brep/model.h
- [[solids_1]] - code - include/fieldgeom/brep/model.h
- [[source_4]] - code - include/fieldgeom/brep/model.h
- [[source_5]] - code - include/fieldgeom/brep/model.h
- [[source_6]] - code - include/fieldgeom/brep/model.h
- [[source_7]] - code - include/fieldgeom/brep/model.h
- [[splines]] - code - include/fieldgeom/brep/model.h
- [[string_13]] - code
- [[string_view_4]] - code
- [[surface_2]] - code - include/fieldgeom/brep/model.h
- [[surfaces]] - code - include/fieldgeom/brep/model.h
- [[to_boundary()]] - code - tests/brep_support.h
- [[uint32_t_9]] - code
- [[vector_16]] - code
- [[vertex_1]] - code - include/fieldgeom/brep/model.h
- [[vertices_1]] - code - include/fieldgeom/brep/model.h
- [[winding()]] - code - tests/brep_support.h

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/B-rep_Topology_Types
SORT file.name ASC
```

## Connections to other communities
- 12 edges to [[_COMMUNITY_Community 16]]
- 10 edges to [[_COMMUNITY_Community 110]]
- 8 edges to [[_COMMUNITY_Community 17]]
- 7 edges to [[_COMMUNITY_Edge Tessellation]]
- 5 edges to [[_COMMUNITY_Community 30]]
- 5 edges to [[_COMMUNITY_Community 154]]
- 5 edges to [[_COMMUNITY_Community 99]]
- 5 edges to [[_COMMUNITY_Community 94]]
- 4 edges to [[_COMMUNITY_Community 163]]
- 3 edges to [[_COMMUNITY_Community 134]]
- 2 edges to [[_COMMUNITY_Community 72]]
- 2 edges to [[_COMMUNITY_Community 100]]
- 2 edges to [[_COMMUNITY_Inspect Report Writer]]
- 2 edges to [[_COMMUNITY_Geometry Reader]]
- 2 edges to [[_COMMUNITY_Community 121]]
- 2 edges to [[_COMMUNITY_Spline and Edge Tests]]
- 2 edges to [[_COMMUNITY_Diagnostic Severity]]
- 1 edge to [[_COMMUNITY_Reader Core]]
- 1 edge to [[_COMMUNITY_Community 123]]
- 1 edge to [[_COMMUNITY_Community 69]]
- 1 edge to [[_COMMUNITY_Community 167]]
- 1 edge to [[_COMMUNITY_Community 90]]
- 1 edge to [[_COMMUNITY_Community 34]]
- 1 edge to [[_COMMUNITY_Community 157]]
- 1 edge to [[_COMMUNITY_Product Readiness and Identity]]
- 1 edge to [[_COMMUNITY_Diagnostics Counts]]
- 1 edge to [[_COMMUNITY_Community 18]]
- 1 edge to [[_COMMUNITY_Expected Face Loops]]
- 1 edge to [[_COMMUNITY_Community 60]]
- 1 edge to [[_COMMUNITY_Expected Geometry Checks]]
- 1 edge to [[_COMMUNITY_Community 10]]
- 1 edge to [[_COMMUNITY_Community 124]]
- 1 edge to [[_COMMUNITY_Community 33]]
- 1 edge to [[_COMMUNITY_CAM, CMM and Queries]]

## Top bridge nodes
- [[Model]] - degree 49, connects to 17 communities
- [[SourceRef]] - degree 22, connects to 11 communities
- [[Face]] - degree 24, connects to 7 communities
- [[Shell]] - degree 13, connects to 5 communities
- [[loop_points()]] - degree 9, connects to 3 communities