---
source_file: "src/feature/check.cpp"
type: "code"
community: "Surface and Curve Kinds"
location: "L161"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Surface_and_Curve_Kinds
---

# node_text()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[featurecheck.cpp]] · [src/feature/check.cpp:161](vscode://file/C:/Users/3agamawy/fieldgeom/src/feature/check.cpp:161)

```cpp
std::string node_text(const Graph& graph, NodeId id) {
  const graph::Node* n = graph.find(id);
  if (n == nullptr) {
    return "node #" + std::to_string(id.v);
  }
  return std::string(graph::kind_name(n->kind)) + " #" + std::to_string(id.v) +
         (n->name.empty() ? "" : " \"" + n->name + "\"");
}
```
<!-- context:end -->

## Connections
- [[dot-face()_1]] - `calls` [EXTRACTED]
- [[dot-of()_1]] - `calls` [EXTRACTED]
- [[Graph]] - `references` [EXTRACTED]
- [[NodeId]] - `references` [EXTRACTED]
- [[featurecheck.cpp]] - `contains` [EXTRACTED]
- [[string_37]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Surface_and_Curve_Kinds