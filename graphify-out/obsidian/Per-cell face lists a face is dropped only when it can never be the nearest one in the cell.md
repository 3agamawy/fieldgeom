---
source_file: "docs/ARCHITECTURE.md"
type: "concept"
community: "Community 2"
location: "L494"
tags:
  - graphify/concept
  - graphify/EXTRACTED
  - community/Community_2
---

# Per-cell face lists: a face is dropped only when it can never be the nearest one in the cell

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 4. Imported B-rep: the face-set leaf › 4.5 The tolerance of the file, and the error bound
> - The importer **measures** the tolerance of each solid: the largest gap between a vertex and the
>   ends of its edge curves, and between an edge curve and each of its two surfaces. For analytic
>   pairs these gaps are bounded in closed form. The measured value `tau` is compared with the
>   uncertainty the file itself states, and a disagreement is reported.
> - `tau` is stored with the leaf. Every sample's `error_bound` includes `2 x tau`: once because the
>   file's edge curves may be that far off the surface, and once because two neighbouring faces may
>   disagree by that much about where their common boundary runs. This is my own derivation
>   (`docs/specs/P2.md`, section 3), checked by tests that perturb a file by a known amount.
> - The bound is relative to the file as stated: each face is its surface trimmed by its own edge
>   curves. If a file's curves are wrong in a way that still lies on its surfaces, no reader can
>   know.
> - Within about `tau` of the boundary the sign is not certified. The result contract already says
>   this: a sign is promised only when `abs(value) > error_bound`.
> - A solid whose measured tolerance is unusually large loads anyway, with a warning and a
>   correspondingly large bound.

Open in VS Code: [docs/ARCHITECTURE.md:494](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:494)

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

#graphify/concept #graphify/EXTRACTED #community/Community_2