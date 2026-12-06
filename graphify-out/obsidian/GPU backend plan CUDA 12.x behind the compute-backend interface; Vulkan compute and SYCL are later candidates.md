---
source_file: "docs/ENVIRONMENT.md"
type: "rationale"
community: "Face-Set Leaf and Numerics"
location: "L80"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Face-Set_Leaf_and_Numerics
---

# GPU backend plan: CUDA 12.x behind the compute-backend interface; Vulkan compute and SYCL are later candidates

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

**Why:** CUDA exposes operations with an explicit rounding direction, which interval arithmetic on the GPU needs

> [!quote] [[docsENVIRONMENT|docs/ENVIRONMENT.md]] › Environment
> **GPU backend plan**
>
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
>

Open in VS Code: [docs/ENVIRONMENT.md:80](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ENVIRONMENT.md:80)
<!-- context:end -->

## Connections
- [[CPU float64 reference first; the GPU must match it within the stated bound]] - `references` [EXTRACTED]
- [[Interval arithmetic for bounds and culling, not sampled culling]] - `references` [EXTRACTED]
- [[Keeter 2020 Massively Parallel Rendering of Complex Closed-Form Implicit Surfaces]] - `conceptually_related_to` [EXTRACTED]
- [[N8 the GPU backend is CUDA 12.x behind the backend interface]] - `references` [INFERRED]
- [[docsENVIRONMENT]] - `references` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Face-Set_Leaf_and_Numerics