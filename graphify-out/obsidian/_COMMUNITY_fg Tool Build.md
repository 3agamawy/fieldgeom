---
type: community
members: 16
---

# fg Tool Build

**Members:** 16 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:

- names from outside the repository: 6
- [[appsCMakeLists.txt|apps/CMakeLists.txt]]: 4
- [[core_test.cpp|tests/core_test.cpp]]: 3
- [[fgmain.cpp|apps/fg/main.cpp]]: 2
- [[README|README.md]]: 1
<!-- context:end -->

## Members
- [[The commands of fg are a library (cli, view and the embedded page), so the tests can run them; both are clients of the facade]] - rationale - apps/CMakeLists.txt
- [[The executable fg, from main.cpp, linked to the command library]] - concept - apps/CMakeLists.txt
- [[The page of fg view is embedded in the tool as bytes at build time]] - concept - apps/CMakeLists.txt
- [[Trying it fg inspect and fg view on a generated test model; exit codes 0, 2 and 1]] - concept - README.md
- [[appsCMakeLists.txt]] - document - apps/CMakeLists.txt
- [[core_test.cpp]] - code - tests/core_test.cpp
- [[cstdio]] - concept
- [[fcntl]] - concept
- [[fgmain.cpp]] - code - apps/fg/main.cpp
- [[io]] - concept
- [[limits]] - concept
- [[main()_1]] - code - apps/fg/main.cpp
- [[mt19937_64]] - code
- [[random]] - concept
- [[random_vec()]] - code - tests/core_test.cpp
- [[uniform()_1]] - code - tests/core_test.cpp

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/fg_Tool_Build
SORT file.name ASC
```

## Connections to other communities
- 15 edges to [[_COMMUNITY_Core Headers and Tests]]
- 8 edges to [[_COMMUNITY_Reader and CLI Tests]]
- 2 edges to [[_COMMUNITY_Core Unit Tests]]
- 2 edges to [[_COMMUNITY_Modules and Layering]]
- 2 edges to [[_COMMUNITY_View Page and Decisions]]
- 2 edges to [[_COMMUNITY_Cost Plan and README]]
- 1 edge to [[_COMMUNITY_Vectors and Frames]]
- 1 edge to [[_COMMUNITY_Inspect Report Writer]]
- 1 edge to [[_COMMUNITY_Library Sources and Version]]
- 1 edge to [[_COMMUNITY_Harness JSON Output]]
- 1 edge to [[_COMMUNITY_Schema Classification]]
- 1 edge to [[_COMMUNITY_Inspect Report Contract]]
- 1 edge to [[_COMMUNITY_Fixture Generator Geometry]]
- 1 edge to [[_COMMUNITY_Product Readiness and Identity]]
- 1 edge to [[_COMMUNITY_Benchmark Build and Tests]]

## Top bridge nodes
- [[cstdio]] - degree 10, connects to 6 communities
- [[fgmain.cpp]] - degree 11, connects to 4 communities
- [[The commands of fg are a library (cli, view and the embedded page), so the tests can run them; both are clients of the facade]] - degree 6, connects to 4 communities
- [[core_test.cpp]] - degree 15, connects to 3 communities
- [[random_vec()]] - degree 5, connects to 2 communities