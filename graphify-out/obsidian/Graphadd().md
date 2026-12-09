---
source_file: "src/graph/graph.cpp"
type: "code"
community: "Community 219"
location: "L217"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_219
---

# Graph::add()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::graph::Graph::add` · in [[graph.cpp]] · [src/graph/graph.cpp:217](vscode://file/C:/Users/3agamawy/fieldgeom/src/graph/graph.cpp:217)

```cpp
NodeId Graph::add(Kind kind, std::span<const NodeId> inputs, std::span<const Scalar> args,
                  std::string_view name) {
  Node n;
  n.id = NodeId{next_node_++};
  n.kind = kind;
  n.name = std::string(name);
  n.inputs.assign(inputs.begin(), inputs.end());
  n.args.assign(args.begin(), args.end());
  nodes_.push_back(std::move(n));
  return nodes_.back().id;
}
```
<!-- context:end -->

## Connections
- [[dot-add()_3]] - `calls` [EXTRACTED]
- [[Graph]] - `method` [EXTRACTED]
- [[Kind_14]] - `references` [EXTRACTED]
- [[NodeId]] - `references` [EXTRACTED]
- [[Scalar]] - `references` [EXTRACTED]
- [[graph.cpp]] - `contains` [EXTRACTED]
- [[initializer_list_1]] - `references` [EXTRACTED]
- [[span_12]] - `references` [EXTRACTED]
- [[string_view_14]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_219