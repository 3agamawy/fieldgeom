---
source_file: "docs/ARCHITECTURE.md"
type: "rationale"
community: "Cuts, Culling, User Decisions"
location: "L759"
tags:
  - graphify/rationale
  - graphify/EXTRACTED
  - community/Cuts_Culling_User_Decisions
---

# Pruning rule: a child is dropped only when its lower bound exceeds the smallest upper bound

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

**Why:** Results with culling are identical to results without, because nothing that could affect a result is removed

> [!quote] [[docsARCHITECTURE|docs/ARCHITECTURE.md]] › Architecture › 7. Spatial cache
> **7.2 Pruning rule**
>
> For a min node over a region, child `j` is dropped when its lower bound over the region is strictly
> greater than the smallest upper bound among the children. For a max node, the mirror rule. A
> dropped child can never win anywhere in the region, not even on a tie, so evaluating the pruned
> program gives the same value, the same winner and the same patch id as evaluating the full one.
> This is the rule in Keeter 2020 applied to leaves. Barbier 2025 arrives at the same rule from
> values at the cell centre and confirms that the pruned tree is value-preserving.
>
> The same rule serves three places: the leaves of a min or max node, the faces inside a face set
> (section 4.7), and in Phase 2 the moves of a stock.
>
> That is the entire correctness argument for culling: **results with culling are identical to
> results without because nothing that could affect a result is ever removed.** The tests still check
> it bit for bit, in P3 for face sets and in C2 for sweeps.
>
> One thing in Barbier 2025 is not adopted for values: replacing far-away parts of the tree by a
> constant. That keeps a lower bound, not the same value. It may be used to classify cells and to
> step rays, never to answer a query that is reported as certified.
>

Open in VS Code: [docs/ARCHITECTURE.md:759](vscode://file/C:/Users/3agamawy/fieldgeom/docs/ARCHITECTURE.md:759)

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

#graphify/rationale #graphify/EXTRACTED #community/Cuts_Culling_User_Decisions