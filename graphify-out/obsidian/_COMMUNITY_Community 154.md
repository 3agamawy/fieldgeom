---
type: community
members: 10
---

# Community 154

**Members:** 10 nodes

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

Where its members come from:
<!-- context:end -->

## Members
- [[A box farther away than the closest face found so far is skipped, and the answer equals measuring every face]] - rationale - docs/interactives/w04-bvh.html
- [[C2 guaranteed interval culling for tool sweeps (500,000 cutter locations)]] - concept - docs/PROJECT_BRIEF.md
- [[Hook C1 and C2 a sweep is a leaf with the move index as its instance; cells record the first move that cut them]] - concept - docs/PRODUCT_ROADMAP.md
- [[N14 on the GPU, ranges may come from the value at the cell centre and the rate bound alone]] - rationale - docs/DECISIONS.md
- [[N7 culling is value-preserving a primitive is dropped only when ranges prove it cannot win]] - rationale - docs/DECISIONS.md
- [[Not adopted for values replacing far-away parts of the tree by a constant]] - rationale - docs/ARCHITECTURE.md
- [[Per-cell face lists a face is dropped only when it can never be the nearest one in the cell]] - concept - docs/ARCHITECTURE.md
- [[Pruning rule a child is dropped only when its lower bound exceeds the smallest upper bound]] - rationale - docs/ARCHITECTURE.md
- [[U4 identical for culling means value, gradient, patch id and status, bit for bit]] - rationale - docs/DECISIONS.md
- [[U5 the 500,000-move workload is a ball-end raster finishing pattern on a 100 mm block, designed for 16 GB of RAM]] - rationale - docs/DECISIONS.md

## Live Query (requires Dataview plugin)

```dataview
TABLE source_file, type FROM #community/Community_154
SORT file.name ASC
```

## Connections to other communities
- 10 edges to [[_COMMUNITY_Community 2]]
- 6 edges to [[_COMMUNITY_Community 26]]
- 4 edges to [[_COMMUNITY_Community 24]]
- 2 edges to [[_COMMUNITY_Community 43]]
- 2 edges to [[_COMMUNITY_Community 28]]
- 2 edges to [[_COMMUNITY_Community 5]]
- 1 edge to [[_COMMUNITY_Community 96]]
- 1 edge to [[_COMMUNITY_Community 47]]
- 1 edge to [[_COMMUNITY_Community 16]]

## Top bridge nodes
- [[C2 guaranteed interval culling for tool sweeps (500,000 cutter locations)]] - degree 12, connects to 6 communities
- [[Pruning rule a child is dropped only when its lower bound exceeds the smallest upper bound]] - degree 11, connects to 3 communities
- [[Hook C1 and C2 a sweep is a leaf with the move index as its instance; cells record the first move that cut them]] - degree 4, connects to 3 communities
- [[N14 on the GPU, ranges may come from the value at the cell centre and the rate bound alone]] - degree 4, connects to 3 communities
- [[Per-cell face lists a face is dropped only when it can never be the nearest one in the cell]] - degree 7, connects to 2 communities