---
type: community
members: 39
---

# Community 36

**Members:** 39 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:
<!-- context:end -->

## Members
- [[A C++ service, not a Python one]] - rationale - docs/ARCHITECTURE.md
- [[A project-local .venv holding pypdf, ignored by git]] - concept - docs/ENVIRONMENT.md
- [[Around it the facade grows to import, compile, evaluate; Python bindings; fg probe]] - concept - docs/specs/P2.md
- [[Ask before copying third-party code or adopting a constraining licence; prefer permissive ones]] - rationale - docs/PROJECT_BRIEF.md
- [[B3 Python packages for P2 go into the project's own .venv]] - concept - docs/OPEN_QUESTIONS.md
- [[GoogleTest 1.18.0 (BSD-3-Clause, tests only)]] - concept - docs/DECISIONS.md
- [[GoogleTest 1.18.0 is fetched at configure time and pinned by SHA-256; nothing is copied into the repository]] - rationale - tests/CMakeLists.txt
- [[GoogleTest cases are discovered by CTest and labelled unit]] - concept - tests/CMakeLists.txt
- [[Mongoose was checked and excluded (GPL version 2 or commercial)]] - concept - docs/DECISIONS.md
- [[P1 criterion 12 every real file under samples loads]] - concept - docs/specs/P1.md
- [[Proposed web stack and licences cpp-httplib, nlohmannjson, TypeScript, Vite, React, three.js; nothing copyleft]] - concept - docs/ARCHITECTURE.md
- [[Q4.4 DXF, DWG and PDF import]] - concept - docs/PRODUCT_ROADMAP.md
- [[R1 a fault is reported at the instance where it is found; what depends on it reports step.unusable]] - rationale - docs/DECISIONS.md
- [[R2 a part is one group of representations that describe the same shape]] - rationale - docs/DECISIONS.md
- [[Reader, report and view decisions as built in P1 (R1 to R9)]] - concept - docs/DECISIONS.md
- [[Server-sent events, not WebSockets]] - rationale - docs/ARCHITECTURE.md
- [[T11 web stack for P4 a C++ service with cpp-httplib and nlohmannjson, server-sent events, TypeScript with React, three.js and Vite]] - rationale - docs/DECISIONS.md
- [[T12 a licence report of the whole dependency tree before any npm package is adopted]] - rationale - docs/DECISIONS.md
- [[T1 CMake 3.24 or later, Ninja, CMake presets]] - rationale - docs/DECISIONS.md
- [[T2 MSVC is the primary compiler, clang-cl the second]] - rationale - docs/DECISIONS.md
- [[T3 unit tests with GoogleTest, pinned by SHA-256 and downloaded at configure time]] - rationale - docs/DECISIONS.md
- [[T4 property tests use a small in-house seeded generator]] - rationale - docs/DECISIONS.md
- [[T6 Python bindings with nanobind]] - rationale - docs/DECISIONS.md
- [[T7 clang-format 16 with a committed .clang-format]] - rationale - docs/DECISIONS.md
- [[T9 dependencies are declared in CMake and pinned by content hash; nothing third-party is copied in]] - rationale - docs/DECISIONS.md
- [[Test layering which module may include which]] - concept - tests/CMakeLists.txt
- [[Test tiers unit, property quick, property full, samples, Python, benchmark]] - concept - docs/specs/TEST_PLAN.md
- [[The tests are told where samples and the test data live]] - concept - tests/CMakeLists.txt
- [[Third-party components in use and planned, with their licences]] - concept - docs/DECISIONS.md
- [[Toolchain from VS Build Tools 2022 MSVC 19.37, clang-cl 16.0.5, CMake 3.26.4, Ninja 1.11.0, clang-format 16.0.5, none on PATH]] - concept - docs/ENVIRONMENT.md
- [[Tooling decisions (T1 to T12)]] - concept - docs/DECISIONS.md
- [[TypeScript, Vite, React, three.js and Vitest (planned for the browser UI in P4)]] - concept - docs/DECISIONS.md
- [[U3 GoogleTest and nanobind are acceptable]] - rationale - docs/DECISIONS.md
- [[cpp-httplib (MIT, planned for the service in P4)]] - concept - docs/DECISIONS.md
- [[docsDECISIONS]] - document - docs/DECISIONS.md
- [[nanobind (BSD-3-Clause, planned for the Python bindings in P2)]] - concept - docs/DECISIONS.md
- [[nlohmannjson (MIT, planned for the service and the project file)]] - concept - docs/DECISIONS.md
- [[pypdf 7.2.0 (BSD-3-Clause, for reading the reference PDFs)]] - concept - docs/DECISIONS.md
- [[testsCMakeLists.txt]] - document - tests/CMakeLists.txt

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Community_36
SORT file.name ASC
```

## Connections to other communities
- 6 edges to [[_COMMUNITY_Geometry Reader]]
- 5 edges to [[_COMMUNITY_Community 28]]
- 5 edges to [[_COMMUNITY_Explainer Pages]]
- 4 edges to [[_COMMUNITY_Community 135]]
- 4 edges to [[_COMMUNITY_Community 26]]
- 4 edges to [[_COMMUNITY_Community 60]]
- 3 edges to [[_COMMUNITY_Community 11]]
- 2 edges to [[_COMMUNITY_Community 155]]
- 2 edges to [[_COMMUNITY_Community 167]]
- 2 edges to [[_COMMUNITY_Community 24]]
- 2 edges to [[_COMMUNITY_Community 46]]
- 2 edges to [[_COMMUNITY_Fixture Shell Emission]]
- 1 edge to [[_COMMUNITY_Community 84]]
- 1 edge to [[_COMMUNITY_Community 85]]
- 1 edge to [[_COMMUNITY_Community 64]]
- 1 edge to [[_COMMUNITY_Community 16]]
- 1 edge to [[_COMMUNITY_Community 168]]
- 1 edge to [[_COMMUNITY_Community 169]]
- 1 edge to [[_COMMUNITY_Community 83]]
- 1 edge to [[_COMMUNITY_Community 5]]

## Top bridge nodes
- [[Reader, report and view decisions as built in P1 (R1 to R9)]] - degree 10, connects to 5 communities
- [[Tooling decisions (T1 to T12)]] - degree 13, connects to 3 communities
- [[Proposed web stack and licences cpp-httplib, nlohmannjson, TypeScript, Vite, React, three.js; nothing copyleft]] - degree 12, connects to 3 communities
- [[docsDECISIONS]] - degree 7, connects to 3 communities
- [[testsCMakeLists.txt]] - degree 7, connects to 3 communities