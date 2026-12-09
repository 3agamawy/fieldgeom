---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Community 218"
location: "L494"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_218
---

# Per-cell face lists: a face is dropped only when it can never be the nearest one in the cell

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 4. Imported B-rep: the face-set leaf › 4.6 Faces that cannot be evaluated exactly yet
> So a model with a few unsupported faces loads, is exact and certified everywhere those faces
> cannot matter, and says "unknown" in the regions near them. The API reports every such face with
> its STEP entity id and type, and the UI lists them and can show the affected regions. Nothing is
> dropped and nothing is guessed.

Open in VS Code: [docs/ARCHITECTURE.md:495](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:495)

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

#graphify/concept #graphify/EXTRACTED #community/Community_218