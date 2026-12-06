---
type: community
members: 17
---

# Expected Edge Data

**Members:** 17 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:

- [[importer.h|include/fieldgeom/io/importer.h]]: 9
- [[report_test.cpp|tests/report_test.cpp]]: 5
- names from outside the repository: 2
- [[vec.h|include/fieldgeom/core/vec.h]]: 1
<!-- context:end -->

## Members
- [[Box_1]] - code - tests/report_test.cpp
- [[Occurrence]] - code - include/fieldgeom/io/importer.h
- [[Placed]] - code - include/fieldgeom/io/importer.h
- [[Transform]] - code - include/fieldgeom/core/vec.h
- [[component_1]] - code - include/fieldgeom/io/importer.h
- [[component_2]] - code - include/fieldgeom/io/importer.h
- [[max]] - code - tests/report_test.cpp
- [[min]] - code - tests/report_test.cpp
- [[name_1]] - code - include/fieldgeom/io/importer.h
- [[path_2]] - code - include/fieldgeom/io/importer.h
- [[placed_2]] - code - tests/report_test.cpp
- [[source]] - code - include/fieldgeom/io/importer.h
- [[to_parent]] - code - include/fieldgeom/io/importer.h
- [[to_root]] - code - include/fieldgeom/io/importer.h
- [[uint32_t]] - code
- [[uint64_t]] - code
- [[walk()]] - code - tests/report_test.cpp

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Expected_Edge_Data
SORT file.name ASC
```

## Connections to other communities
- 5 edges to [[_COMMUNITY_Geometry Reader]]
- 3 edges to [[_COMMUNITY_Community 41]]
- 2 edges to [[_COMMUNITY_Community 30]]
- 2 edges to [[_COMMUNITY_Community 40]]
- 1 edge to [[_COMMUNITY_Real Files Tests]]
- 1 edge to [[_COMMUNITY_Community 69]]
- 1 edge to [[_COMMUNITY_Expected Shell Data]]
- 1 edge to [[_COMMUNITY_B-rep Topology Types]]
- 1 edge to [[_COMMUNITY_Community 131]]

## Top bridge nodes
- [[Occurrence]] - degree 14, connects to 6 communities
- [[walk()]] - degree 8, connects to 3 communities
- [[Placed]] - degree 8, connects to 2 communities
- [[Box_1]] - degree 7, connects to 2 communities
- [[Transform]] - degree 4, connects to 1 community