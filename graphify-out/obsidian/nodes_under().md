---
source_file: "src/feature/check.cpp"
type: "code"
community: "Surface and Curve Kinds"
location: "L146"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Surface_and_Curve_Kinds
---

# nodes_under()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[featurecheck.cpp]] · [src/feature/check.cpp:146](vscode://file/C:/Users/3agamawy/fieldgeom/src/feature/check.cpp:146)

```cpp
// The node and every node under it.
std::set<std::uint64_t> nodes_under(const Graph& graph, NodeId top) {
  std::set<std::uint64_t> seen;
  std::vector<NodeId> open{top};
  while (!open.empty()) {
    const NodeId at = open.back();
    open.pop_back();
    const graph::Node* n = graph.find(at);
    if (n == nullptr || !seen.insert(at.v).second) {
      continue;
    }
    open.insert(open.end(), n->inputs.begin(), n->inputs.end());
  }
  return seen;
}
```
<!-- context:end -->

## Connections
- [[dot-of()_1]] - `calls` [EXTRACTED]
- [[Graph]] - `references` [EXTRACTED]
- [[NodeId]] - `references` [EXTRACTED]
- [[coverage()]] - `calls` [EXTRACTED]
- [[featurecheck.cpp]] - `contains` [EXTRACTED]
- [[set]] - `references` [EXTRACTED]
- [[uint64_t_18]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Surface_and_Curve_Kinds