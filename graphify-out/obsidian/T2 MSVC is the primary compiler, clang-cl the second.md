---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Community 36"
location: "L36"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/Community_36
---

# T2: MSVC is the primary compiler, clang-cl the second

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

**Why:** Two front ends catch non-portable code early

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Tooling
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | T1 | **CMake 3.24 or later, Ninja, CMake presets** | Already installed with the compiler. Presets make the MSVC and clang-cl builds one command each. 3.24 is the first version that lets a dependency be taken from the system or downloaded with one declaration | Cheap |

Open in VS Code: [docs/DECISIONS.md:49](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:49)
<!-- context:end -->

## Connections
- [[Compiler settings C++20, warnings as errors (W4 WX permissive-), fpprecise, no fast-math]] - `references` [INFERRED]
- [[Toolchain from VS Build Tools 2022 MSVC 19.37, clang-cl 16.0.5, CMake 3.26.4, Ninja 1.11.0, clang-format 16.0.5, none on PATH]] - `references` [INFERRED]
- [[Tooling decisions (T1 to T12)]] - `references` [EXTRACTED]

#graphify/rationale #graphify/INFERRED #community/Community_36