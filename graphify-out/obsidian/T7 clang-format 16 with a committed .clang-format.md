---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 36"
location: "L41"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_36
---

# T7: clang-format 16 with a committed .clang-format

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Tooling
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | T2 | **MSVC is the primary compiler, clang-cl the second** | Both are installed. Two front ends catch non-portable code and differing warnings early. No GCC is installed (see `ENVIRONMENT.md`) | Cheap |

Open in VS Code: [docs/DECISIONS.md:41](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:41)
<!-- context:end -->

## Connections
- [[Toolchain from VS Build Tools 2022 MSVC 19.37, clang-cl 16.0.5, CMake 3.26.4, Ninja 1.11.0, clang-format 16.0.5, none on PATH]] - `references` [INFERRED]
- [[Tooling decisions (T1 to T12)]] - `references` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Community_36