---
type: community
members: 35
---

# B-rep Topology Types

**Members:** 35 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:

- [[model.h|include/fieldgeom/brep/model.h]]: 25
- names from outside the repository: 4
- [[diagnostic.h|include/fieldgeom/core/diagnostic.h]]: 3
- [[docsARCHITECTURE|docs/ARCHITECTURE.md]]: 2
- [[specsP1|docs/specs/P1.md]]: 1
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
- [[complete]] - code - include/fieldgeom/brep/model.h
- [[edge_1]] - code - include/fieldgeom/brep/model.h
- [[entity_id]] - code - include/fieldgeom/core/diagnostic.h
- [[entity_type]] - code - include/fieldgeom/core/diagnostic.h
- [[faces]] - code - include/fieldgeom/brep/model.h
- [[is_void]] - code - include/fieldgeom/brep/model.h
- [[loops]] - code - include/fieldgeom/brep/model.h
- [[name_5]] - code - include/fieldgeom/brep/model.h
- [[name_6]] - code - include/fieldgeom/brep/model.h
- [[point]] - code - include/fieldgeom/brep/model.h
- [[reversed]] - code - include/fieldgeom/brep/model.h
- [[same_sense_1]] - code - include/fieldgeom/brep/model.h
- [[shells_1]] - code - include/fieldgeom/brep/model.h
- [[source_1]] - code - include/fieldgeom/brep/model.h
- [[source_2]] - code - include/fieldgeom/brep/model.h
- [[source_3]] - code - include/fieldgeom/brep/model.h
- [[source_4]] - code - include/fieldgeom/brep/model.h
- [[string_2]] - code
- [[string_view_1]] - code
- [[surface_1]] - code - include/fieldgeom/brep/model.h
- [[uint32_t_2]] - code
- [[vector_3]] - code
- [[vertex_1]] - code - include/fieldgeom/brep/model.h

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/B-rep_Topology_Types
SORT file.name ASC
```

## Connections to other communities
- 8 edges to [[_COMMUNITY_B-rep Model Geometry]]
- 7 edges to [[_COMMUNITY_Core Headers and Tests]]
- 5 edges to [[_COMMUNITY_Topology Checks]]
- 2 edges to [[_COMMUNITY_Assembly Data Model]]
- 2 edges to [[_COMMUNITY_Inspect Report Writer]]
- 2 edges to [[_COMMUNITY_Topology Reader]]
- 2 edges to [[_COMMUNITY_Edge Record]]
- 2 edges to [[_COMMUNITY_Edge Tessellation]]
- 2 edges to [[_COMMUNITY_Diagnostic Severity]]
- 1 edge to [[_COMMUNITY_Part Record]]
- 1 edge to [[_COMMUNITY_Reader Core]]
- 1 edge to [[_COMMUNITY_Expected Face Loops]]
- 1 edge to [[_COMMUNITY_Diagnostics Counts]]
- 1 edge to [[_COMMUNITY_Reader Main Pass]]
- 1 edge to [[_COMMUNITY_Vectors and Frames]]
- 1 edge to [[_COMMUNITY_Face-Set Leaf and Numerics]]
- 1 edge to [[_COMMUNITY_Inspect Report Contract]]
- 1 edge to [[_COMMUNITY_View Page and Decisions]]
- 1 edge to [[_COMMUNITY_CAM, CMM and Queries]]

## Top bridge nodes
- [[SourceRef]] - degree 21, connects to 10 communities
- [[Shell]] - degree 13, connects to 5 communities
- [[Face]] - degree 16, connects to 4 communities
- [[uint32_t_2]] - degree 7, connects to 3 communities
- [[Vertex]] - degree 6, connects to 3 communities