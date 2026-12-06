---
source_file: "README.md"
type: "concept"
community: "Brief, Phases and Plan"
location: "L210"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Brief_Phases_and_Plan
---

# Building on Windows with tools/build.ps1

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[README|README.md]] › fieldgeom
> **Building**
>
> Windows with Visual Studio Build Tools 2022 (MSVC, with CMake, Ninja and clang-cl). The script
> loads the compiler environment itself:
>
> ```powershell
> ./tools/build.ps1                    # configure, build and run the tests
> ./tools/build.ps1 -Preset clang-cl   # the second compiler
> ./tools/build.ps1 -Bench -Format     # also the benchmark harness and the format check
> ```
>
> The first configure downloads GoogleTest, so it needs network access. See
> [[docsENVIRONMENT|`docs/ENVIRONMENT.md`]] for the toolchain.
>

Open in VS Code: [README.md:210](vscode://file/C:/Users/3agamawy/fieldgeom/README.md:210)
<!-- context:end -->

## Connections
- [[README]] - `references` [EXTRACTED]
- [[build.ps1]] - `references` [EXTRACTED]
- [[docsENVIRONMENT]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Brief_Phases_and_Plan