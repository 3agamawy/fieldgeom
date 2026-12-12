---
source_file: "src/graph/graph.cpp"
type: "code"
community: "Community 149"
location: "L244"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_149
---

# Graph::add_face_set()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::graph::Graph::add_face_set` · in [[graph.cpp]] · [src/graph/graph.cpp:244](vscode://file/C:/Users/3agamawy/fieldgeom/src/graph/graph.cpp:244)

```cpp
NodeId Graph::add_face_set(const ResourceId& solid, bool exact, std::string_view name) {
  const NodeId id = add(Kind::FaceSet, {}, {Scalar(exact ? 1.0 : 0.0)}, name);
  nodes_.back().resources.push_back(solid);
  return id;
}
```
<!-- context:end -->

## Connections
- [[dot-add()_3]] - `calls` [EXTRACTED]
- [[Graph]] - `method` [EXTRACTED]
- [[NodeId]] - `references` [EXTRACTED]
- [[ResourceId]] - `references` [EXTRACTED]
- [[graph.cpp]] - `contains` [EXTRACTED]
- [[string_view_9]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_149