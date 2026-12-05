---
source_file: "docs/refs/READING_LIST.md"
type: "paper"
community: "Reading List Papers"
location: "L938"
tags:
  - graphify/paper
  - graphify/EXTRACTED
  - community/Reading_List_Papers
---

# Hasegawa, Rosso, Tsuzuki 2018: Interactive CNC simulation using distance fields

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[refsREADING_LIST|docs/refs/READING_LIST.md]] › Reading list › Papers the brief expected to be local already
> **Hasegawa, Rosso, Tsuzuki. Interactive CNC simulation using distance fields**
>
> - **Venue / year:** International Journal of Computer Integrated Manufacturing, published online
>   30 June 2018.
> - **Link:** https://doi.org/10.1080/0951192X.2018.1481298 (paywalled; the copy was supplied by the
>   user)
> - **File:** `Hasegawa-2018-InteractiveCNCSimulationDistanceFields.pdf`
> - **Status:** Skimmed (the swept-volume and Boolean method, the results and the conclusions).
> - **Phase it matters for:** Phase 2: C3 (playback) and gate G1 (a sampled-field CPU baseline and
>   the accuracy class it lives in).
> - **Sign convention:** POSITIVE inside (union = max). The opposite of ours.
> - **Summary:** A three-axis milling simulator on one CPU. Each linear move of a ball-end or
>   flat-end tool becomes a sampled signed distance field in a sparse narrow-band grid (VDB), and
>   that field is subtracted from the sampled stock field. The accuracy it states is the voxel
>   spacing. It reports running up to about 4.8 times faster than the open-source simulator it
>   compares with, and names a GPU version as future work.
> - **What it means for our design:**
>   - It is the closest published relative of the Phase 2 playback: distance fields for stock and
>     swept tool, combined by a Boolean. The difference is the one we claim. Its fields are samples
>     on a grid, so its accuracy is the grid spacing (0.039 mm in its finest case, at 2048 cells
>     per side and about 2.2 GB of memory). Ours are analytic and carry a bound.
>   - Its time profile says where the work is. Computing distance samples of the swept tool
>     dominates and combining fields is cheap. That supports spending the effort on evaluating and
>     culling swept-tool distances, not on the Boolean.
>   - Linear moves and three axes only.
> - **Brief section 4, verified:** "Boolean operations about 1.4% of runtime. Swept-volume creation
>   is 59.8% of runtime and 94% of that is distance sampling, so about 56% of the total":
>   **confirmed** for the one case the paper profiles (its largest model at 2048 cells per side on
>   a Core i7-4770K). The paper gives 59.8% and, inside it, 94% for distance samples and 6% for
>   storing voxels. The 56% is the product of the two, as the brief says. The earlier "unverified"
>   flag is removed.
>

Open in VS Code: [docs/refs/READING_LIST.md:938](vscode://file/C:/Users/3agamawy/fieldgeom/docs/refs/READING_LIST.md:938)

Groups it belongs to:

- The voxel and sampled-field baselines that gate G1 compares against: with [[Schnös et al. 2021 GPU accelerated voxel-based machining simulation]], [[Kurfess et al. 2018 Multi-Axis Voxel-Based CNC Machining of Centrifugal Compressor Assemblies]], [[Miers et al. 2021 Voxel-Based Modeling of Transient Material Removal]], [[GATE G1 thesis check, the GPU engine about 10x the CPU reference at equal error]]
<!-- context:end -->

## Connections
- [[C3 cut playback, 3-axis and 3+2]] - `conceptually_related_to` [EXTRACTED]
- [[GATE G1 thesis check, the GPU engine about 10x the CPU reference at equal error]] - `conceptually_related_to` [EXTRACTED]
- [[Literature context, as verified against the papers (brief section 4)]] - `cites` [EXTRACTED]
- [[Obtained 53 documents, sorted by first author, each title linked to where it can be read]] - `references` [EXTRACTED]
- [[Papers the brief expected to be local already]] - `references` [EXTRACTED]
- [[Resolved since the first pass Hasegawa, Kabaldin, Barbier, Hart, Saye]] - `references` [EXTRACTED]
- [[Sullivan et al. 2012 High Accuracy NC Milling Simulation Using Composite ADFs]] - `semantically_similar_to` [INFERRED]
- [[Sweeps (section 8, Phase 2) ToolProfile, Motion and SweepMethod behind an interface]] - `cites` [EXTRACTED]
- [[What the reading changed, and what each source contributed (section 15)]] - `cites` [EXTRACTED]

#graphify/paper #graphify/EXTRACTED #community/Reading_List_Papers