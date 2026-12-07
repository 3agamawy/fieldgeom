---
source_file: "include/fieldgeom/brep/brick_kernel.h"
type: "code"
community: "Community 86"
location: "L117"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_86
---

# View

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::brick::View` · in [[brick_kernel.h]] · [include/fieldgeom/brep/brick_kernel.h:117](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_kernel.h:117)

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
- [[Bricks]] - `references` [EXTRACTED]
- [[Bricksview()]] - `references` [EXTRACTED]
- [[Cell]] - `references` [EXTRACTED]
- [[Engine]] - `references` [EXTRACTED]
- [[TEST()_5]] - `references` [EXTRACTED]
- [[Tables]] - `references` [EXTRACTED]
- [[allow_1]] - `defines` [EXTRACTED]
- [[ask()]] - `references` [EXTRACTED]
- [[brick_kernel.h]] - `contains` [EXTRACTED]
- [[build_all()]] - `references` [EXTRACTED]
- [[cells_5]] - `defines` [EXTRACTED]
- [[grid_2]] - `defines` [EXTRACTED]
- [[grid_level_1]] - `defines` [EXTRACTED]
- [[lookup()]] - `references` [EXTRACTED]
- [[nodes_4]] - `defines` [EXTRACTED]
- [[scale_3]] - `defines` [EXTRACTED]
- [[score_pose()]] - `references` [EXTRACTED]
- [[score_poses()]] - `references` [EXTRACTED]
- [[settle_side()]] - `references` [EXTRACTED]
- [[side_of()_1]] - `references` [EXTRACTED]
- [[sides()]] - `references` [EXTRACTED]
- [[slack_3]] - `defines` [EXTRACTED]
- [[stduint32_t cell_at()]] - `references` [EXTRACTED]
- [[stduint32_t cell_of()]] - `references` [EXTRACTED]
- [[uint32_t_51]] - `references` [EXTRACTED]
- [[why_unsure()]] - `references` [EXTRACTED]
- [[words_3]] - `defines` [EXTRACTED]
- [[x_15]] - `defines` [EXTRACTED]
- [[y_13]] - `defines` [EXTRACTED]
- [[z_14]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_86