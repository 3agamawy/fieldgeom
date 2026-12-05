---
source_file: "docs/ENVIRONMENT.md"
type: "concept"
community: "GPU Plan and Thesis Check"
location: "L71"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/GPU_Plan_and_Thesis_Check
---

# Caution: any measured speedup is a GTX 1080 number, a generation NVIDIA no longer develops for

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsENVIRONMENT|docs/ENVIRONMENT.md]] › Environment › CUDA Toolkit: which version, and two cautions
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

#graphify/concept #graphify/EXTRACTED #community/GPU_Plan_and_Thesis_Check