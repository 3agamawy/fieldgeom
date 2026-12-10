---
type: community
members: 42
---

# Community 169

**Members:** 42 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:
<!-- context:end -->

## Members
- [[Benchmark harness contract every result records time and accuracy fields, in one JSON document]] - rationale - docs/specs/M0.md
- [[CMakeLists.txt]] - document - CMakeLists.txt
- [[FileSourceFileSource()]] - code - src/io/source.cpp
- [[M0 pass criteria a clean build and passing tests on both presets, an empty benchmark document, the format check]] - concept - docs/specs/M0.md
- [[MemorySourceMemorySource()]] - code - src/io/source.cpp
- [[One static library, fieldgeom, with sources grouped by module; the layering test, not separate targets, checks which module may include which]] - rationale - CMakeLists.txt
- [[Project version 0.0.1, passed to the library as definitions]] - concept - CMakeLists.txt
- [[Smoke]] - code
- [[T5 benchmarks use an in-house harness with JSON output]] - rationale - docs/DECISIONS.md
- [[TEST()_9]] - code - tests/smoke_test.cpp
- [[Test bench.empty_harness with a filter that matches nothing the harness still writes a valid document]] - concept - bench/CMakeLists.txt
- [[Test layering which module may include which]] - concept - tests/CMakeLists.txt
- [[The bench folder comes before the tests, because the harness has unit tests of its own]] - concept - CMakeLists.txt
- [[The benchmark harness is a library so that it can be unit tested]] - rationale - bench/CMakeLists.txt
- [[The commands of fg are a library (cli, probe, features, the model loader, view, its slices and the embedded page), so the tests can run them; both are clients of the facade]] - rationale - apps/CMakeLists.txt
- [[The executable fg, from main.cpp, linked to the command library]] - concept - apps/CMakeLists.txt
- [[The harness records the compiler and the build type with every run]] - concept - bench/CMakeLists.txt
- [[Version]] - code - include/fieldgeom/version.h
- [[VersionMatchesBuild]] - code
- [[appsCMakeLists.txt]] - document - apps/CMakeLists.txt
- [[benchCMakeLists.txt]] - document - bench/CMakeLists.txt
- [[fcntl]] - concept
- [[fg inspect run as a user starts it on four test models the output equals the stored report byte for byte and the exit code says whether there are errors]] - concept - tests/CMakeLists.txt
- [[fgmain.cpp]] - code - apps/fg/main.cpp
- [[harness.cpp]] - code - bench/harness.cpp
- [[importer.cpp]] - code - src/io/importer.cpp
- [[io]] - concept
- [[job.cpp]] - code - src/core/job.cpp
- [[main()_2]] - code - apps/fg/main.cpp
- [[major_version]] - code - include/fieldgeom/version.h
- [[minor_version]] - code - include/fieldgeom/version.h
- [[patch_version]] - code - include/fieldgeom/version.h
- [[psapi]] - concept
- [[resource_1]] - concept
- [[smoke_test.cpp]] - code - tests/smoke_test.cpp
- [[source.cpp]] - code - src/io/source.cpp
- [[string_27]] - code
- [[system_error]] - concept
- [[testsCMakeLists.txt]] - document - tests/CMakeLists.txt
- [[version()]] - code - src/version.cpp
- [[version.cpp]] - code - src/version.cpp
- [[version.h]] - code - include/fieldgeom/version.h

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Community_169
SORT file.name ASC
```

## Connections to other communities
- 21 edges to [[_COMMUNITY_Community 92]]
- 10 edges to [[_COMMUNITY_Community 294]]
- 7 edges to [[_COMMUNITY_Community 225]]
- 6 edges to [[_COMMUNITY_Community 50]]
- 5 edges to [[_COMMUNITY_Community 310]]
- 5 edges to [[_COMMUNITY_Community 329]]
- 5 edges to [[_COMMUNITY_Community 201]]
- 5 edges to [[_COMMUNITY_Community 36]]
- 4 edges to [[_COMMUNITY_Community 129]]
- 3 edges to [[_COMMUNITY_Community 353]]
- 3 edges to [[_COMMUNITY_Community 78]]
- 2 edges to [[_COMMUNITY_Community 304]]
- 2 edges to [[_COMMUNITY_Community 314]]
- 2 edges to [[_COMMUNITY_Community 241]]
- 2 edges to [[_COMMUNITY_Community 215]]
- 2 edges to [[_COMMUNITY_Community 88]]
- 2 edges to [[_COMMUNITY_Community 184]]
- 2 edges to [[_COMMUNITY_Community 7]]
- 2 edges to [[_COMMUNITY_Community 3]]
- 1 edge to [[_COMMUNITY_Community 53]]
- 1 edge to [[_COMMUNITY_Community 40]]
- 1 edge to [[_COMMUNITY_Community 301]]
- 1 edge to [[_COMMUNITY_Community 270]]
- 1 edge to [[_COMMUNITY_Community 55]]
- 1 edge to [[_COMMUNITY_Community 19]]
- 1 edge to [[_COMMUNITY_Community 149]]
- 1 edge to [[_COMMUNITY_Community 10]]
- 1 edge to [[_COMMUNITY_Community 81]]
- 1 edge to [[_COMMUNITY_Community 334]]
- 1 edge to [[_COMMUNITY_Community 152]]
- 1 edge to [[_COMMUNITY_Community 243]]
- 1 edge to [[_COMMUNITY_Community 255]]
- 1 edge to [[_COMMUNITY_Community 284]]
- 1 edge to [[_COMMUNITY_Community 16]]

## Top bridge nodes
- [[One static library, fieldgeom, with sources grouped by module; the layering test, not separate targets, checks which module may include which]] - degree 26, connects to 18 communities
- [[harness.cpp]] - degree 30, connects to 9 communities
- [[source.cpp]] - degree 12, connects to 7 communities
- [[The commands of fg are a library (cli, probe, features, the model loader, view, its slices and the embedded page), so the tests can run them; both are clients of the facade]] - degree 8, connects to 5 communities
- [[fgmain.cpp]] - degree 11, connects to 4 communities