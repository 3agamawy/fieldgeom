---
source_file: "tests/graph_test.cpp"
type: "code"
community: "Community 178"
location: "L33"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_178
---

# sides()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[graph_test.cpp]] · [tests/graph_test.cpp:33](vscode://file/C:/Users/3agamawy/fieldgeom/tests/graph_test.cpp:33)

```cpp
// The outside and inside kinds of a node, as a pair.
std::pair<DistanceKind, DistanceKind> sides(const Graph& g, NodeId id) {
  const DistanceClass c = g.classify(id);
  return {c.outside, c.inside};
}
```
<!-- context:end -->

## Connections
- [[DistanceKind]] - `references` [EXTRACTED]
- [[Graph]] - `references` [EXTRACTED]
- [[NodeId]] - `references` [EXTRACTED]
- [[TEST()_13]] - `calls` [EXTRACTED]
- [[graph_test.cpp]] - `contains` [EXTRACTED]
- [[pair_3]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_178