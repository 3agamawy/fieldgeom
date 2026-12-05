---
type: community
members: 17
---

# Importer Interface

**Members:** 17 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:

- [[source.h|include/fieldgeom/io/source.h]]: 5
- [[importer.h|include/fieldgeom/io/importer.h]]: 4
- [[reader.cpp|src/step/reader.cpp]]: 4
- names from outside the repository: 1
- [[engine.cpp|src/api/engine.cpp]]: 1
- [[source.cpp|src/io/source.cpp]]: 1
- [[api_test.cpp|tests/api_test.cpp]]: 1
<!-- context:end -->

## Members
- [[dot-import()_3]] - code - src/step/reader.cpp
- [[dot-info()]] - code - include/fieldgeom/io/importer.h
- [[dot-name()]] - code - include/fieldgeom/io/source.h
- [[dot-probe()]] - code - include/fieldgeom/io/importer.h
- [[dot-probe()_1]] - code - tests/api_test.cpp
- [[dot-probe()_2]] - code - src/step/reader.cpp
- [[dot-read_at()]] - code - include/fieldgeom/io/source.h
- [[dot-size()]] - code - include/fieldgeom/io/source.h
- [[dot-~ByteSource()]] - code - include/fieldgeom/io/source.h
- [[dot-~Importer()]] - code - include/fieldgeom/io/importer.h
- [[ByteSource]] - code - include/fieldgeom/io/source.h
- [[Importer]] - code - include/fieldgeom/io/importer.h
- [[ImporterRegistryfind()]] - code - src/api/engine.cpp
- [[StepImporter]] - code - src/step/reader.cpp
- [[make_importer()]] - code - src/step/reader.cpp
- [[read_all()]] - code - src/io/source.cpp
- [[unique_ptr_1]] - code

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Importer_Interface
SORT file.name ASC
```

## Connections to other communities
- 5 edges to [[_COMMUNITY_Engine Facade]]
- 4 edges to [[_COMMUNITY_Import Job Internals]]
- 4 edges to [[_COMMUNITY_Community 16]]
- 3 edges to [[_COMMUNITY_Byte Sources]]
- 3 edges to [[_COMMUNITY_Job Context]]
- 2 edges to [[_COMMUNITY_Part Record]]
- 2 edges to [[_COMMUNITY_Core Headers and Tests]]
- 2 edges to [[_COMMUNITY_Product Readiness and Identity]]
- 2 edges to [[_COMMUNITY_Community 60]]
- 1 edge to [[_COMMUNITY_Inspect Report Writer]]
- 1 edge to [[_COMMUNITY_Core Unit Tests]]
- 1 edge to [[_COMMUNITY_Topology Checks]]
- 1 edge to [[_COMMUNITY_Diagnostics Counts]]
- 1 edge to [[_COMMUNITY_Importer Registry Tests]]
- 1 edge to [[_COMMUNITY_Community 120]]

## Top bridge nodes
- [[ByteSource]] - degree 18, connects to 7 communities
- [[dot-import()_3]] - degree 9, connects to 5 communities
- [[Importer]] - degree 11, connects to 4 communities
- [[StepImporter]] - degree 6, connects to 2 communities
- [[read_all()]] - degree 6, connects to 2 communities