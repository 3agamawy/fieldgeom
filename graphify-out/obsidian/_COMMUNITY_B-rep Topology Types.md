---
type: community
members: 36
---

# B-rep Topology Types

**Members:** 36 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:

- [[model.h|include/fieldgeom/brep/model.h]]: 25
- names from outside the repository: 4
- [[diagnostic.h|include/fieldgeom/core/diagnostic.h]]: 3
- [[docsARCHITECTURE|docs/ARCHITECTURE.md]]: 2
- [[specsP1|docs/specs/P1.md]]: 1
- [[report.cpp|src/io/report.cpp]]: 1
<!-- context:end -->

## Members
- [[CoEdge]] - code - include/fieldgeom/brep/model.h
- [[Every item keeps the id and type of its STEP entity (SourceRef)]] - rationale - docs/ARCHITECTURE.md
- [[Face]] - code - include/fieldgeom/brep/model.h
- [[Loop]] - code - include/fieldgeom/brep/model.h
- [[Neutral, read-only B-rep data (fgbrep) Surface, Curve, Vertex, Edge, CoEdge, Loop, Face, Shell, Solid, Model]] - concept - docs/ARCHITECTURE.md
- [[P1 goal read a STEP file into neutral B-rep data, check it, and say exactly what is in it]] - concept - docs/specs/P1.md
- [[Shell]] - code - include/fieldgeom/brep/model.h
- [[Solid]] - code - include/fieldgeom/brep/model.h
- [[SourceRef]] - code - include/fieldgeom/core/diagnostic.h
- [[Vertex]] - code - include/fieldgeom/brep/model.h
- [[closed]] - code - include/fieldgeom/brep/model.h
- [[coedges]] - code - include/fieldgeom/brep/model.h
- [[complete_1]] - code - include/fieldgeom/brep/model.h
- [[edge_2]] - code - include/fieldgeom/brep/model.h
- [[entity_id]] - code - include/fieldgeom/core/diagnostic.h
- [[entity_type]] - code - include/fieldgeom/core/diagnostic.h
- [[faces_1]] - code - include/fieldgeom/brep/model.h
- [[is_void]] - code - include/fieldgeom/brep/model.h
- [[loops]] - code - include/fieldgeom/brep/model.h
- [[name_11]] - code - include/fieldgeom/brep/model.h
- [[name_12]] - code - include/fieldgeom/brep/model.h
- [[point_3]] - code - include/fieldgeom/brep/model.h
- [[reversed]] - code - include/fieldgeom/brep/model.h
- [[same_sense]] - code - include/fieldgeom/brep/model.h
- [[shells_2]] - code - include/fieldgeom/brep/model.h
- [[source_3]] - code - include/fieldgeom/brep/model.h
- [[source_4]] - code - include/fieldgeom/brep/model.h
- [[source_5]] - code - include/fieldgeom/brep/model.h
- [[source_6]] - code - include/fieldgeom/brep/model.h
- [[string_11]] - code
- [[string_view_4]] - code
- [[surface_3]] - code - include/fieldgeom/brep/model.h
- [[uint32_t_10]] - code
- [[vector_15]] - code
- [[vertex_1]] - code - include/fieldgeom/brep/model.h
- [[write_shell()]] - code - src/io/report.cpp

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/B-rep_Topology_Types
SORT file.name ASC
```

## Connections to other communities
- 10 edges to [[_COMMUNITY_Community 30]]
- 6 edges to [[_COMMUNITY_Community 99]]
- 6 edges to [[_COMMUNITY_Community 94]]
- 4 edges to [[_COMMUNITY_Community 103]]
- 3 edges to [[_COMMUNITY_Inspect Report Writer]]
- 2 edges to [[_COMMUNITY_Community 100]]
- 2 edges to [[_COMMUNITY_Geometry Reader]]
- 2 edges to [[_COMMUNITY_Community 87]]
- 2 edges to [[_COMMUNITY_Edge Tessellation]]
- 2 edges to [[_COMMUNITY_Diagnostic Severity]]
- 1 edge to [[_COMMUNITY_JSON Writer]]
- 1 edge to [[_COMMUNITY_Community 28]]
- 1 edge to [[_COMMUNITY_Community 72]]
- 1 edge to [[_COMMUNITY_Reader Core]]
- 1 edge to [[_COMMUNITY_Expected Face Loops]]
- 1 edge to [[_COMMUNITY_Community 134]]
- 1 edge to [[_COMMUNITY_Community 119]]
- 1 edge to [[_COMMUNITY_Diagnostics Counts]]
- 1 edge to [[_COMMUNITY_Community 18]]
- 1 edge to [[_COMMUNITY_Core Headers and Tests]]
- 1 edge to [[_COMMUNITY_Community 124]]
- 1 edge to [[_COMMUNITY_Community 2]]
- 1 edge to [[_COMMUNITY_Community 43]]
- 1 edge to [[_COMMUNITY_CAM, CMM and Queries]]

## Top bridge nodes
- [[SourceRef]] - degree 22, connects to 10 communities
- [[Face]] - degree 22, connects to 8 communities
- [[Shell]] - degree 13, connects to 4 communities
- [[Loop]] - degree 9, connects to 3 communities
- [[Vertex]] - degree 6, connects to 3 communities