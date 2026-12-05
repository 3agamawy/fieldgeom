---
source_file: "docs/refs/READING_LIST.md"
type: "paper"
community: "GPU Plan and Thesis Check"
location: "L508"
tags:
  - graphify/paper
  - graphify/EXTRACTED
  - community/GPU_Plan_and_Thesis_Check
---

# Museth 2021: NanoVDB

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[refsREADING_LIST|docs/refs/READING_LIST.md]] › Reading list › Priority B › Sparse grids for the cache
> **Museth. NanoVDB: A GPU-Friendly and Portable VDB Data Structure for Real-Time Rendering and Simulation**
>
> - **Venue / year:** SIGGRAPH 2021 Talks (2 pages).
> - **Link:** https://research.nvidia.com/labs/prl/nanovdb/nanovdb2021.pdf
> - **File:** `Museth-2021-NanoVDB.pdf`
> - **Status:** Read (it is two pages).
> - **Phase it matters for:** Phase 1: P3 (candidate for the brick cache). Phase 2: gate G1 (NanoVDB
>   against a hash grid).
> - **Summary:** A pointer-free copy of the VDB tree laid out in one block of memory, so the same
>   bytes can be read from C++, CUDA and shader languages. In this version the tree's shape cannot
>   be changed after it is built.
> - **What it means for our design:** A candidate container for the brick cache in M3. The 2021
>   version alone would not fit, because our stock changes with every move. See the next entry.
>   The paper does not state a licence. The brief requires asking before adoption, and I have not
>   checked the current licence terms.
> - **Brief section 4:** No claim concerns it.
>

Open in VS Code: [docs/refs/READING_LIST.md:508](vscode://file/C:/Users/3agamawy/fieldgeom/docs/refs/READING_LIST.md:508)
<!-- context:end -->

## Connections
- [[Obtained 53 documents, sorted by first author, each title linked to where it can be read]] - `references` [EXTRACTED]
- [[OpenVDB with NanoVDB (Apache-2.0, a candidate compared with a hash grid at gate G1)]] - `conceptually_related_to` [EXTRACTED]
- [[Priority B papers]] - `references` [EXTRACTED]
- [[Reference documents and reading rules (brief section 11)]] - `cites` [EXTRACTED]
- [[Sifakis et al. 2026 Dynamic GPU Sparse Grids in NanoVDB]] - `semantically_similar_to` [INFERRED]

#graphify/paper #graphify/EXTRACTED #community/GPU_Plan_and_Thesis_Check