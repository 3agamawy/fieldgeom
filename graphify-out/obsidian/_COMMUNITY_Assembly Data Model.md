---
type: community
members: 24
---

# Assembly Data Model

**Members:** 24 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:

- [[importer.h|include/fieldgeom/io/importer.h]]: 21
- names from outside the repository: 3
<!-- context:end -->

## Members
- [[Assembly]] - code - include/fieldgeom/io/importer.h
- [[Component]] - code - include/fieldgeom/io/importer.h
- [[ImporterInfo]] - code - include/fieldgeom/io/importer.h
- [[Occurrence]] - code - include/fieldgeom/io/importer.h
- [[Placed]] - code - include/fieldgeom/io/importer.h
- [[children]] - code - include/fieldgeom/io/importer.h
- [[component_1]] - code - include/fieldgeom/io/importer.h
- [[component_2]] - code - include/fieldgeom/io/importer.h
- [[components]] - code - include/fieldgeom/io/importer.h
- [[extensions]] - code - include/fieldgeom/io/importer.h
- [[int32_t]] - code
- [[name_9]] - code - include/fieldgeom/io/importer.h
- [[name_10]] - code - include/fieldgeom/io/importer.h
- [[name_11]] - code - include/fieldgeom/io/importer.h
- [[part_2]] - code - include/fieldgeom/io/importer.h
- [[path_1]] - code - include/fieldgeom/io/importer.h
- [[roots]] - code - include/fieldgeom/io/importer.h
- [[source_4]] - code - include/fieldgeom/io/importer.h
- [[source_5]] - code - include/fieldgeom/io/importer.h
- [[to_parent]] - code - include/fieldgeom/io/importer.h
- [[to_root]] - code - include/fieldgeom/io/importer.h
- [[uint32_t_5]] - code
- [[vector_10]] - code
- [[version_1]] - code - include/fieldgeom/io/importer.h

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Assembly_Data_Model
SORT file.name ASC
```

## Connections to other communities
- 5 edges to [[_COMMUNITY_Core Headers and Tests]]
- 3 edges to [[_COMMUNITY_Inspect Report Writer]]
- 3 edges to [[_COMMUNITY_Part Record]]
- 2 edges to [[_COMMUNITY_Community 123]]
- 2 edges to [[_COMMUNITY_Community 30]]
- 2 edges to [[_COMMUNITY_Assembly Reader]]
- 1 edge to [[_COMMUNITY_Model Extent]]
- 1 edge to [[_COMMUNITY_Community 10]]
- 1 edge to [[_COMMUNITY_Engine Facade]]
- 1 edge to [[_COMMUNITY_Community 16]]
- 1 edge to [[_COMMUNITY_Importer Registry Tests]]

## Top bridge nodes
- [[ImporterInfo]] - degree 9, connects to 5 communities
- [[Occurrence]] - degree 11, connects to 4 communities
- [[Assembly]] - degree 10, connects to 4 communities
- [[Component]] - degree 11, connects to 3 communities
- [[Placed]] - degree 8, connects to 2 communities