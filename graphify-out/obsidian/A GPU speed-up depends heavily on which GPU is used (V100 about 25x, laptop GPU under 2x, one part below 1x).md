---
source_file: "docs/refs/READING_LIST.md"
type: "concept"
community: "Community 73"
location: "L197"
tags:
  - graphify/concept
  - graphify/INFERRED
  - community/Community_73
---

# A GPU speed-up depends heavily on which GPU is used (V100 about 25x, laptop GPU under 2x, one part below 1x)

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[refsREADING_LIST|docs/refs/READING_LIST.md]] › Reading list › Priority A › Schnös, Hartmann, Obst, Glashagen. GPU accelerated voxel-based machining simulation
> - **Brief section 4, verified:**
>   - "Schnös et al. 2021 report 18-25x over their own CPU voxel code on roughing": **confirmed, with
>     context that matters.** For their roughing part they state a speed-up of about 25 with a
>     30 mm tool and about 18 with a 12 mm tool. Those figures compare a data-centre GPU (Tesla
>     V100) with a sequential CPU implementation on a desktop Core i7. On the laptop GPU in the same
>     table (Quadro P1000) the same job was under 2 times faster than the CPU, and on the smallest
>     part both GPUs were slower than the CPU. Across all their parts the V100 figure ranges from
>     below 1 to about 26.
>   - "GPU voxel machining simulation already exists": **confirmed.** The differentiator cannot be
>     the GPU.

Open in VS Code: [docs/refs/READING_LIST.md:197](vscode://file/C:/Users/3agamawy/fieldgeom/docs/refs/READING_LIST.md:197)
<!-- context:end -->

## Connections
- [[Caution any measured speedup is a GTX 1080 number, a generation NVIDIA no longer develops for]] - `conceptually_related_to` [INFERRED]
- [[Schnös et al. 2021 GPU accelerated voxel-based machining simulation]] - `references` [EXTRACTED]
- [[Step 4 GPU speed check at equal error bound]] - `references` [INFERRED]

#graphify/concept #graphify/INFERRED #community/Community_73