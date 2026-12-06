---
source_file: "src/api/scene.cpp"
type: "code"
community: "Expected Geometry Data"
location: "L96"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Expected_Geometry_Data
---

# .unite()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[scene.cpp]] · [src/api/scene.cpp:96](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/scene.cpp:96)

```cpp
  NodeId unite(const std::vector<NodeId>& inputs, const std::string& name) {
    if (inputs.empty()) return {};
    if (inputs.size() == 1) return inputs[0];
    return s_.graph.add(Kind::Union, std::span<const NodeId>(inputs),
                        std::span<const graph::Scalar>(), name);
  }
```
<!-- context:end -->

## Connections
- [[dot-component()]] - `calls` [EXTRACTED]
- [[dot-run()_3]] - `calls` [EXTRACTED]
- [[dot-solids()]] - `calls` [EXTRACTED]
- [[Builder_1]] - `method` [EXTRACTED]
- [[NodeId]] - `references` [EXTRACTED]
- [[string_49]] - `references` [EXTRACTED]
- [[vector_50]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Expected_Geometry_Data