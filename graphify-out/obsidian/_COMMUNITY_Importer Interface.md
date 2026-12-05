---
type: community
members: 23
---

# Importer Interface

**Members:** 23 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:

- [[importer.h|include/fieldgeom/io/importer.h]]: 8
- [[source.h|include/fieldgeom/io/source.h]]: 5
- [[reader.cpp|src/step/reader.cpp]]: 4
- [[docsARCHITECTURE|docs/ARCHITECTURE.md]]: 2
- names from outside the repository: 1
- [[engine.cpp|src/api/engine.cpp]]: 1
- [[source.cpp|src/io/source.cpp]]: 1
- [[api_test.cpp|tests/api_test.cpp]]: 1
<!-- context:end -->

## Members
- [[dot-import()_1]] - code - include/fieldgeom/io/importer.h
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
- [[Importers, exporters and diagnostics (section 12.5) Importer, Diagnostic, ImportResult]] - concept - docs/ARCHITECTURE.md
- [[Probe]] - code - include/fieldgeom/io/importer.h
- [[STL is the second importer (P4) a triangle mesh is a face set of planar faces]] - concept - docs/ARCHITECTURE.md
- [[StepImporter]] - code - src/step/reader.cpp
- [[detail]] - code - include/fieldgeom/io/importer.h
- [[make_importer()]] - code - src/step/reader.cpp
- [[read_all()]] - code - src/io/source.cpp
- [[recognized]] - code - include/fieldgeom/io/importer.h
- [[unique_ptr_1]] - code

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Importer_Interface
SORT file.name ASC
```

## Connections to other communities
- 4 edges to [[_COMMUNITY_Job Context]]
- 4 edges to [[_COMMUNITY_Import Job Internals]]
- 4 edges to [[_COMMUNITY_Reader Main Pass]]
- 3 edges to [[_COMMUNITY_Byte Sources]]
- 3 edges to [[_COMMUNITY_Core Headers and Tests]]
- 3 edges to [[_COMMUNITY_Engine Import Jobs]]
- 3 edges to [[_COMMUNITY_Product Readiness and Identity]]
- 2 edges to [[_COMMUNITY_View Page Builder]]
- 2 edges to [[_COMMUNITY_Engine Facade]]
- 2 edges to [[_COMMUNITY_Library Sources and Version]]
- 1 edge to [[_COMMUNITY_Diagnostic Record]]
- 1 edge to [[_COMMUNITY_Part Record]]
- 1 edge to [[_COMMUNITY_Core Unit Tests]]
- 1 edge to [[_COMMUNITY_B-rep Model Geometry]]
- 1 edge to [[_COMMUNITY_Diagnostics Counts]]
- 1 edge to [[_COMMUNITY_Importer Registry Tests]]
- 1 edge to [[_COMMUNITY_Modules and Layering]]
- 1 edge to [[_COMMUNITY_No Silent Skips]]

## Top bridge nodes
- [[ByteSource]] - degree 18, connects to 7 communities
- [[Importers, exporters and diagnostics (section 12.5) Importer, Diagnostic, ImportResult]] - degree 9, connects to 5 communities
- [[dot-import()_3]] - degree 9, connects to 4 communities
- [[Importer]] - degree 11, connects to 3 communities
- [[Probe]] - degree 6, connects to 2 communities