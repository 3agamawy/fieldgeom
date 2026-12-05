---
type: community
members: 12
---

# Build Script and M0

**Members:** 12 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:

- [[specsM0|docs/specs/M0.md]]: 3
- [[build.ps1|tools/build.ps1]]: 3
- [[README|README.md]]: 1
- [[docsDECISIONS|docs/DECISIONS.md]]: 1
- [[docsENVIRONMENT|docs/ENVIRONMENT.md]]: 1
- [[docsPROJECT_BRIEF|docs/PROJECT_BRIEF.md]]: 1
- [[archivePROJECT_BRIEF_v1|docs/archive/PROJECT_BRIEF_v1.md]]: 1
- [[specsP1|docs/specs/P1.md]]: 1
<!-- context:end -->

## Members
- [[Building on Windows with toolsbuild.ps1]] - concept - README.md
- [[How to build toolsbuild.ps1 (default and clang-cl presets, -Bench, -Format, -Clean)]] - concept - docs/ENVIRONMENT.md
- [[Import-MsvcEnvironment()]] - code - tools/build.ps1
- [[Invoke-Step()]] - code - tools/build.ps1
- [[M0 measured outcome (2026-12-03, commit 4cb9d66) 6 of 6 tests on MSVC and on clang-cl, no warnings]] - concept - docs/specs/M0.md
- [[M0 scope CMake project, static library, GoogleTest through CTest, the fg_bench harness, formatting, toolsbuild.ps1]] - concept - docs/specs/M0.md
- [[Milestones M0 to M7]] - concept - docs/archive/PROJECT_BRIEF_v1.md
- [[P0 repo, build, test runner, benchmark harness (was M0)]] - concept - docs/PROJECT_BRIEF.md
- [[P1 criterion 11 a clean build on MSVC and clang-cl]] - concept - docs/specs/P1.md
- [[T8 toolsbuild.ps1 is the entry point on Windows]] - rationale - docs/DECISIONS.md
- [[build.ps1]] - code - tools/build.ps1
- [[specsM0]] - document - docs/specs/M0.md

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Build_Script_and_M0
SORT file.name ASC
```

## Connections to other communities
- 4 edges to [[_COMMUNITY_Brief, Phases and Plan]]
- 3 edges to [[_COMMUNITY_GPU Plan and Thesis Check]]
- 2 edges to [[_COMMUNITY_Tooling Decisions]]
- 2 edges to [[_COMMUNITY_Benchmark Build and Tests]]
- 1 edge to [[_COMMUNITY_Reader and CLI Tests]]
- 1 edge to [[_COMMUNITY_Cost Plan and README]]
- 1 edge to [[_COMMUNITY_GoogleTest and Dependencies]]

## Top bridge nodes
- [[specsM0]] - degree 6, connects to 2 communities
- [[Building on Windows with toolsbuild.ps1]] - degree 3, connects to 2 communities
- [[build.ps1]] - degree 8, connects to 1 community
- [[M0 scope CMake project, static library, GoogleTest through CTest, the fg_bench harness, formatting, toolsbuild.ps1]] - degree 4, connects to 1 community
- [[Milestones M0 to M7]] - degree 3, connects to 1 community