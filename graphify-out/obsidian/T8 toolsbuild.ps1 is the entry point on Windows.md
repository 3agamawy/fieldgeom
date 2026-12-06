---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Brief, Phases and Plan"
location: "L41"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Brief_Phases_and_Plan
---

# T8: tools/build.ps1 is the entry point on Windows

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

**Why:** The compiler, CMake and Ninja are installed but not on PATH

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Tooling
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | T7 | **clang-format 16** with a committed `.clang-format` | Already installed. One style, no discussion | Cheap |

Open in VS Code: [docs/DECISIONS.md:44](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:44)
<!-- context:end -->

## Connections
- [[How to build toolsbuild.ps1 (default and clang-cl presets, -Bench, -Format, -Clean)]] - `references` [INFERRED]
- [[Tooling decisions (T1 to T12)]] - `references` [EXTRACTED]
- [[build.ps1]] - `rationale_for` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Brief_Phases_and_Plan