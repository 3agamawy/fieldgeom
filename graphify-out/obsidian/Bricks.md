---
source_file: "include/fieldgeom/brep/bricks.h"
type: "code"
community: "Community 145"
location: "L49"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_145
---

# Bricks

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::Bricks` · in [[bricks.h]] · [include/fieldgeom/brep/bricks.h:49](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/bricks.h:49)

```cpp
struct Bricks {
  std::vector<std::uint32_t> grid;
  std::vector<std::uint32_t> nodes;
  std::vector<brick::Cell> cells;
  std::vector<float> words;
  brick::View shape{};  // all but the four arrays
  double slack = 0.0;   // the part of every bound that comes from the gaps of the file
  std::shared_ptr<const FaceSet> set;
  // For the second look (brick_fine.h). Null: there is none.
  std::shared_ptr<const brick::Tables> tables;
  std::shared_ptr<const brick::Fine> fine;

  brick::View view() const;
  std::size_t bytes() const;
};
```
<!-- context:end -->

## Connections
- [[dot-bytes()]] - `method` [EXTRACTED]
- [[dot-copy()_2]] - `references` [EXTRACTED]
- [[dot-load()_2]] - `references` [EXTRACTED]
- [[dot-view()]] - `method` [EXTRACTED]
- [[BrickEnginecreate()_1]] - `references` [EXTRACTED]
- [[BrickEnginecreate()]] - `references` [EXTRACTED]
- [[Bricksbytes()]] - `method` [EXTRACTED]
- [[Bricksview()]] - `method` [EXTRACTED]
- [[Cell_2]] - `references` [EXTRACTED]
- [[FaceSet_4]] - `references` [EXTRACTED]
- [[Fine_4]] - `references` [EXTRACTED]
- [[Standing]] - `references` [EXTRACTED]
- [[TEST()_17]] - `references` [EXTRACTED]
- [[Tables_1]] - `references` [EXTRACTED]
- [[View]] - `references` [EXTRACTED]
- [[bricks.h]] - `contains` [EXTRACTED]
- [[bricks_of()]] - `references` [EXTRACTED]
- [[build_bricks()]] - `references` [EXTRACTED]
- [[cells_1]] - `defines` [EXTRACTED]
- [[compare()]] - `references` [EXTRACTED]
- [[dump()]] - `references` [EXTRACTED]
- [[evaluate()]] - `references` [EXTRACTED]
- [[fine_3]] - `defines` [EXTRACTED]
- [[grid]] - `defines` [EXTRACTED]
- [[make_runs()]] - `references` [EXTRACTED]
- [[motion_of()]] - `references` [EXTRACTED]
- [[nodes_1]] - `defines` [EXTRACTED]
- [[passes()]] - `references` [EXTRACTED]
- [[points_of()_1]] - `references` [EXTRACTED]
- [[report()]] - `references` [EXTRACTED]
- [[run()_1]] - `references` [INFERRED]
- [[score()]] - `references` [EXTRACTED]
- [[set_1]] - `defines` [EXTRACTED]
- [[shape_8]] - `defines` [EXTRACTED]
- [[shared_ptr_8]] - `references` [EXTRACTED]
- [[slack_1]] - `defines` [EXTRACTED]
- [[tables_3]] - `defines` [EXTRACTED]
- [[uint32_t_15]] - `references` [EXTRACTED]
- [[vector_21]] - `references` [EXTRACTED]
- [[words]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_145