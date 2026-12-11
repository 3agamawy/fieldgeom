---
source_file: "docs/refs/READING_LIST.md"
type: "concept"
community: "Community 9"
location: "L185"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_9
---

# Equal accuracy needs a definition before the voxel baseline is built

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[refsREADING_LIST|docs/refs/READING_LIST.md]] › Reading list › Priority A › Schnös, Hartmann, Obst, Glashagen. GPU accelerated voxel-based machining simulation
> - **Venue / year:** International Journal of Advanced Manufacturing Technology 115 (2021) 275-289.
>   Open access (CC BY 4.0).
> - **Link:** https://link.springer.com/article/10.1007/s00170-021-07001-w
> - **File:** `Schnoes-2021-GPUVoxelMachiningSimulation.pdf`
> - **Status:** Read.
> - **Phase it matters for:** Phase 2: C3 and gate G1 (it defines the voxel baseline).
> - **Sign convention:** Not applicable. The workpiece is one bit per voxel (material or no material).
> - **Summary:** The workpiece is a sparse hierarchy of bit-voxel bricks held entirely on the GPU, the
>   tool is a cloud of sample points, and each small step along the toolpath clears the voxels the
>   points land in and records which tool points touched material, which then feeds a cutting-force
>   model.
> - **What it means for our design:**
>   - This is the kind of system the M3 voxel/dexel baseline has to stand in for. Its structure is
>     a wide tree (8 x 8 x 8 children per node) over bricks of 8^3 to 32^3 voxels with preallocated
>     pools, in the style of GVDB. Our baseline should copy that shape so the comparison is fair.
>   - Accuracy is set by the grid: 100 um voxels, a toolpath stepped every 70 um, and a tool sampled
>     at a spacing no larger than the voxel. Against the CAD model their voxel result had an RMS
>     form error of about 45 um and a worst error of about 134 um. The commercial dexel simulator
>     they compared with had about 72 um RMS and about 240 um worst case on the same part. Neither
>     comes with a bound. The errors are measured afterwards.
>   - That is five orders of magnitude coarser than our M1 target. "Equal accuracy" in M3 therefore
>     needs a definition before the baseline is built. A voxel grid cannot be pushed to tens of
>     nanometres on a real part. A dexel model is different: it is exact along its rays and coarse
>     between them, so it can match a cusp height where a ray happens to hit it. The comparison
>     must use a whole-surface error measure and state it at more than one accuracy level. This is
>     listed in OPEN_QUESTIONS.md.
>   - Their engagement output (which points on the tool were in material at each step) is the
>     discrete version of our tool-stock engagement query. Their use for it, cutting-force
>     prediction, is a concrete consumer to keep in mind when shaping that query's result.
>   - The moving tool is sampled at discrete positions. No swept volume is formed, so material
>     between samples can be missed if the step is too large. Continuous sweeps avoid that.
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
> - **Note for the kill criterion:** their speed-up depends heavily on which GPU is used. Ours will
>   too, and our card (GTX 1080) is far below a V100.

Open in VS Code: [docs/refs/READING_LIST.md:185](vscode://file/C:/Users/3agamawy/fieldgeom/docs/refs/READING_LIST.md:185)
<!-- context:end -->

## Connections
- [[Schnös et al. 2021 GPU accelerated voxel-based machining simulation]] - `references` [EXTRACTED]
- [[U11 the three thesis-check definitions are settled before gate G1]] - `conceptually_related_to` [INFERRED]

#graphify/concept #graphify/EXTRACTED #community/Community_9