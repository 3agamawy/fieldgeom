---
source_file: "docs/ENVIRONMENT.md"
type: "rationale"
community: "GPU Plan and Thesis Check"
location: "L61"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/GPU_Plan_and_Thesis_Check
---

# CUDA must be a 12.x release: 12.6 Update 1 or 2 fits the installed driver 560.94

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

**Why:** CUDA 13 removed support for Pascal cards (compute capability 6.1) such as the GTX 1080

> [!quote] [[docsENVIRONMENT|docs/ENVIRONMENT.md]] › Environment › CUDA Toolkit: which version, and two cautions
> - **The toolkit must be a 12.x release.** NVIDIA removed offline compilation and library support
>   for the Maxwell, Pascal and Volta architectures (compute capability below 7.5) in CUDA 13.0. The
>   GTX 1080 is a Pascal card with compute capability 6.1, so CUDA 13 and later cannot target it.
>   ([NVIDIA CUDA features archive](https://docs.nvidia.com/cuda/archive/13.3.0/cuda-features-archive/index.html))

Open in VS Code: [docs/ENVIRONMENT.md:61](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ENVIRONMENT.md:61)
<!-- context:end -->

## Connections
- [[B1 CUDA Toolkit install, before P3]] - `references` [EXTRACTED]
- [[Development machine Windows 10, i7-8700K (6 cores), 16 GB RAM, GTX 1080 with 8 GB]] - `references` [EXTRACTED]
- [[N8 the GPU backend is CUDA 12.x behind the backend interface]] - `references` [INFERRED]
- [[docsENVIRONMENT]] - `references` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/GPU_Plan_and_Thesis_Check