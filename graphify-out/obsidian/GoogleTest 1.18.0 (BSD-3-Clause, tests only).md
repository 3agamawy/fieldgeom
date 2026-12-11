---
source_file: "docs/DECISIONS.md"
type: "concept"
community: "Community 36"
location: "L52"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_36
---

# GoogleTest 1.18.0 (BSD-3-Clause, tests only)

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Decided by you
> | # | Decision |
> |---|---|
> | U41 | **All three ways to form the surface are kept, and step #8 tests them side by side, 2026-12-10.** Your instruction with the go for the rest of Phase 1: do not overwrite, delete, deprecate or gut the surface and meshing pipeline that exists. The three are: **today's path (Built & Measured)**, a triangle surface derived from the field and checked against it (`src/mesh/surface.cpp`, drawn fro …

Open in VS Code: [docs/DECISIONS.md:52](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:52)
<!-- context:end -->

## Connections
- [[GoogleTest 1.18.0 is fetched at configure time and pinned by SHA-256; nothing is copied into the repository]] - `references` [INFERRED]
- [[M0 scope CMake project, static library, GoogleTest through CTest, the fg_bench harness, formatting, toolsbuild.ps1]] - `references` [INFERRED]
- [[T3 unit tests with GoogleTest, pinned by SHA-256 and downloaded at configure time]] - `references` [EXTRACTED]
- [[Third-party components in use and planned, with their licences]] - `references` [EXTRACTED]
- [[U3 GoogleTest and nanobind are acceptable]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_36