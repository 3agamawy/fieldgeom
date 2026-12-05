---
type: community
members: 17
---

# Library Sources and Version

**Members:** 17 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:

- [[version.h|include/fieldgeom/version.h]]: 5
- [[source.cpp|src/io/source.cpp]]: 3
- [[version.cpp|src/version.cpp]]: 3
- [[CMakeLists.txt|CMakeLists.txt]]: 2
- names from outside the repository: 1
- [[model.cpp|src/brep/model.cpp]]: 1
- [[job.cpp|src/core/job.cpp]]: 1
- [[importer.cpp|src/io/importer.cpp]]: 1
<!-- context:end -->

## Members
- [[FileSourceFileSource()]] - code - src/io/source.cpp
- [[MemorySourceMemorySource()]] - code - src/io/source.cpp
- [[One static library, fieldgeom, with sources grouped by module; the layering test, not separate targets, checks which module may include which]] - rationale - CMakeLists.txt
- [[Project version 0.0.1, passed to the library as definitions]] - concept - CMakeLists.txt
- [[Version]] - code - include/fieldgeom/version.h
- [[importer.cpp]] - code - src/io/importer.cpp
- [[job.cpp]] - code - src/core/job.cpp
- [[major_version]] - code - include/fieldgeom/version.h
- [[minor_version]] - code - include/fieldgeom/version.h
- [[model.cpp]] - code - src/brep/model.cpp
- [[patch_version]] - code - include/fieldgeom/version.h
- [[source.cpp]] - code - src/io/source.cpp
- [[string_14]] - code
- [[version()]] - code - src/version.cpp
- [[version.cpp]] - code - src/version.cpp
- [[version.h]] - code - include/fieldgeom/version.h
- [[version_string()]] - code - src/version.cpp

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Library_Sources_and_Version
SORT file.name ASC
```

## Connections to other communities
- 7 edges to [[_COMMUNITY_Core Headers and Tests]]
- 3 edges to [[_COMMUNITY_Inspect Report Writer]]
- 3 edges to [[_COMMUNITY_Modules and Layering]]
- 2 edges to [[_COMMUNITY_Job Context]]
- 2 edges to [[_COMMUNITY_Byte Sources]]
- 2 edges to [[_COMMUNITY_Importer Interface]]
- 2 edges to [[_COMMUNITY_Topology Checks]]
- 2 edges to [[_COMMUNITY_Reader and CLI Tests]]
- 2 edges to [[_COMMUNITY_Exchange-File Parser]]
- 2 edges to [[_COMMUNITY_Benchmark Build and Tests]]
- 1 edge to [[_COMMUNITY_Benchmark Harness API]]
- 1 edge to [[_COMMUNITY_Surface and Curve Kinds]]
- 1 edge to [[_COMMUNITY_Step 1 Commands and Report]]
- 1 edge to [[_COMMUNITY_Model Extent]]
- 1 edge to [[_COMMUNITY_Engine Import Jobs]]
- 1 edge to [[_COMMUNITY_Edge Tessellation]]
- 1 edge to [[_COMMUNITY_Diagnostic Severity]]
- 1 edge to [[_COMMUNITY_JSON Writer]]
- 1 edge to [[_COMMUNITY_fg Tool Build]]
- 1 edge to [[_COMMUNITY_Reader Main Pass]]
- 1 edge to [[_COMMUNITY_Harness JSON Output]]
- 1 edge to [[_COMMUNITY_Schema Classification]]
- 1 edge to [[_COMMUNITY_Assembly Reader]]
- 1 edge to [[_COMMUNITY_Geometry Reader]]
- 1 edge to [[_COMMUNITY_Units Reader]]
- 1 edge to [[_COMMUNITY_Topology Reader]]

## Top bridge nodes
- [[One static library, fieldgeom, with sources grouped by module; the layering test, not separate targets, checks which module may include which]] - degree 23, connects to 16 communities
- [[source.cpp]] - degree 12, connects to 6 communities
- [[model.cpp]] - degree 4, connects to 3 communities
- [[importer.cpp]] - degree 4, connects to 3 communities
- [[version.h]] - degree 6, connects to 2 communities