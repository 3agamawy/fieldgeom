---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Tooling Decisions"
location: "L35"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/Tooling_Decisions
---

# T2: MSVC is the primary compiler, clang-cl the second

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

**Why:** Two front ends catch non-portable code early

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Tooling
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | T2 | **MSVC is the primary compiler, clang-cl the second** | Both are installed. Two front ends catch non-portable code and differing warnings early. No GCC is installed (see `ENVIRONMENT.md`) | Cheap |

Open in VS Code: [docs/DECISIONS.md:35](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:35)
<!-- context:end -->

## Connections
- [[Compiler settings C++20, warnings as errors (W4 WX permissive-), fpprecise, no fast-math]] - `references` [INFERRED]
- [[Toolchain from VS Build Tools 2022 MSVC 19.37, clang-cl 16.0.5, CMake 3.26.4, Ninja 1.11.0, clang-format 16.0.5, none on PATH]] - `references` [INFERRED]
- [[Tooling decisions (T1 to T12)]] - `references` [EXTRACTED]

#graphify/rationale #graphify/INFERRED #community/Tooling_Decisions