---
type: community
members: 15
---

# Community 94

**Members:** 15 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:
<!-- context:end -->

## Members
- [[Ask before copying third-party code or adopting a constraining licence; prefer permissive ones]] - rationale - docs/PROJECT_BRIEF.md
- [[C++20 without extensions, compile commands exported, options FG_BUILD_TESTS and FG_BUILD_BENCH]] - concept - CMakeLists.txt
- [[Compiler settings C++20, warnings as errors (W4 WX permissive-), fpprecise, no fast-math]] - concept - docs/specs/M0.md
- [[GoogleTest 1.18.0 (BSD-3-Clause, tests only)]] - concept - docs/DECISIONS.md
- [[GoogleTest 1.18.0 is fetched at configure time and pinned by SHA-256; nothing is copied into the repository]] - rationale - tests/CMakeLists.txt
- [[GoogleTest cases are discovered by CTest and labelled unit]] - concept - tests/CMakeLists.txt
- [[T1 CMake 3.24 or later, Ninja, CMake presets]] - rationale - docs/DECISIONS.md
- [[T2 MSVC is the primary compiler, clang-cl the second]] - rationale - docs/DECISIONS.md
- [[T3 unit tests with GoogleTest, pinned by SHA-256 and downloaded at configure time]] - rationale - docs/DECISIONS.md
- [[T4 property tests use a small in-house seeded generator]] - rationale - docs/DECISIONS.md
- [[T7 clang-format 16 with a committed .clang-format]] - rationale - docs/DECISIONS.md
- [[T9 dependencies are declared in CMake and pinned by content hash; nothing third-party is copied in]] - rationale - docs/DECISIONS.md
- [[Test tiers unit, property quick, property full, samples, Python, benchmark]] - concept - docs/specs/TEST_PLAN.md
- [[Toolchain from VS Build Tools 2022 MSVC 19.37, clang-cl 16.0.5, CMake 3.26.4, Ninja 1.11.0, clang-format 16.0.5, none on PATH]] - concept - docs/ENVIRONMENT.md
- [[Tooling decisions (T1 to T12)]] - concept - docs/DECISIONS.md

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Community_94
SORT file.name ASC
```

## Connections to other communities
- 6 edges to [[_COMMUNITY_Web Stack Licences]]
- 3 edges to [[_COMMUNITY_Brief, Phases and Plan]]
- 2 edges to [[_COMMUNITY_Reader and CLI Tests]]
- 2 edges to [[_COMMUNITY_Community 143]]
- 1 edge to [[_COMMUNITY_Product Readiness and Identity]]
- 1 edge to [[_COMMUNITY_Community 147]]
- 1 edge to [[_COMMUNITY_Face-Set Leaf and Numerics]]
- 1 edge to [[_COMMUNITY_Fixture Generator Geometry]]
- 1 edge to [[_COMMUNITY_GPU Plan and Thesis Check]]
- 1 edge to [[_COMMUNITY_Format Sources and Process]]
- 1 edge to [[_COMMUNITY_Community 51]]

## Top bridge nodes
- [[Tooling decisions (T1 to T12)]] - degree 13, connects to 5 communities
- [[Ask before copying third-party code or adopting a constraining licence; prefer permissive ones]] - degree 4, connects to 3 communities
- [[GoogleTest 1.18.0 (BSD-3-Clause, tests only)]] - degree 5, connects to 2 communities
- [[Compiler settings C++20, warnings as errors (W4 WX permissive-), fpprecise, no fast-math]] - degree 4, connects to 2 communities
- [[Toolchain from VS Build Tools 2022 MSVC 19.37, clang-cl 16.0.5, CMake 3.26.4, Ninja 1.11.0, clang-format 16.0.5, none on PATH]] - degree 4, connects to 1 community