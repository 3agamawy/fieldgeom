---
source_file: "docs/ENVIRONMENT.md"
type: "concept"
community: "Community 293"
location: "L93"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_293
---

# How to build: tools/build.ps1 (default and clang-cl presets, -Bench, -Format, -Clean)

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsENVIRONMENT|docs/ENVIRONMENT.md]] › Environment
> **How to build**
>
> ```powershell
> ./tools/build.ps1                    # configure, build, run tests (MSVC)
> ./tools/build.ps1 -Preset clang-cl   # the same with clang-cl
> ./tools/build.ps1 -Bench             # also run the benchmark harness
> ./tools/build.ps1 -Format            # also check formatting
> ./tools/build.ps1 -Clean             # delete this preset's build directory first
> ```
>
> On other platforms, or from a shell that already has a C++20 compiler, CMake 3.24 or later and
> Ninja on PATH:
>
> ```sh
> cmake --preset default
> cmake --build --preset default
> ctest --preset default
> ```

Open in VS Code: [docs/ENVIRONMENT.md:94](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ENVIRONMENT.md:94)
<!-- context:end -->

## Connections
- [[T8 toolsbuild.ps1 is the entry point on Windows]] - `references` [INFERRED]
- [[docsENVIRONMENT]] - `references` [EXTRACTED]
- [[toolsbuild.ps1]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_293