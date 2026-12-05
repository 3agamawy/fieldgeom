---
source_file: "docs/refs/READING_LIST.md"
type: "paper"
community: "Reading List Papers"
location: "L548"
tags:
  - graphify/paper
  - graphify/EXTRACTED
  - community/Reading_List_Papers
---

# Kurfess et al. 2018: Multi-Axis Voxel-Based CNC Machining of Centrifugal Compressor Assemblies

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[refsREADING_LIST|docs/refs/READING_LIST.md]] › Reading list › Priority B › GPU voxel CAM (Georgia Tech)
> **Kurfess, Silberglied, Lynn, Saleeby, Tucker, Saldana. Multi-Axis Voxel-Based CNC Machining of Centrifugal Compressor Assemblies**
>
> - **Venue / year:** Conference paper, 2018 (NSF public access copy; venue not checked).
> - **Link:** https://par.nsf.gov//servlets/purl/10064948
> - **File:** `Kurfess-2018-VoxelCNCCompressor.pdf`
> - **Status:** Skimmed.
> - **Phase it matters for:** Phase 2: gate G1 (what the voxel competitor is). Phase 3: M6
>   (accessibility maps).
> - **Summary:** A case study: an impeller and its housing were planned with a GPU-accelerated
>   voxel CAM system and cut on a 5-axis mill-turn machine. Tool orientations were chosen from
>   accessibility maps, which mark, over the two orientation angles, where the tool can reach a
>   point without collision.
> - **What it means for our design:** This is the established competitor for "GPU CAM on a
>   non-B-rep model". Its voxels are described as tens of microns on a side, which is the accuracy
>   class a voxel baseline lives in. An accessibility map is a set of collision queries over
>   orientations, which a field kernel answers with a clearance bound per orientation (M6). The
>   paper notes the system cut only with the tip of a ball-end mill at the time. I saw no speed or
>   accuracy measurements in the skim.
> - **Brief section 4, verified:** "Kurfess/Saldana GPU voxel CAM uses 5-axis accessibility maps":
>   **confirmed.**
>

Open in VS Code: [docs/refs/READING_LIST.md:548](vscode://file/C:/Users/3agamawy/fieldgeom/docs/refs/READING_LIST.md:548)

Groups it belongs to:

- The voxel and sampled-field baselines that gate G1 compares against: with [[Schnös et al. 2021 GPU accelerated voxel-based machining simulation]], [[Miers et al. 2021 Voxel-Based Modeling of Transient Material Removal]], [[Hasegawa, Rosso, Tsuzuki 2018 Interactive CNC simulation using distance fields]], [[GATE G1 thesis check, the GPU engine about 10x the CPU reference at equal error]]
<!-- context:end -->

## Connections
- [[GATE G1 thesis check, the GPU engine about 10x the CPU reference at equal error]] - `conceptually_related_to` [EXTRACTED]
- [[Literature context, as verified against the papers (brief section 4)]] - `cites` [EXTRACTED]
- [[M6 accessibility and sequencing against the PARC baseline]] - `conceptually_related_to` [EXTRACTED]
- [[Obtained 53 documents, sorted by first author, each title linked to where it can be read]] - `references` [EXTRACTED]
- [[Priority B papers]] - `references` [EXTRACTED]
- [[What the reading changed, and what each source contributed (section 15)]] - `cites` [EXTRACTED]

#graphify/paper #graphify/EXTRACTED #community/Reading_List_Papers