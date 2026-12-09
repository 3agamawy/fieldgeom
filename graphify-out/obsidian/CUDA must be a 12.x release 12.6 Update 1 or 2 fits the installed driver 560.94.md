---
source_file: "docs/ENVIRONMENT.md"
type: "rationale"
community: "Community 168"
location: "L61"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_168
---

# CUDA must be a 12.x release: 12.6 Update 1 or 2 fits the installed driver 560.94

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

**Why:** CUDA 13 removed support for Pascal cards (compute capability 6.1) such as the GTX 1080

> [!quote] [[docsENVIRONMENT|docs/ENVIRONMENT.md]] › Environment › CUDA Toolkit: which version, and two cautions
> - **CUDA 12.6 Update 1 or Update 2 fits the driver that is installed now.** NVIDIA's release notes
>   list a minimum Windows driver of 560.94 for those two updates, and 560.94 is exactly what is
>   installed. CUDA 12.6 Update 3 lists 561.17 and the later 12.8 and 12.9 releases need newer
>   drivers still, so they would require a driver update first.
>   ([CUDA release notes, driver table](https://docs.nvidia.com/cuda/archive/13.0.3/cuda-toolkit-release-notes/index.html))

Open in VS Code: [docs/ENVIRONMENT.md:67](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ENVIRONMENT.md:67)
<!-- context:end -->

## Connections
- [[B1 CUDA Toolkit install, before P3]] - `references` [EXTRACTED]
- [[Development machine Windows 10, i7-8700K (6 cores), 16 GB RAM, GTX 1080 with 8 GB]] - `references` [EXTRACTED]
- [[N8 the GPU backend is CUDA 12.x behind the backend interface]] - `references` [INFERRED]
- [[docsENVIRONMENT]] - `references` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Community_168