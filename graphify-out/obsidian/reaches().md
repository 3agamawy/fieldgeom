---
source_file: "src/graph/feature.cpp"
type: "code"
community: "Fixture Part Writers"
location: "L145"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Part_Writers
---

# reaches()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[feature.cpp]] · [src/graph/feature.cpp:145](vscode://file/C:/Users/3agamawy/fieldgeom/src/graph/feature.cpp:145)

```cpp
// Is `want` the node `from` or a node under it?
bool reaches(const Graph& graph, NodeId from, NodeId want) {
  std::vector<NodeId> open{from};
  std::set<std::uint64_t> seen;
  while (!open.empty()) {
    const NodeId at = open.back();
    open.pop_back();
    if (at == want) {
      return true;
    }
    if (!seen.insert(at.v).second) {
      continue;
    }
    if (const Node* n = graph.find(at)) {
      open.insert(open.end(), n->inputs.begin(), n->inputs.end());
    }
  }
  return false;
}
```
<!-- context:end -->

## Connections
- [[Graph]] - `references` [EXTRACTED]
- [[NodeId]] - `references` [EXTRACTED]
- [[feature.cpp]] - `contains` [EXTRACTED]
- [[owner_of()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Part_Writers