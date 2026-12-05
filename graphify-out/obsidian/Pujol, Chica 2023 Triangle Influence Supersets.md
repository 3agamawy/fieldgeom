---
source_file: "docs/refs/READING_LIST.md"
type: "paper"
community: "Reading List Papers"
location: "L1216"
tags:
  - graphify/paper
  - graphify/EXTRACTED
  - community/Reading_List_Papers
---

# Pujol, Chica 2023: Triangle Influence Supersets

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[refsREADING_LIST|docs/refs/READING_LIST.md]] › Reading list › Added by Claude, second pass
> **Pujol, Chica. Triangle Influence Supersets for Fast Distance Computation**
>
> - **Venue / year:** Computer Graphics Forum 42(6), 2023.
> - **Link:** https://doi.org/10.1111/cgf.14861
> - **File:** `Pujol-2023-TriangleInfluenceSupersets.pdf`
> - **Status:** Skimmed (the structure and the rule for discarding triangles per node).
> - **Phase it matters for:** Phase 1: P3 (per-cell face lists).
> - **Summary:** Stores in each node of an octree the triangles that can be closest for some point
>   of the node, so a distance query reads one short list. A triangle is discarded for a node when
>   another triangle is provably closer for every point of the node.
> - **What it means for our design:** The same structure as our per-cell face list, for meshes. Its
>   discarding test is tighter than comparing one face's lower bound with another's upper bound
>   over the cell, and costs more per test. P3 starts with the bound comparison, which is the
>   value-preserving rule we already have, and keeps this test as a refinement to measure.
> - **Brief section 4:** No claim concerns it.
>

Open in VS Code: [docs/refs/READING_LIST.md:1216](vscode://file/C:/Users/3agamawy/fieldgeom/docs/refs/READING_LIST.md:1216)
<!-- context:end -->

## Connections
- [[Added by Claude, second pass (nine papers for the STEP-first plan)]] - `references` [EXTRACTED]
- [[Obtained 53 documents, sorted by first author, each title linked to where it can be read]] - `references` [EXTRACTED]
- [[Per-cell face lists a face is dropped only when it can never be the nearest one in the cell]] - `cites` [EXTRACTED]
- [[What the reading changed, and what each source contributed (section 15)]] - `cites` [EXTRACTED]

#graphify/paper #graphify/EXTRACTED #community/Reading_List_Papers