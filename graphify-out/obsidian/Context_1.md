---
source_file: "src/compile/compile.cpp"
type: "code"
community: "Community 27"
location: "L78"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_27
---

# Context

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[compile.cpp]] · [src/compile/compile.cpp:78](vscode://file/C:/Users/3agamawy/fieldgeom/src/compile/compile.cpp:78)

```cpp
// What is known on the way down to a leaf: the map from world coordinates to the coordinates the
// current node works in, and the nodes that made it.
struct Context {
  bool identity = true;
  IAffine to_local;
  Interval scale{1.0};  // the product of the Scale factors above
  std::vector<NodeId> path;
};
```
<!-- context:end -->

## Connections
- [[dot-face_set()]] - `references` [EXTRACTED]
- [[dot-lower()]] - `references` [EXTRACTED]
- [[dot-primitive()]] - `references` [EXTRACTED]
- [[dot-sweep()]] - `references` [EXTRACTED]
- [[IAffine]] - `references` [EXTRACTED]
- [[Interval]] - `references` [EXTRACTED]
- [[NodeId]] - `references` [EXTRACTED]
- [[compile.cpp]] - `contains` [EXTRACTED]
- [[identity_1]] - `defines` [EXTRACTED]
- [[path_9]] - `defines` [EXTRACTED]
- [[scale_3]] - `defines` [EXTRACTED]
- [[to_local]] - `defines` [EXTRACTED]
- [[vector_92]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_27