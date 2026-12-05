---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Tooling Decisions"
location: "L34"
tags:
  - graphify/rationale
  - graphify/INFERRED
  - community/Tooling_Decisions
---

# T1: CMake 3.24 or later, Ninja, CMake presets

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

**Why:** Already installed; presets make each compiler build one command

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Tooling
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | T1 | **CMake 3.24 or later, Ninja, CMake presets** | Already installed with the compiler. Presets make the MSVC and clang-cl builds one command each. 3.24 is the first version that lets a dependency be taken from the system or downloaded with one declaration | Cheap |

Open in VS Code: [docs/DECISIONS.md:34](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:34)
<!-- context:end -->

## Connections
- [[C++20 without extensions, compile commands exported, options FG_BUILD_TESTS and FG_BUILD_BENCH]] - `references` [INFERRED]
- [[Toolchain from VS Build Tools 2022 MSVC 19.37, clang-cl 16.0.5, CMake 3.26.4, Ninja 1.11.0, clang-format 16.0.5, none on PATH]] - `references` [INFERRED]
- [[Tooling decisions (T1 to T12)]] - `references` [EXTRACTED]

#graphify/rationale #graphify/INFERRED #community/Tooling_Decisions