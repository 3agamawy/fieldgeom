---
source_file: "docs/refs/READING_LIST.md"
type: "paper"
community: "Face-Set Leaf and Numerics"
location: "L1300"
tags:
  - graphify/paper
  - graphify/EXTRACTED
  - community/Face-Set_Leaf_and_Numerics
---

# Karras 2012: Maximizing Parallelism in the Construction of BVHs

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[refsREADING_LIST|docs/refs/READING_LIST.md]] › Reading list › Added by Claude, second pass
> **Karras. Maximizing Parallelism in the Construction of BVHs, Octrees, and k-d Trees**
>
> - **Venue / year:** High Performance Graphics 2012.
> - **Link:** https://research.nvidia.com/sites/default/files/pubs/2012-06_Maximizing-Parallelism-in/karras2012hpg_paper.pdf
> - **File:** `Karras-2012-ParallelBVHConstruction.pdf`
> - **Status:** Not read (abstract only).
> - **Phase it matters for:** Phase 1: P3. Phase 2: C2.
> - **Why it is listed:** The standard way to build a bounding volume hierarchy on a GPU, all levels
>   at once from an ordering along a space-filling curve. Our face hierarchy per part is built once
>   on the CPU in P2. This is the reference if P3 or Phase 2 has to build hierarchies on the GPU.
> - **Brief section 4:** No claim concerns it.
>
> ---
>

Open in VS Code: [docs/refs/READING_LIST.md:1300](vscode://file/C:/Users/3agamawy/fieldgeom/docs/refs/READING_LIST.md:1300)
<!-- context:end -->

## Connections
- [[Added by Claude, second pass (nine papers for the STEP-first plan)]] - `references` [EXTRACTED]
- [[Face hierarchy (a BVH per solid), nearest-first point query and ranges over a box]] - `conceptually_related_to` [INFERRED]
- [[Obtained 53 documents, sorted by first author, each title linked to where it can be read]] - `references` [EXTRACTED]
- [[P3 GPU evaluation]] - `conceptually_related_to` [EXTRACTED]

#graphify/paper #graphify/EXTRACTED #community/Face-Set_Leaf_and_Numerics