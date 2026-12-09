---
source_file: "src/mesh/surface.cpp"
type: "code"
community: "Community 246"
location: "L148"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_246
---

# Cell

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[surface.cpp]] · [src/mesh/surface.cpp:148](vscode://file/C:/Users/3agamawy/fieldgeom/src/mesh/surface.cpp:148)

```cpp
// ------------------------------------------------------------------------------------- the octree
struct Cell {
  std::uint32_t x = 0, y = 0, z = 0, size = 0;  // in units of the smallest cell
  std::uint32_t child = kNone;                  // the first of eight
  std::uint32_t near = 0, near_count = 0;       // the elements that may reach into it
  bool live = false;                            // the surface may pass through it
};
```
<!-- context:end -->

## Connections
- [[Builder_1]] - `references` [EXTRACTED]
- [[child_4]] - `defines` [EXTRACTED]
- [[live]] - `defines` [EXTRACTED]
- [[near_6]] - `defines` [EXTRACTED]
- [[near_count]] - `defines` [EXTRACTED]
- [[size_3]] - `defines` [EXTRACTED]
- [[surface.cpp]] - `contains` [EXTRACTED]
- [[uint32_t_30]] - `references` [EXTRACTED]
- [[x_15]] - `defines` [EXTRACTED]
- [[y_11]] - `defines` [EXTRACTED]
- [[z_12]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_246