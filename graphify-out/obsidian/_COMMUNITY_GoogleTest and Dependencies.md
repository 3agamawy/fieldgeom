---
type: community
members: 9
---

# GoogleTest and Dependencies

**Members:** 9 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:

- [[docsDECISIONS|docs/DECISIONS.md]]: 4
- [[testsCMakeLists.txt|tests/CMakeLists.txt]]: 3
- [[docsPROJECT_BRIEF|docs/PROJECT_BRIEF.md]]: 1
- [[specsTEST_PLAN|docs/specs/TEST_PLAN.md]]: 1
<!-- context:end -->

## Members
- [[Ask before copying third-party code or adopting a constraining licence; prefer permissive ones]] - rationale - docs/PROJECT_BRIEF.md
- [[GoogleTest 1.18.0 (BSD-3-Clause, tests only)]] - concept - docs/DECISIONS.md
- [[GoogleTest 1.18.0 is fetched at configure time and pinned by SHA-256; nothing is copied into the repository]] - rationale - tests/CMakeLists.txt
- [[GoogleTest cases are discovered by CTest and labelled unit]] - concept - tests/CMakeLists.txt
- [[T3 unit tests with GoogleTest, pinned by SHA-256 and downloaded at configure time]] - rationale - docs/DECISIONS.md
- [[T4 property tests use a small in-house seeded generator]] - rationale - docs/DECISIONS.md
- [[T9 dependencies are declared in CMake and pinned by content hash; nothing third-party is copied in]] - rationale - docs/DECISIONS.md
- [[Test tiers unit, property quick, property full, samples, Python, benchmark]] - concept - docs/specs/TEST_PLAN.md
- [[testsCMakeLists.txt]] - document - tests/CMakeLists.txt

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/GoogleTest_and_Dependencies
SORT file.name ASC
```

## Connections to other communities
- 3 edges to [[_COMMUNITY_Tooling Decisions]]
- 2 edges to [[_COMMUNITY_Web Stack Licences]]
- 1 edge to [[_COMMUNITY_Reader and CLI Tests]]
- 1 edge to [[_COMMUNITY_Product Readiness and Identity]]
- 1 edge to [[_COMMUNITY_Core Headers and Tests]]
- 1 edge to [[_COMMUNITY_Modules and Layering]]
- 1 edge to [[_COMMUNITY_Format Sources and Process]]
- 1 edge to [[_COMMUNITY_Benchmark Build and Tests]]
- 1 edge to [[_COMMUNITY_Test Plan Rules]]
- 1 edge to [[_COMMUNITY_Build Script and M0]]
- 1 edge to [[_COMMUNITY_Inspect Report Contract]]
- 1 edge to [[_COMMUNITY_Python Bindings Plan]]

## Top bridge nodes
- [[testsCMakeLists.txt]] - degree 7, connects to 5 communities
- [[GoogleTest 1.18.0 (BSD-3-Clause, tests only)]] - degree 5, connects to 3 communities
- [[Ask before copying third-party code or adopting a constraining licence; prefer permissive ones]] - degree 4, connects to 3 communities
- [[Test tiers unit, property quick, property full, samples, Python, benchmark]] - degree 3, connects to 1 community
- [[T3 unit tests with GoogleTest, pinned by SHA-256 and downloaded at configure time]] - degree 3, connects to 1 community