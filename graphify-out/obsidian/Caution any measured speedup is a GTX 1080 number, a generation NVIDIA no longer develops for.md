---
source_file: "docs/ENVIRONMENT.md"
type: "concept"
community: "Community 242"
location: "L71"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_242
---

# Caution: any measured speedup is a GTX 1080 number, a generation NVIDIA no longer develops for

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsENVIRONMENT|docs/ENVIRONMENT.md]] › Environment › CUDA Toolkit: which version, and two cautions
> - **The toolkit must be a 12.x release.** NVIDIA removed offline compilation and library support
>   for the Maxwell, Pascal and Volta architectures (compute capability below 7.5) in CUDA 13.0. The
>   GTX 1080 is a Pascal card with compute capability 6.1, so CUDA 13 and later cannot target it.
>   ([NVIDIA CUDA features archive](https://docs.nvidia.com/cuda/archive/13.3.0/cuda-features-archive/index.html))
> - **CUDA 12.6 Update 1 or Update 2 fits the driver that is installed now.** NVIDIA's release notes
>   list a minimum Windows driver of 560.94 for those two updates, and 560.94 is exactly what is
>   installed. CUDA 12.6 Update 3 lists 561.17 and the later 12.8 and 12.9 releases need newer
>   drivers still, so they would require a driver update first.
>   ([CUDA release notes, driver table](https://docs.nvidia.com/cuda/archive/13.0.3/cuda-toolkit-release-notes/index.html))
> - **Caution 1, disk space.** Drive C: has 20.5 GB free. The toolkit should be installed to D: or E:.
> - **Caution 2, the hardware is a generation that NVIDIA has stopped developing for.** Any speedup
>   measured in P3 or at the thesis check (gate G1) is a GTX 1080 number. The brief settles how this
>   is handled: the check names this GTX 1080 and the i7-8700K, and whether a newer card is also
>   tested is decided before G1 (brief section 10, C2).

Open in VS Code: [docs/ENVIRONMENT.md:71](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ENVIRONMENT.md:71)
<!-- context:end -->

## Connections
- [[A GPU speed-up depends heavily on which GPU is used (V100 about 25x, laptop GPU under 2x, one part below 1x)]] - `conceptually_related_to` [INFERRED]
- [[Five devices compared i7-8700K, GTX 1080, RX 9070 XT (HIP, not CUDA), RTX 5090, H200; peak specs at 40% GPU and 50% CPU efficiency]] - `conceptually_related_to` [INFERRED]
- [[GATE G1 thesis check, the GPU engine about 10x the CPU reference at equal error]] - `references` [EXTRACTED]
- [[docsENVIRONMENT]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Community_242