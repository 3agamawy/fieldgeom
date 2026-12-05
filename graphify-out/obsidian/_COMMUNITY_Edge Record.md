---
type: community
members: 8
---

# Edge Record

**Members:** 8 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:

- [[model.h|include/fieldgeom/brep/model.h]]: 8
<!-- context:end -->

## Members
- [[Edge]] - code - include/fieldgeom/brep/model.h
- [[curve_1]] - code - include/fieldgeom/brep/model.h
- [[same_sense]] - code - include/fieldgeom/brep/model.h
- [[source]] - code - include/fieldgeom/brep/model.h
- [[t0]] - code - include/fieldgeom/brep/model.h
- [[t1]] - code - include/fieldgeom/brep/model.h
- [[v0]] - code - include/fieldgeom/brep/model.h
- [[v1]] - code - include/fieldgeom/brep/model.h

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Edge_Record
SORT file.name ASC
```

## Connections to other communities
- 2 edges to [[_COMMUNITY_B-rep Topology Types]]
- 2 edges to [[_COMMUNITY_B-rep Model Geometry]]
- 2 edges to [[_COMMUNITY_Edge Tessellation]]
- 1 edge to [[_COMMUNITY_Reader Main Pass]]
- 1 edge to [[_COMMUNITY_Core Headers and Tests]]

## Top bridge nodes
- [[Edge]] - degree 15, connects to 5 communities