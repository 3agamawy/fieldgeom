---
source_file: "src/mesh/surface.cpp"
type: "code"
community: "Community 256"
location: "L164"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_256
---

# Crossing

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[surface.cpp]] · [src/mesh/surface.cpp:164](vscode://file/C:/Users/3agamawy/fieldgeom/src/mesh/surface.cpp:164)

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
- [[Builder_1]] - `references` [EXTRACTED]
- [[PatchId]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[array_10]] - `references` [EXTRACTED]
- [[cells_5]] - `defines` [EXTRACTED]
- [[n_4]] - `defines` [EXTRACTED]
- [[p_7]] - `defines` [EXTRACTED]
- [[patch_5]] - `defines` [EXTRACTED]
- [[surface.cpp]] - `contains` [EXTRACTED]
- [[uint32_t_63]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_256