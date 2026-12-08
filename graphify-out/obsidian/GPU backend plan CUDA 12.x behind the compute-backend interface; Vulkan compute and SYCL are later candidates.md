---
source_file: "docs/ENVIRONMENT.md"
type: "rationale"
community: "Community 242"
location: "L80"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_242
---

# GPU backend plan: CUDA 12.x behind the compute-backend interface; Vulkan compute and SYCL are later candidates

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

**Why:** CUDA exposes operations with an explicit rounding direction, which interval arithmetic on the GPU needs

> [!quote] [[docsENVIRONMENT|docs/ENVIRONMENT.md]] › Environment › CUDA Toolkit: which version, and two cautions
> MSVC 19.37 (Visual Studio 2022 17.7) works as the host compiler of CUDA 12.6.2: verified on this
> machine in step 4.

Open in VS Code: [docs/ENVIRONMENT.md:80](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ENVIRONMENT.md:80)
<!-- context:end -->

## Connections
- [[CPU float64 reference first; the GPU must match it within the stated bound]] - `references` [EXTRACTED]
- [[Interval arithmetic for bounds and culling, not sampled culling]] - `references` [EXTRACTED]
- [[Keeter 2020 Massively Parallel Rendering of Complex Closed-Form Implicit Surfaces]] - `conceptually_related_to` [EXTRACTED]
- [[N8 the GPU backend is CUDA 12.x behind the backend interface]] - `references` [INFERRED]
- [[docsENVIRONMENT]] - `references` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Community_242