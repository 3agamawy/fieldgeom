---
source_file: "apps/fg/features.cpp"
type: "code"
community: "Edge Tessellation"
location: "L39"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Edge_Tessellation
---

# node_text()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[features.cpp]] · [apps/fg/features.cpp:39](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/features.cpp:39)

```cpp
std::string node_text(const graph::Graph& g, graph::NodeId id) {
  const graph::Node* n = g.find(id);
  if (n == nullptr) return "node #" + std::to_string(id.v) + ", which was deleted";
  return std::string(graph::kind_name(n->kind)) + " #" + std::to_string(id.v) +
         (n->name.empty() ? "" : " \"" + n->name + "\"");
}
```
<!-- context:end -->

## Connections
- [[Graph]] - `references` [EXTRACTED]
- [[NodeId]] - `references` [EXTRACTED]
- [[face_text()]] - `calls` [EXTRACTED]
- [[features.cpp]] - `contains` [EXTRACTED]
- [[string_34]] - `references` [EXTRACTED]
- [[write_text()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Edge_Tessellation