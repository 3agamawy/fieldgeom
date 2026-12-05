---
source_file: "docs/DECISIONS.md"
type: "concept"
community: "GoogleTest and Dependencies"
location: "L51"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/GoogleTest_and_Dependencies
---

# GoogleTest 1.18.0 (BSD-3-Clause, tests only)

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Tooling
> | Component | Version | Licence | Used by | Shipped with the library |
> |---|---|---|---|---|
> | GoogleTest | 1.18.0 (release archive, SHA-256 `6e3191c1...37d8b5`, full value in `tests/CMakeLists.txt`) | BSD-3-Clause | tests only | No |

Open in VS Code: [docs/DECISIONS.md:51](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:51)
<!-- context:end -->

## Connections
- [[GoogleTest 1.18.0 is fetched at configure time and pinned by SHA-256; nothing is copied into the repository]] - `references` [INFERRED]
- [[M0 scope CMake project, static library, GoogleTest through CTest, the fg_bench harness, formatting, toolsbuild.ps1]] - `references` [INFERRED]
- [[T3 unit tests with GoogleTest, pinned by SHA-256 and downloaded at configure time]] - `references` [EXTRACTED]
- [[Third-party components in use and planned, with their licences]] - `references` [EXTRACTED]
- [[U3 GoogleTest and nanobind are acceptable]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/GoogleTest_and_Dependencies