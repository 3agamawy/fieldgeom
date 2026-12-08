---
source_file: "include/fieldgeom/brep/brick_kernel.h"
type: "code"
community: "Community 170"
location: "L119"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_170
---

# View

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::brick::View` · in [[brick_kernel.h]] · [include/fieldgeom/brep/brick_kernel.h:119](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_kernel.h:119)

```cpp
inline constexpr int kLevels = 20;  // a coordinate is a whole number below 2^kLevels
struct Fine;                        // brick_fine.h
struct View {
  const std::uint32_t* grid;
  const std::uint32_t* nodes;
  const Cell* cells;
  const float* words;
  double x, y, z;  // the low corner of the whole cube
  double scale;    // 2^kLevels over its side
  int grid_level;
  float allow;       // how much a decision beside a boundary may add to an error, in mm
  float slack;       // how far off the file's own gaps may make a distance, in mm
  const Fine* fine;  // for a second look in float64. Null: there is none
};
```
<!-- context:end -->

## Connections
- [[Bricks]] - `references` [EXTRACTED]
- [[Bricksview()]] - `references` [EXTRACTED]
- [[Cell]] - `references` [EXTRACTED]
- [[Engine]] - `references` [EXTRACTED]
- [[Fine_1]] - `references` [EXTRACTED]
- [[Placed_2]] - `references` [EXTRACTED]
- [[Solids]] - `references` [EXTRACTED]
- [[TEST()_5]] - `references` [EXTRACTED]
- [[Tables]] - `references` [EXTRACTED]
- [[allow_1]] - `defines` [EXTRACTED]
- [[brick_kernel.h]] - `contains` [EXTRACTED]
- [[build_all()]] - `references` [EXTRACTED]
- [[cells_4]] - `defines` [EXTRACTED]
- [[fine_3]] - `defines` [EXTRACTED]
- [[grid_1]] - `defines` [EXTRACTED]
- [[grid_level_1]] - `defines` [EXTRACTED]
- [[lookup()_1]] - `references` [EXTRACTED]
- [[may_look_again()]] - `references` [EXTRACTED]
- [[nodes_1]] - `defines` [EXTRACTED]
- [[placed()_2]] - `references` [EXTRACTED]
- [[scale_1]] - `defines` [EXTRACTED]
- [[second_look()]] - `references` [EXTRACTED]
- [[settle_side()]] - `references` [EXTRACTED]
- [[side_of()_1]] - `references` [EXTRACTED]
- [[sides()_1]] - `references` [EXTRACTED]
- [[slack_1]] - `defines` [EXTRACTED]
- [[stduint32_t cell_at()]] - `references` [EXTRACTED]
- [[stduint32_t cell_of()]] - `references` [EXTRACTED]
- [[uint32_t_55]] - `references` [EXTRACTED]
- [[why_unsure()]] - `references` [EXTRACTED]
- [[words_1]] - `defines` [EXTRACTED]
- [[x_10]] - `defines` [EXTRACTED]
- [[y_7]] - `defines` [EXTRACTED]
- [[z_9]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_170