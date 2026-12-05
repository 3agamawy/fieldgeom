---
type: community
members: 26
---

# Engine Facade

**Members:** 26 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:

- [[engine.h|include/fieldgeom/api/engine.h]]: 12
- [[engine.cpp|src/api/engine.cpp]]: 6
- names from outside the repository: 4
- [[importer.h|include/fieldgeom/io/importer.h]]: 2
- [[docsPRODUCT_ROADMAP|docs/PRODUCT_ROADMAP.md]]: 1
- [[docsTASKS|docs/TASKS.md]]: 1
<!-- context:end -->

## Members
- [[dot-Engine()]] - code - include/fieldgeom/api/engine.h
- [[dot-add()_1]] - code - include/fieldgeom/api/engine.h
- [[dot-create()]] - code - include/fieldgeom/api/engine.h
- [[dot-find()]] - code - include/fieldgeom/api/engine.h
- [[dot-import()]] - code - include/fieldgeom/api/engine.h
- [[dot-import_file()]] - code - include/fieldgeom/api/engine.h
- [[dot-importers()]] - code - include/fieldgeom/api/engine.h
- [[dot-list()]] - code - include/fieldgeom/api/engine.h
- [[Engine]] - code - include/fieldgeom/api/engine.h
- [[Enginecreate()]] - code - src/api/engine.cpp
- [[Engineimport()]] - code - src/api/engine.cpp
- [[Engineimport_file()]] - code - src/api/engine.cpp
- [[EngineConfig]] - code - include/fieldgeom/api/engine.h
- [[Hook P1 and P2 engine facade, job context and command log exist from the first import; the project file has a schema version]] - concept - docs/PRODUCT_ROADMAP.md
- [[ImportOptions]] - code - include/fieldgeom/io/importer.h
- [[ImporterRegistry]] - code - include/fieldgeom/api/engine.h
- [[ImporterRegistryadd()]] - code - src/api/engine.cpp
- [[ImporterRegistrylist()]] - code - src/api/engine.cpp
- [[P1.10 engine facade, importer registry, import as a job]] - concept - docs/TASKS.md
- [[importers_]] - code - include/fieldgeom/api/engine.h
- [[max_bytes]] - code - include/fieldgeom/io/importer.h
- [[thread_1]] - code - src/api/engine.cpp
- [[unique_ptr_2]] - code
- [[unique_ptr_3]] - code
- [[vector_20]] - code
- [[vector_21]] - code

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Engine_Facade
SORT file.name ASC
```

## Connections to other communities
- 6 edges to [[_COMMUNITY_Engine Import Jobs]]
- 5 edges to [[_COMMUNITY_Importer Interface]]
- 5 edges to [[_COMMUNITY_Import Job Internals]]
- 5 edges to [[_COMMUNITY_Community 120]]
- 4 edges to [[_COMMUNITY_Core Headers and Tests]]
- 3 edges to [[_COMMUNITY_Community 18]]
- 3 edges to [[_COMMUNITY_Step 1 Commands and Report]]
- 2 edges to [[_COMMUNITY_Job Context]]
- 2 edges to [[_COMMUNITY_Face-Set Leaf and Numerics]]
- 1 edge to [[_COMMUNITY_Assembly Data Model]]
- 1 edge to [[_COMMUNITY_Community 0]]
- 1 edge to [[_COMMUNITY_API Tests]]
- 1 edge to [[_COMMUNITY_Community 128]]
- 1 edge to [[_COMMUNITY_Product Readiness and Identity]]
- 1 edge to [[_COMMUNITY_CAM, CMM and Queries]]

## Top bridge nodes
- [[Engine]] - degree 19, connects to 6 communities
- [[ImportOptions]] - degree 9, connects to 6 communities
- [[Hook P1 and P2 engine facade, job context and command log exist from the first import; the project file has a schema version]] - degree 5, connects to 4 communities
- [[ImporterRegistry]] - degree 16, connects to 3 communities
- [[Engineimport_file()]] - degree 8, connects to 3 communities