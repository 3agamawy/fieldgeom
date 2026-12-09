---
source_file: "docs/ARCHITECTURE.md"
type: "rationale"
community: "Community 293"
location: "L789"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Community_293
---

# Pruning rule: a child is dropped only when its lower bound exceeds the smallest upper bound

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

**Why:** Results with culling are identical to results without, because nothing that could affect a result is removed

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 6. Evaluation API › 6.2 The witness check
> Let `p` be the query point and let the winning leaf at `p` be `w`, with an EXACT class on the side
> `p` is on. Let `q` be a closest point to `p` on the surface of `w`, which every leaf returns. Walk
> from `w` up to the root. At each min node on the way, every other child must be positive at `q` by
> more than a margin. At each max node, every other child must be negative at `q` by more than the
> margin. The margin is the position error of `q` plus the error bounds of the sibling values.

Open in VS Code: [docs/ARCHITECTURE.md:789](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:789)

Groups it belongs to:

- The same value-preserving pruning rule at three levels: leaves, faces of a face set, moves of a stock: with [[Per-cell face lists a face is dropped only when it can never be the nearest one in the cell]], [[Stock update and provenance (Phase 2) first_cut_move is recorded at insertion time]]
<!-- context:end -->

## Connections
- [[A box farther away than the closest face found so far is skipped, and the answer equals measuring every face]] - `semantically_similar_to` [INFERRED]
- [[Barbier et al. 2025 Lipschitz Pruning of primitive-based SDFs]] - `cites` [EXTRACTED]
- [[C2 guaranteed interval culling for tool sweeps (500,000 cutter locations)]] - `references` [EXTRACTED]
- [[Keeter 2020 Massively Parallel Rendering of Complex Closed-Form Implicit Surfaces]] - `cites` [EXTRACTED]
- [[N7 culling is value-preserving a primitive is dropped only when ranges prove it cannot win]] - `semantically_similar_to` [INFERRED]
- [[Not adopted for values replacing far-away parts of the tree by a constant]] - `references` [EXTRACTED]
- [[P3 GPU evaluation]] - `references` [EXTRACTED]
- [[Per-cell face lists a face is dropped only when it can never be the nearest one in the cell]] - `references` [EXTRACTED]
- [[Spatial cache (section 7) the SpatialIndex interface; an octree first, hash grid or NanoVDB for the GPU]] - `references` [EXTRACTED]
- [[The fourteen positions that needed approval]] - `references` [EXTRACTED]
- [[What the reading changed, and what each source contributed (section 15)]] - `references` [EXTRACTED]

#graphify/rationale #graphify/EXTRACTED #community/Community_293