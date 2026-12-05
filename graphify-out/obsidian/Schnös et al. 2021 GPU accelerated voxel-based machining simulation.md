---
source_file: "docs/refs/READING_LIST.md"
type: "paper"
community: "GPU Plan and Thesis Check"
location: "L163"
tags:
  - graphify/paper
  - graphify/EXTRACTED
  - community/GPU_Plan_and_Thesis_Check
---

# Schnös et al. 2021: GPU accelerated voxel-based machining simulation

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[refsREADING_LIST|docs/refs/READING_LIST.md]] › Reading list › Priority A
> **Schnös, Hartmann, Obst, Glashagen. GPU accelerated voxel-based machining simulation**
>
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
>

Open in VS Code: [docs/refs/READING_LIST.md:163](vscode://file/C:/Users/3agamawy/fieldgeom/docs/refs/READING_LIST.md:163)

Groups it belongs to:

- The voxel and sampled-field baselines that gate G1 compares against: with [[Kurfess et al. 2018 Multi-Axis Voxel-Based CNC Machining of Centrifugal Compressor Assemblies]], [[Miers et al. 2021 Voxel-Based Modeling of Transient Material Removal]], [[Hasegawa, Rosso, Tsuzuki 2018 Interactive CNC simulation using distance fields]], [[GATE G1 thesis check, the GPU engine about 10x the CPU reference at equal error]]
<!-- context:end -->

## Connections
- [[A GPU speed-up depends heavily on which GPU is used (V100 about 25x, laptop GPU under 2x, one part below 1x)]] - `references` [EXTRACTED]
- [[Differentiator analytic fields + certified bounds + provenance, not GPU alone]] - `cites` [EXTRACTED]
- [[Equal accuracy needs a definition before the voxel baseline is built]] - `references` [EXTRACTED]
- [[GATE G1 thesis check, the GPU engine about 10x the CPU reference at equal error]] - `conceptually_related_to` [EXTRACTED]
- [[Literature context, as verified against the papers (brief section 4)]] - `cites` [EXTRACTED]
- [[Obtained 53 documents, sorted by first author, each title linked to where it can be read]] - `references` [EXTRACTED]
- [[Priority A papers]] - `references` [EXTRACTED]
- [[Step 4 GPU speed check at equal error bound]] - `cites` [EXTRACTED]
- [[What the reading changed, and what each source contributed (section 15)]] - `cites` [EXTRACTED]

#graphify/paper #graphify/EXTRACTED #community/GPU_Plan_and_Thesis_Check