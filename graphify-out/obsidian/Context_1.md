---
source_file: "src/compile/compile.cpp"
type: "code"
community: "B-rep Topology Types"
location: "L75"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/B-rep_Topology_Types
---

# Context

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[compile.cpp]] · [src/compile/compile.cpp:75](vscode://file/C:/Users/3agamawy/fieldgeom/src/compile/compile.cpp:75)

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
- [[IAffine]] - `references` [EXTRACTED]
- [[Interval]] - `references` [EXTRACTED]
- [[NodeId]] - `references` [EXTRACTED]
- [[compile.cpp]] - `contains` [EXTRACTED]
- [[identity_1]] - `defines` [EXTRACTED]
- [[path_5]] - `defines` [EXTRACTED]
- [[scale_1]] - `defines` [EXTRACTED]
- [[to_local_1]] - `defines` [EXTRACTED]
- [[vector_18]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/B-rep_Topology_Types