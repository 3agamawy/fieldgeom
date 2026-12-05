---
type: community
members: 22
---

# Engine Facade

**Members:** 22 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:

- [[engine.h|include/fieldgeom/api/engine.h]]: 16
- names from outside the repository: 3
- [[docsPRODUCT_ROADMAP|docs/PRODUCT_ROADMAP.md]]: 1
- [[docsTASKS|docs/TASKS.md]]: 1
- [[engine.cpp|src/api/engine.cpp]]: 1
<!-- context:end -->

## Members
- [[dot-Engine()]] - code - include/fieldgeom/api/engine.h
- [[dot-add()_1]] - code - include/fieldgeom/api/engine.h
- [[dot-create()]] - code - include/fieldgeom/api/engine.h
- [[dot-find()]] - code - include/fieldgeom/api/engine.h
- [[dot-import_file()]] - code - include/fieldgeom/api/engine.h
- [[dot-importers()]] - code - include/fieldgeom/api/engine.h
- [[dot-list()]] - code - include/fieldgeom/api/engine.h
- [[dot-version()]] - code - include/fieldgeom/api/engine.h
- [[ApiVersion]] - code - include/fieldgeom/api/engine.h
- [[Engine]] - code - include/fieldgeom/api/engine.h
- [[Enginecreate()]] - code - src/api/engine.cpp
- [[EngineConfig]] - code - include/fieldgeom/api/engine.h
- [[Hook P1 and P2 engine facade, job context and command log exist from the first import; the project file has a schema version]] - concept - docs/PRODUCT_ROADMAP.md
- [[ImporterRegistry]] - code - include/fieldgeom/api/engine.h
- [[P1.10 engine facade, importer registry, import as a job]] - concept - docs/TASKS.md
- [[importers_]] - code - include/fieldgeom/api/engine.h
- [[major]] - code - include/fieldgeom/api/engine.h
- [[minor]] - code - include/fieldgeom/api/engine.h
- [[patch]] - code - include/fieldgeom/api/engine.h
- [[uint16_t]] - code
- [[unique_ptr_2]] - code
- [[vector_13]] - code

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Engine_Facade
SORT file.name ASC
```

## Connections to other communities
- 8 edges to [[_COMMUNITY_Engine Import Jobs]]
- 4 edges to [[_COMMUNITY_Core Headers and Tests]]
- 3 edges to [[_COMMUNITY_Product Readiness and Identity]]
- 2 edges to [[_COMMUNITY_Importer Interface]]
- 2 edges to [[_COMMUNITY_Step 1 Commands and Report]]
- 2 edges to [[_COMMUNITY_P1 Work Items]]
- 1 edge to [[_COMMUNITY_Import Job Internals]]
- 1 edge to [[_COMMUNITY_Importer Registry Tests]]
- 1 edge to [[_COMMUNITY_Job Context]]
- 1 edge to [[_COMMUNITY_API Tests]]
- 1 edge to [[_COMMUNITY_Cost Plan and README]]
- 1 edge to [[_COMMUNITY_Open Questions and Later Items]]
- 1 edge to [[_COMMUNITY_Face-Set Leaf and Numerics]]

## Top bridge nodes
- [[Engine]] - degree 19, connects to 6 communities
- [[ImporterRegistry]] - degree 16, connects to 5 communities
- [[Hook P1 and P2 engine facade, job context and command log exist from the first import; the project file has a schema version]] - degree 5, connects to 4 communities
- [[ApiVersion]] - degree 7, connects to 2 communities
- [[P1.10 engine facade, importer registry, import as a job]] - degree 4, connects to 2 communities