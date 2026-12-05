---
type: community
members: 27
---

# B-rep Topology Types

**Members:** 27 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:

- [[model.h|include/fieldgeom/brep/model.h]]: 22
- names from outside the repository: 3
- [[report.cpp|src/io/report.cpp]]: 1
- [[reader_test.cpp|tests/reader_test.cpp]]: 1
<!-- context:end -->

## Members
- [[CoEdge]] - code - include/fieldgeom/brep/model.h
- [[Face]] - code - include/fieldgeom/brep/model.h
- [[Loop]] - code - include/fieldgeom/brep/model.h
- [[Shell]] - code - include/fieldgeom/brep/model.h
- [[Solid]] - code - include/fieldgeom/brep/model.h
- [[closed]] - code - include/fieldgeom/brep/model.h
- [[coedges]] - code - include/fieldgeom/brep/model.h
- [[complete_1]] - code - include/fieldgeom/brep/model.h
- [[edge_1]] - code - include/fieldgeom/brep/model.h
- [[faces]] - code - include/fieldgeom/brep/model.h
- [[is_void]] - code - include/fieldgeom/brep/model.h
- [[loops]] - code - include/fieldgeom/brep/model.h
- [[name_7]] - code - include/fieldgeom/brep/model.h
- [[name_8]] - code - include/fieldgeom/brep/model.h
- [[reversed]] - code - include/fieldgeom/brep/model.h
- [[same_cycle()]] - code - tests/reader_test.cpp
- [[same_sense]] - code - include/fieldgeom/brep/model.h
- [[shells_1]] - code - include/fieldgeom/brep/model.h
- [[source_1]] - code - include/fieldgeom/brep/model.h
- [[source_2]] - code - include/fieldgeom/brep/model.h
- [[source_3]] - code - include/fieldgeom/brep/model.h
- [[string_6]] - code
- [[surface_1]] - code - include/fieldgeom/brep/model.h
- [[uint32_t_4]] - code
- [[vector_9]] - code
- [[vertex_1]] - code - include/fieldgeom/brep/model.h
- [[write_shell()]] - code - src/io/report.cpp

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/B-rep_Topology_Types
SORT file.name ASC
```

## Connections to other communities
- 8 edges to [[_COMMUNITY_Topology Checks]]
- 5 edges to [[_COMMUNITY_Community 30]]
- 5 edges to [[_COMMUNITY_Core Headers and Tests]]
- 2 edges to [[_COMMUNITY_Topology Reader]]
- 2 edges to [[_COMMUNITY_Edge Tessellation]]
- 2 edges to [[_COMMUNITY_Inspect Report Writer]]
- 1 edge to [[_COMMUNITY_JSON Writer]]
- 1 edge to [[_COMMUNITY_Model Check Results]]
- 1 edge to [[_COMMUNITY_Reader Core]]
- 1 edge to [[_COMMUNITY_Expected Face Loops]]
- 1 edge to [[_COMMUNITY_Expected Geometry Checks]]
- 1 edge to [[_COMMUNITY_Reader and CLI Tests]]

## Top bridge nodes
- [[Shell]] - degree 13, connects to 5 communities
- [[Face]] - degree 16, connects to 4 communities
- [[same_cycle()]] - degree 5, connects to 4 communities
- [[Solid]] - degree 9, connects to 3 communities
- [[write_shell()]] - degree 5, connects to 3 communities