---
source_file: "src/compile/compile.cpp"
type: "code"
community: "B-rep Topology Types"
location: "L422"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/B-rep_Topology_Types
---

# to_own()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[compile.cpp]] · [src/compile/compile.cpp:422](vscode://file/C:/Users/3agamawy/fieldgeom/src/compile/compile.cpp:422)

```cpp
// The leaf's own-frame box that contains the image of a world box.
IVec3 to_own(const Placement& place, const IVec3& world) {
  return place.identity ? world : place.to_local.apply(world);
}
```
<!-- context:end -->

## Connections
- [[dot-apply()_1]] - `calls` [INFERRED]
- [[IVec3]] - `references` [EXTRACTED]
- [[Placement_2]] - `references` [EXTRACTED]
- [[compile.cpp]] - `contains` [EXTRACTED]
- [[leaf_eval()]] - `calls` [EXTRACTED]
- [[leaf_range()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/B-rep_Topology_Types