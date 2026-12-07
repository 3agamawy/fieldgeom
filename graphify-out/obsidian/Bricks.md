---
source_file: "include/fieldgeom/brep/bricks.h"
type: "code"
community: "Community 184"
location: "L32"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_184
---

# Bricks

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::Bricks` · in [[bricks.h]] · [include/fieldgeom/brep/bricks.h:32](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/bricks.h:32)

```cpp
struct Bricks {
  std::vector<std::uint32_t> grid;
  std::vector<std::uint32_t> nodes;
  std::vector<brick::Cell> cells;
  std::vector<float> words;
  Vec3 low;           // the low corner of the cube
  double side = 0.0;  // and its side, a power of two
  int grid_level = 0;
  double allow = 0.0;
  double slack = 0.0;  // the part of every bound that comes from the gaps of the file
  std::shared_ptr<const FaceSet> set;

  brick::View view() const;
  std::size_t bytes() const;
};
```
<!-- context:end -->

## Connections
- [[dot-bytes()]] - `method` [EXTRACTED]
- [[dot-load()_1]] - `references` [EXTRACTED]
- [[dot-view()]] - `method` [EXTRACTED]
- [[BrickEnginecreate()]] - `references` [EXTRACTED]
- [[BrickEnginecreate()_1]] - `references` [EXTRACTED]
- [[Bricksbytes()]] - `method` [EXTRACTED]
- [[Bricksview()]] - `method` [EXTRACTED]
- [[Cell_3]] - `references` [EXTRACTED]
- [[FaceSet_4]] - `references` [EXTRACTED]
- [[TEST()_10]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[allow_2]] - `defines` [EXTRACTED]
- [[bricks.h]] - `contains` [EXTRACTED]
- [[bricks_of()]] - `references` [EXTRACTED]
- [[build_bricks()]] - `references` [EXTRACTED]
- [[cells_4]] - `defines` [EXTRACTED]
- [[compare()]] - `references` [EXTRACTED]
- [[dump()_1]] - `references` [EXTRACTED]
- [[evaluate()]] - `references` [EXTRACTED]
- [[grid_1]] - `defines` [EXTRACTED]
- [[grid_level_1]] - `defines` [EXTRACTED]
- [[low]] - `defines` [EXTRACTED]
- [[nodes_2]] - `defines` [EXTRACTED]
- [[points_of()]] - `references` [EXTRACTED]
- [[report()]] - `references` [EXTRACTED]
- [[run()_3]] - `references` [INFERRED]
- [[set_2]] - `defines` [EXTRACTED]
- [[shared_ptr_10]] - `references` [EXTRACTED]
- [[side_4]] - `defines` [EXTRACTED]
- [[slack_1]] - `defines` [EXTRACTED]
- [[uint32_t_3]] - `references` [EXTRACTED]
- [[vector_36]] - `references` [EXTRACTED]
- [[words_2]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_184