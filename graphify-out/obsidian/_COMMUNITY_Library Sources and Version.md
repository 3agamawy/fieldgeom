---
type: community
members: 13
---

# Library Sources and Version

**Members:** 13 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:

- [[version.h|include/fieldgeom/version.h]]: 5
- [[version.cpp|src/version.cpp]]: 3
- names from outside the repository: 2
- [[smoke_test.cpp|tests/smoke_test.cpp]]: 2
- [[CMakeLists.txt|CMakeLists.txt]]: 1
<!-- context:end -->

## Members
- [[Project version 0.0.1, passed to the library as definitions]] - concept - CMakeLists.txt
- [[Smoke]] - code
- [[TEST()_9]] - code - tests/smoke_test.cpp
- [[Version]] - code - include/fieldgeom/version.h
- [[VersionMatchesBuild]] - code
- [[major_version]] - code - include/fieldgeom/version.h
- [[minor_version]] - code - include/fieldgeom/version.h
- [[patch_version]] - code - include/fieldgeom/version.h
- [[smoke_test.cpp]] - code - tests/smoke_test.cpp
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
- 2 edges to [[_COMMUNITY_Benchmark Harness API]]
- 2 edges to [[_COMMUNITY_Reader and CLI Tests]]
- 1 edge to [[_COMMUNITY_Step 1 Commands and Report]]
- 1 edge to [[_COMMUNITY_Topology Reader]]
- 1 edge to [[_COMMUNITY_Community 60]]
- 1 edge to [[_COMMUNITY_Core Headers and Tests]]
- 1 edge to [[_COMMUNITY_Benchmark Build and Tests]]
- 1 edge to [[_COMMUNITY_Community 94]]

## Top bridge nodes
- [[smoke_test.cpp]] - degree 6, connects to 4 communities
- [[version.h]] - degree 6, connects to 2 communities
- [[version_string()]] - degree 3, connects to 2 communities
- [[version.cpp]] - degree 5, connects to 1 community
- [[Project version 0.0.1, passed to the library as definitions]] - degree 3, connects to 1 community