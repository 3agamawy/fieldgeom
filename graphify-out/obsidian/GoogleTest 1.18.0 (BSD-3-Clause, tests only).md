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

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Tooling
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | T3 | **Unit tests: GoogleTest, a release archive pinned by its SHA-256 hash, downloaded by CMake at configure time** | Its typed and parameterized suites let one test body run for both scalar types (`double`, `Interval`) and, from M3, for both backends, which is how "the GPU must match the CPU" will be tested. BSD-3-Clause, used only by tests, nothing copied into the repository. Alternatives con …

Open in VS Code: [docs/DECISIONS.md:52](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:52)
<!-- context:end -->

## Connections
- [[GoogleTest 1.18.0 is fetched at configure time and pinned by SHA-256; nothing is copied into the repository]] - `references` [INFERRED]
- [[M0 scope CMake project, static library, GoogleTest through CTest, the fg_bench harness, formatting, toolsbuild.ps1]] - `references` [INFERRED]
- [[T3 unit tests with GoogleTest, pinned by SHA-256 and downloaded at configure time]] - `references` [EXTRACTED]
- [[Third-party components in use and planned, with their licences]] - `references` [EXTRACTED]
- [[U3 GoogleTest and nanobind are acceptable]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_36