---
source_file: "docs/ENVIRONMENT.md"
type: "concept"
community: "Assembly Representation Mapping"
location: "L20"
tags:
  - graphify/concept
  - graphify/INFERRED
  - community/Assembly_Representation_Mapping
---

# Toolchain from VS Build Tools 2022: MSVC 19.37, clang-cl 16.0.5, CMake 3.26.4, Ninja 1.11.0, clang-format 16.0.5, none on PATH

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsENVIRONMENT|docs/ENVIRONMENT.md]] › Environment › Summary
> | Item | Value | How it was read |
> |---|---|---|
> | C++ compiler | MSVC 19.37.32825 for x64 (toolset 14.37.32822), from Visual Studio Build Tools 2022 version 17.7.5 | `vswhere`, `cl` |

Open in VS Code: [docs/ENVIRONMENT.md:20](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ENVIRONMENT.md:20)
<!-- context:end -->

## Connections
- [[T1 CMake 3.24 or later, Ninja, CMake presets]] - `references` [INFERRED]
- [[T2 MSVC is the primary compiler, clang-cl the second]] - `references` [INFERRED]
- [[T7 clang-format 16 with a committed .clang-format]] - `references` [INFERRED]
- [[docsENVIRONMENT]] - `references` [EXTRACTED]

#graphify/concept #graphify/INFERRED #community/Assembly_Representation_Mapping