---
source_file: "docs/DECISIONS.md"
type: "rationale"
community: "Build Script and M0"
location: "L41"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Build_Script_and_M0
---

# T8: tools/build.ps1 is the entry point on Windows

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

**Why:** The compiler, CMake and Ninja are installed but not on PATH

> [!quote] [[docsDECISIONS|docs/DECISIONS.md]] › Decisions › Tooling
> | # | Decision | Why | Cost to change |
> |---|---|---|---|
> | T8 | **`tools/build.ps1` is the entry point on Windows** | The compiler, CMake and Ninja are installed but not on PATH. The script finds them and changes nothing on the machine | Cheap |

Open in VS Code: [docs/DECISIONS.md:41](vscode://file/C:/Users/3agamawy/fieldgeom/docs/DECISIONS.md:41)
<!-- context:end -->

## Connections
- [[How to build toolsbuild.ps1 (default and clang-cl presets, -Bench, -Format, -Clean)]] - `references` [INFERRED]
- [[Tooling decisions (T1 to T12)]] - `references` [EXTRACTED]
- [[build.ps1]] - `rationale_for` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Build_Script_and_M0