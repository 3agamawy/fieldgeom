---
type: community
members: 47
---

# Community 36

**Members:** 47 nodes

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
- [[Building on Windows with toolsbuild.ps1]] - concept - README.md
- [[C++20 without extensions, compile commands exported, options FG_BUILD_TESTS and FG_BUILD_BENCH]] - concept - CMakeLists.txt
- [[Compiler settings C++20, warnings as errors (W4 WX permissive-), fpprecise, no fast-math]] - concept - docs/specs/M0.md
- [[GoogleTest 1.18.0 (BSD-3-Clause, tests only)]] - concept - docs/DECISIONS.md
- [[GoogleTest 1.18.0 is fetched at configure time and pinned by SHA-256; nothing is copied into the repository]] - rationale - tests/CMakeLists.txt
- [[How to build toolsbuild.ps1 (default and clang-cl presets, -Bench, -Format, -Clean)]] - concept - docs/ENVIRONMENT.md
- [[Import-MsvcEnvironment()]] - code - tools/build.ps1
- [[Invoke-Step()]] - code - tools/build.ps1
- [[M0 measured outcome (2026-12-03, commit 4cb9d66) 6 of 6 tests on MSVC and on clang-cl, no warnings]] - concept - docs/specs/M0.md
- [[M0 scope CMake project, static library, GoogleTest through CTest, the fg_bench harness, formatting, toolsbuild.ps1]] - concept - docs/specs/M0.md
- [[Milestones M0 to M7]] - concept - docs/archive/PROJECT_BRIEF_v1.md
- [[Mongoose was checked and excluded (GPL version 2 or commercial)]] - concept - docs/DECISIONS.md
- [[P0 repo, build, test runner, benchmark harness (was M0)]] - concept - docs/PROJECT_BRIEF.md
- [[P1 criterion 11 a clean build on MSVC and clang-cl]] - concept - docs/specs/P1.md
- [[Proposed web stack and licences cpp-httplib, nlohmannjson, TypeScript, Vite, React, three.js; nothing copyleft]] - concept - docs/ARCHITECTURE.md
- [[Q4.1 Views and sections]] - concept - docs/PRODUCT_ROADMAP.md
- [[Q4.2 Dimensions and annotations]] - concept - docs/PRODUCT_ROADMAP.md
- [[Q4.3 Drawing output (DXF and PDF)]] - concept - docs/PRODUCT_ROADMAP.md
- [[Q4.4 DXF, DWG and PDF import]] - concept - docs/PRODUCT_ROADMAP.md
- [[Q4 drawings and 2D import]] - concept - docs/PROJECT_BRIEF.md
- [[Server-sent events, not WebSockets]] - rationale - docs/ARCHITECTURE.md
- [[T11 web stack for P4 a C++ service with cpp-httplib and nlohmannjson, server-sent events, TypeScript with React, three.js and Vite]] - rationale - docs/DECISIONS.md
- [[T12 a licence report of the whole dependency tree before any npm package is adopted]] - rationale - docs/DECISIONS.md
- [[T1 CMake 3.24 or later, Ninja, CMake presets]] - rationale - docs/DECISIONS.md
- [[T2 MSVC is the primary compiler, clang-cl the second]] - rationale - docs/DECISIONS.md
- [[T3 unit tests with GoogleTest, pinned by SHA-256 and downloaded at configure time]] - rationale - docs/DECISIONS.md
- [[T6 Python bindings with nanobind]] - rationale - docs/DECISIONS.md
- [[T7 clang-format 16 with a committed .clang-format]] - rationale - docs/DECISIONS.md
- [[T8 toolsbuild.ps1 is the entry point on Windows]] - rationale - docs/DECISIONS.md
- [[T9 dependencies are declared in CMake and pinned by content hash; nothing third-party is copied in]] - rationale - docs/DECISIONS.md
- [[Third-party components in use and planned, with their licences]] - concept - docs/DECISIONS.md
- [[Toolchain from VS Build Tools 2022 MSVC 19.37, clang-cl 16.0.5, CMake 3.26.4, Ninja 1.11.0, clang-format 16.0.5, none on PATH]] - concept - docs/ENVIRONMENT.md
- [[Tooling decisions (T1 to T12)]] - concept - docs/DECISIONS.md
- [[TypeScript, Vite, React, three.js and Vitest (planned for the browser UI in P4)]] - concept - docs/DECISIONS.md
- [[U3 GoogleTest and nanobind are acceptable]] - rationale - docs/DECISIONS.md
- [[cpp-httplib (MIT, planned for the service in P4)]] - concept - docs/DECISIONS.md
- [[fg probe (planned) distance, sign, face and instance id, bound and status at a point]] - concept - docs/COST_PLAN.md
- [[nanobind (BSD-3-Clause, planned for the Python bindings in P2)]] - concept - docs/DECISIONS.md
- [[nlohmannjson (MIT, planned for the service and the project file)]] - concept - docs/DECISIONS.md
- [[pypdf 7.2.0 (BSD-3-Clause, for reading the reference PDFs)]] - concept - docs/DECISIONS.md
- [[specsM0]] - document - docs/specs/M0.md
- [[toolsbuild.ps1]] - code - tools/build.ps1

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Community_36
SORT file.name ASC
```

## Connections to other communities
- 7 edges to [[_COMMUNITY_Community 204]]
- 6 edges to [[_COMMUNITY_Community 84]]
- 5 edges to [[_COMMUNITY_Community 169]]
- 5 edges to [[_COMMUNITY_Community 2]]
- 4 edges to [[_COMMUNITY_Community 47]]
- 4 edges to [[_COMMUNITY_Community 168]]
- 3 edges to [[_COMMUNITY_Community 3]]
- 2 edges to [[_COMMUNITY_Community 78]]
- 1 edge to [[_COMMUNITY_Community 64]]
- 1 edge to [[_COMMUNITY_Community 129]]
- 1 edge to [[_COMMUNITY_Community 16]]
- 1 edge to [[_COMMUNITY_Community 173]]
- 1 edge to [[_COMMUNITY_Community 294]]
- 1 edge to [[_COMMUNITY_Community 33]]
- 1 edge to [[_COMMUNITY_Community 5]]

## Top bridge nodes
- [[Tooling decisions (T1 to T12)]] - degree 13, connects to 4 communities
- [[Proposed web stack and licences cpp-httplib, nlohmannjson, TypeScript, Vite, React, three.js; nothing copyleft]] - degree 12, connects to 3 communities
- [[Third-party components in use and planned, with their licences]] - degree 9, connects to 2 communities
- [[nanobind (BSD-3-Clause, planned for the Python bindings in P2)]] - degree 7, connects to 2 communities
- [[Q4 drawings and 2D import]] - degree 6, connects to 2 communities