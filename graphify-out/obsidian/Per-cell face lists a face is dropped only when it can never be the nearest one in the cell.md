---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Cuts, Culling, User Decisions"
location: "L472"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Cuts_Culling_User_Decisions
---

# Per-cell face lists: a face is dropped only when it can never be the nearest one in the cell

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 4. Imported B-rep: the face-set leaf › 4.7 Ranges, the face hierarchy and per-cell face lists
> - **Per-cell face list.** For a cell of the spatial cache, face `F` is dropped when the smallest
>   distance it could have anywhere in the cell is strictly larger than the largest distance some
>   other face could have there. That is the pruning rule of section 7.2 applied to "minimum over
>   faces". A dropped face can never be the nearest one in the cell, not even in a tie, so the
>   value, the closest point and the face identity are the same with and without the list.

Open in VS Code: [docs/ARCHITECTURE.md:472](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:472)

Groups it belongs to:

- The same value-preserving pruning rule at three levels: leaves, faces of a face set, moves of a stock: with [[Pruning rule a child is dropped only when its lower bound exceeds the smallest upper bound]], [[Stock update and provenance (Phase 2) first_cut_move is recorded at insertion time]]
<!-- context:end -->

## Connections
- [[A box farther away than the closest face found so far is skipped, and the answer equals measuring every face]] - `conceptually_related_to` [INFERRED]
- [[Face hierarchy (a BVH per solid), nearest-first point query and ranges over a box]] - `references` [EXTRACTED]
- [[N7 culling is value-preserving a primitive is dropped only when ranges prove it cannot win]] - `semantically_similar_to` [INFERRED]
- [[Pruning rule a child is dropped only when its lower bound exceeds the smallest upper bound]] - `references` [EXTRACTED]
- [[Pujol, Chica 2023 Triangle Influence Supersets]] - `cites` [EXTRACTED]
- [[Sullivan et al. 2012 High Accuracy NC Milling Simulation Using Composite ADFs]] - `conceptually_related_to` [INFERRED]
- [[What the reading changed, and what each source contributed (section 15)]] - `references` [EXTRACTED]

#graphify/concept #graphify/EXTRACTED #community/Cuts_Culling_User_Decisions