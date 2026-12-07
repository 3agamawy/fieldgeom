---
source_file: "src/mesh/surface.cpp"
type: "code"
community: "Community 178"
location: "L160"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_178
---

# Crossing

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[surface.cpp]] · [src/mesh/surface.cpp:160](vscode://file/C:/Users/3agamawy/fieldgeom/src/mesh/surface.cpp:160)

```cpp
// Where the surface crosses an edge of the octree.
struct Crossing {
  Vec3 p;
  Vec3 n;
  eval::PatchId patch;
  std::array<std::uint32_t, 4> cells{};  // around the edge, counter-clockwise seen from outside
};
```
<!-- context:end -->

## Connections
- [[Builder]] - `references` [EXTRACTED]
- [[PatchId]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[array_6]] - `references` [EXTRACTED]
- [[cells_3]] - `defines` [EXTRACTED]
- [[n_2]] - `defines` [EXTRACTED]
- [[p_3]] - `defines` [EXTRACTED]
- [[patch_5]] - `defines` [EXTRACTED]
- [[surface.cpp]] - `contains` [EXTRACTED]
- [[uint32_t_48]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_178