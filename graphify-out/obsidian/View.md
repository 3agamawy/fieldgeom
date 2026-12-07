---
source_file: "include/fieldgeom/brep/brick_kernel.h"
type: "code"
community: "Community 170"
location: "L114"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_170
---

# View

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::brick::View` · in [[brick_kernel.h]] · [include/fieldgeom/brep/brick_kernel.h:114](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_kernel.h:114)

```cpp
inline constexpr int kLevels = 20;  // a coordinate is a whole number below 2^kLevels
struct View {
  const std::uint32_t* grid;
  const std::uint32_t* nodes;
  const Cell* cells;
  const float* words;
  double x, y, z;  // the low corner of the whole cube
  double scale;    // 2^kLevels over its side
  int grid_level;
  float allow;  // how much a decision beside a boundary may add to an error, in mm
  float slack;  // how far off the file's own gaps may make a distance, in mm
};
```
<!-- context:end -->

## Connections
- [[Bricksview()]] - `references` [EXTRACTED]
- [[Cell]] - `references` [EXTRACTED]
- [[Engine]] - `references` [EXTRACTED]
- [[allow_1]] - `defines` [EXTRACTED]
- [[brick_kernel.h]] - `contains` [EXTRACTED]
- [[cells_2]] - `defines` [EXTRACTED]
- [[grid]] - `defines` [EXTRACTED]
- [[grid_level]] - `defines` [EXTRACTED]
- [[lookup()]] - `references` [EXTRACTED]
- [[nodes_1]] - `defines` [EXTRACTED]
- [[run()_4]] - `references` [EXTRACTED]
- [[scale_1]] - `defines` [EXTRACTED]
- [[slack]] - `defines` [EXTRACTED]
- [[stduint32_t cell_at()]] - `references` [EXTRACTED]
- [[uint32_t_47]] - `references` [EXTRACTED]
- [[why_unsure()]] - `references` [EXTRACTED]
- [[words_1]] - `defines` [EXTRACTED]
- [[x_6]] - `defines` [EXTRACTED]
- [[y_5]] - `defines` [EXTRACTED]
- [[z_5]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_170