---
type: community
members: 8
---

# Tooling Decisions

**Members:** 8 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:

- [[docsDECISIONS|docs/DECISIONS.md]]: 5
- [[CMakeLists.txt|CMakeLists.txt]]: 1
- [[docsENVIRONMENT|docs/ENVIRONMENT.md]]: 1
- [[specsM0|docs/specs/M0.md]]: 1
<!-- context:end -->

## Members
- [[C++20 without extensions, compile commands exported, options FG_BUILD_TESTS and FG_BUILD_BENCH]] - concept - CMakeLists.txt
- [[Compiler settings C++20, warnings as errors (W4 WX permissive-), fpprecise, no fast-math]] - concept - docs/specs/M0.md
- [[T1 CMake 3.24 or later, Ninja, CMake presets]] - rationale - docs/DECISIONS.md
- [[T2 MSVC is the primary compiler, clang-cl the second]] - rationale - docs/DECISIONS.md
- [[T7 clang-format 16 with a committed .clang-format]] - rationale - docs/DECISIONS.md
- [[Toolchain from VS Build Tools 2022 MSVC 19.37, clang-cl 16.0.5, CMake 3.26.4, Ninja 1.11.0, clang-format 16.0.5, none on PATH]] - concept - docs/ENVIRONMENT.md
- [[Tooling decisions (T1 to T12)]] - concept - docs/DECISIONS.md
- [[docsDECISIONS]] - document - docs/DECISIONS.md

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Tooling_Decisions
SORT file.name ASC
```

## Connections to other communities
- 3 edges to [[_COMMUNITY_Web Stack Licences]]
- 3 edges to [[_COMMUNITY_GoogleTest and Dependencies]]
- 2 edges to [[_COMMUNITY_Benchmark Build and Tests]]
- 2 edges to [[_COMMUNITY_Build Script and M0]]
- 2 edges to [[_COMMUNITY_Face-Set Leaf and Numerics]]
- 1 edge to [[_COMMUNITY_Test Plan Rules]]
- 1 edge to [[_COMMUNITY_Python Bindings Plan]]
- 1 edge to [[_COMMUNITY_GPU Plan and Thesis Check]]
- 1 edge to [[_COMMUNITY_Cuts, Culling, User Decisions]]
- 1 edge to [[_COMMUNITY_Format Sources and Process]]
- 1 edge to [[_COMMUNITY_View Page and Decisions]]
- 1 edge to [[_COMMUNITY_Modules and Layering]]

## Top bridge nodes
- [[Tooling decisions (T1 to T12)]] - degree 13, connects to 6 communities
- [[docsDECISIONS]] - degree 7, connects to 6 communities
- [[Compiler settings C++20, warnings as errors (W4 WX permissive-), fpprecise, no fast-math]] - degree 4, connects to 2 communities
- [[Toolchain from VS Build Tools 2022 MSVC 19.37, clang-cl 16.0.5, CMake 3.26.4, Ninja 1.11.0, clang-format 16.0.5, none on PATH]] - degree 4, connects to 1 community
- [[C++20 without extensions, compile commands exported, options FG_BUILD_TESTS and FG_BUILD_BENCH]] - degree 3, connects to 1 community