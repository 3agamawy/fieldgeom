---
source_file: "docs/ENVIRONMENT.md"
type: "concept"
community: "Community 47"
location: "L93"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_47
---

# How to build: tools/build.ps1 (default and clang-cl presets, -Bench, -Format, -Clean)

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsENVIRONMENT|docs/ENVIRONMENT.md]] › Environment › GPU backend plan
> - All GPU code sits behind the compute-backend interface described in `ARCHITECTURE.md`. The CPU
>   float64 reference backend is the only backend built until P3.
> - Primary GPU backend: CUDA 12.x, built only when CMake finds the toolkit. The build does not fail
>   without it.
> - CUDA was chosen over the portable alternatives because it exposes floating-point operations with
>   an explicit rounding direction, which interval arithmetic on the GPU needs. If the project later
>   has to run on non-NVIDIA hardware, the candidates are Vulkan compute and SYCL. Neither offers
>   per-operation directed rounding, so interval bounds there would have to be widened by a fixed
>   number of units in the last place instead. The backend interface is designed so that either
>   could be added without touching the layers above it.

Open in VS Code: [docs/ENVIRONMENT.md:93](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ENVIRONMENT.md:93)
<!-- context:end -->

## Connections
- [[T8 toolsbuild.ps1 is the entry point on Windows]] - `references` [INFERRED]
- [[docsENVIRONMENT]] - `references` [EXTRACTED]
- [[toolsbuild.ps1]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_47