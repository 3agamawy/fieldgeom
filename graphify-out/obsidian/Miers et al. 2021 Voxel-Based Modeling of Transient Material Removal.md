---
source_file: "docs/refs/READING_LIST.md"
type: "paper"
community: "CAM, CMM and Queries"
location: "L574"
tags:
  - graphify/paper
  - graphify/EXTRACTED
  - community/CAM_CMM_and_Queries
---

# Miers et al. 2021: Voxel-Based Modeling of Transient Material Removal

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[refsREADING_LIST|docs/refs/READING_LIST.md]] › Reading list › Priority B › GPU voxel CAM (Georgia Tech)
> **Miers, Tucker, Kurfess, Saldana. Voxel-Based Modeling of Transient Material Removal in Machining**
>
> - **Venue / year:** International Journal of Advanced Manufacturing Technology 116 (2021),
>   1575-1589 (bibliographic data from a web search; the local file is the NSF public access copy).
> - **Link:** https://par.nsf.gov/servlets/purl/10327432
> - **File:** `Miers-VoxelTransientMaterialRemoval.pdf`
> - **Status:** Skimmed.
> - **Phase it matters for:** Phase 2: C3 (engagement) and gate G1.
> - **Summary:** Models each cutting tooth sweeping through a voxel workpiece and casts rays from
>   the cutting edge to read the instantaneous uncut chip thickness, then predicts cutting forces
>   and compares them with measured ones.
> - **What it means for our design:** Chip thickness along the cutting edge is a ray cast against
>   the stock field, which is a query we already plan, with a bound instead of a voxel-size error.
>   They tested voxels of 2.5, 10 and 100 um and found the prediction degrades when the voxel
>   approaches the chip thickness, and they state the voxel must be much smaller than the scallop
>   height for surface results. That supports comparing against voxels at equal accuracy and not at
>   equal resolution. Force modelling itself is out of scope for us.
> - **Brief section 4:** Context for "GPU voxel machining simulation already exists". The paper
>   motivates voxels by their fit to GPUs. I did not confirm that this implementation ran on one.
>

Open in VS Code: [docs/refs/READING_LIST.md:574](vscode://file/C:/Users/3agamawy/fieldgeom/docs/refs/READING_LIST.md:574)

Groups it belongs to:

- The voxel and sampled-field baselines that gate G1 compares against: with [[Schnös et al. 2021 GPU accelerated voxel-based machining simulation]], [[Kurfess et al. 2018 Multi-Axis Voxel-Based CNC Machining of Centrifugal Compressor Assemblies]], [[Hasegawa, Rosso, Tsuzuki 2018 Interactive CNC simulation using distance fields]], [[GATE G1 thesis check, the GPU engine about 10x the CPU reference at equal error]]
<!-- context:end -->

## Connections
- [[C3 cut playback, 3-axis and 3+2]] - `conceptually_related_to` [EXTRACTED]
- [[Obtained 53 documents, sorted by first author, each title linked to where it can be read]] - `references` [EXTRACTED]
- [[Priority B papers]] - `references` [EXTRACTED]
- [[What the reading changed, and what each source contributed (section 15)]] - `cites` [EXTRACTED]

#graphify/paper #graphify/EXTRACTED #community/CAM_CMM_and_Queries