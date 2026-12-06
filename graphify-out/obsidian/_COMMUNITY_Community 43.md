---
type: community
members: 38
---

# Community 43

**Members:** 38 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:
<!-- context:end -->

## Members
- [[A C++ service, not a Python one]] - rationale - docs/ARCHITECTURE.md
- [[A project-local .venv holding pypdf, ignored by git]] - concept - docs/ENVIRONMENT.md
- [[B3 Python packages for P2 go into the project's own .venv]] - concept - docs/OPEN_QUESTIONS.md
- [[C++20 without extensions, compile commands exported, options FG_BUILD_TESTS and FG_BUILD_BENCH]] - concept - CMakeLists.txt
- [[Compiler settings C++20, warnings as errors (W4 WX permissive-), fpprecise, no fast-math]] - concept - docs/specs/M0.md
- [[GoogleTest 1.18.0 (BSD-3-Clause, tests only)]] - concept - docs/DECISIONS.md
- [[GoogleTest 1.18.0 is fetched at configure time and pinned by SHA-256; nothing is copied into the repository]] - rationale - tests/CMakeLists.txt
- [[GoogleTest cases are discovered by CTest and labelled unit]] - concept - tests/CMakeLists.txt
- [[Mongoose was checked and excluded (GPL version 2 or commercial)]] - concept - docs/DECISIONS.md
- [[One reader fault was found on the real files and fixed a saved view was read as an assembly placement]] - concept - docs/reports/P1.md
- [[Proposed web stack and licences cpp-httplib, nlohmannjson, TypeScript, Vite, React, three.js; nothing copyleft]] - concept - docs/ARCHITECTURE.md
- [[R1 a fault is reported at the instance where it is found; what depends on it reports step.unusable]] - rationale - docs/DECISIONS.md
- [[R2 a part is one group of representations that describe the same shape]] - rationale - docs/DECISIONS.md
- [[R3 a saved view (draughting model) places nothing]] - rationale - docs/DECISIONS.md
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
TABLE source_file, type FROM #community/Community_43
SORT file.name ASC
```

## Connections to other communities
- 7 edges to [[_COMMUNITY_Community 25]]
- 5 edges to [[_COMMUNITY_Community 6]]
- 4 edges to [[_COMMUNITY_Community 5]]
- 3 edges to [[_COMMUNITY_Community 144]]
- 3 edges to [[_COMMUNITY_Community 17]]
- 3 edges to [[_COMMUNITY_Community 2]]
- 2 edges to [[_COMMUNITY_Community 10]]
- 2 edges to [[_COMMUNITY_Community 121]]
- 2 edges to [[_COMMUNITY_Community 165]]
- 2 edges to [[_COMMUNITY_Community 64]]
- 1 edge to [[_COMMUNITY_Community 8]]
- 1 edge to [[_COMMUNITY_Community 91]]
- 1 edge to [[_COMMUNITY_Expected Part Data]]
- 1 edge to [[_COMMUNITY_Community 62]]
- 1 edge to [[_COMMUNITY_Community 155]]
- 1 edge to [[_COMMUNITY_Community 169]]
- 1 edge to [[_COMMUNITY_Community 193]]
- 1 edge to [[_COMMUNITY_Assembly Reader]]
- 1 edge to [[_COMMUNITY_Community 34]]
- 1 edge to [[_COMMUNITY_View Page Builder]]
- 1 edge to [[_COMMUNITY_Community 40]]
- 1 edge to [[_COMMUNITY_Community 95]]
- 1 edge to [[_COMMUNITY_Fixture Shell Emission]]

## Top bridge nodes
- [[Reader, report and view decisions as built in P1 (R1 to R9)]] - degree 10, connects to 5 communities
- [[docsDECISIONS]] - degree 7, connects to 4 communities
- [[testsCMakeLists.txt]] - degree 7, connects to 4 communities
- [[Tooling decisions (T1 to T12)]] - degree 13, connects to 3 communities
- [[Test layering which module may include which]] - degree 4, connects to 3 communities