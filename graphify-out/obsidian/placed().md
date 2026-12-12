---
source_file: "src/process/stock.cpp"
type: "code"
community: "Community 123"
location: "L13"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_123
---

# placed()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[stock.cpp]] · [src/process/stock.cpp:13](vscode://file/C:/Users/3agamawy/fieldgeom/src/process/stock.cpp:13)

```cpp
// `node` placed by a chain of frames, the outermost first: one Transform for each, the innermost
// next to the node.
graph::NodeId placed(graph::Graph& g, graph::NodeId node, const std::vector<Frame3>& chain) {
  for (auto it = chain.rbegin(); it != chain.rend(); ++it) {
    const Frame3& f = *it;
    const graph::Scalar numbers[12] = {f.origin.x, f.origin.y, f.origin.z, f.x.x, f.x.y, f.x.z,
                                       f.y.x,      f.y.y,      f.y.z,      f.z.x, f.z.y, f.z.z};
    const graph::NodeId in[1] = {node};
    node = g.add(graph::Kind::Transform, in, numbers);
  }
  return node;
}
```
<!-- context:end -->

## Connections
- [[Frame3]] - `references` [EXTRACTED]
- [[Graph]] - `references` [EXTRACTED]
- [[NodeId]] - `references` [EXTRACTED]
- [[Stockprobe()]] - `references` [EXTRACTED]
- [[Stockprogram()]] - `calls` [EXTRACTED]
- [[stock.cpp]] - `contains` [EXTRACTED]
- [[vector_16]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_123