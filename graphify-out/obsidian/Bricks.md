---
source_file: "include/fieldgeom/brep/bricks.h"
type: "code"
community: "Community 48"
location: "L49"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_48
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
- [[dot-load()_1]] - `references` [EXTRACTED]
- [[dot-view()]] - `method` [EXTRACTED]
- [[BrickEnginecreate()]] - `references` [EXTRACTED]
- [[BrickEnginecreate()_1]] - `references` [EXTRACTED]
- [[Bricksbytes()]] - `method` [EXTRACTED]
- [[Bricksview()]] - `method` [EXTRACTED]
- [[Cell_4]] - `references` [EXTRACTED]
- [[FaceSet_12]] - `references` [EXTRACTED]
- [[Fine_6]] - `references` [EXTRACTED]
- [[Standing]] - `references` [EXTRACTED]
- [[TEST()_16]] - `references` [EXTRACTED]
- [[Tables_1]] - `references` [EXTRACTED]
- [[View]] - `references` [EXTRACTED]
- [[bricks.h]] - `contains` [EXTRACTED]
- [[bricks_of()]] - `references` [EXTRACTED]
- [[build_bricks()]] - `references` [EXTRACTED]
- [[cells_4]] - `defines` [EXTRACTED]
- [[compare()_1]] - `references` [EXTRACTED]
- [[dump()_1]] - `references` [EXTRACTED]
- [[evaluate()]] - `references` [EXTRACTED]
- [[fine_5]] - `defines` [EXTRACTED]
- [[grid_2]] - `defines` [EXTRACTED]
- [[make_runs()]] - `references` [EXTRACTED]
- [[motion_of()]] - `references` [EXTRACTED]
- [[nodes_4]] - `defines` [EXTRACTED]
- [[points_of()_1]] - `references` [EXTRACTED]
- [[report()]] - `references` [EXTRACTED]
- [[run()_1]] - `references` [INFERRED]
- [[score()]] - `references` [EXTRACTED]
- [[set_5]] - `defines` [EXTRACTED]
- [[shape_14]] - `defines` [EXTRACTED]
- [[shared_ptr_19]] - `references` [EXTRACTED]
- [[slack_3]] - `defines` [EXTRACTED]
- [[tables_5]] - `defines` [EXTRACTED]
- [[uint32_t_19]] - `references` [EXTRACTED]
- [[vector_60]] - `references` [EXTRACTED]
- [[words_3]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_48