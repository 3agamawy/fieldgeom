---
source_file: "include/fieldgeom/brep/bricks.h"
type: "code"
community: "Community 184"
location: "L49"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_184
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
- [[Cell_3]] - `references` [EXTRACTED]
- [[FaceSet_5]] - `references` [EXTRACTED]
- [[Fine_6]] - `references` [EXTRACTED]
- [[Standing]] - `references` [EXTRACTED]
- [[TEST()_17]] - `references` [EXTRACTED]
- [[Tables_1]] - `references` [EXTRACTED]
- [[View]] - `references` [EXTRACTED]
- [[bricks.h]] - `contains` [EXTRACTED]
- [[bricks_of()]] - `references` [EXTRACTED]
- [[build_bricks()]] - `references` [EXTRACTED]
- [[cells_5]] - `defines` [EXTRACTED]
- [[compare()]] - `references` [EXTRACTED]
- [[dump()_1]] - `references` [EXTRACTED]
- [[evaluate()]] - `references` [EXTRACTED]
- [[fine_5]] - `defines` [EXTRACTED]
- [[grid_2]] - `defines` [EXTRACTED]
- [[make_runs()]] - `references` [EXTRACTED]
- [[motion_of()]] - `references` [EXTRACTED]
- [[nodes_2]] - `defines` [EXTRACTED]
- [[points_of()_1]] - `references` [EXTRACTED]
- [[report()]] - `references` [EXTRACTED]
- [[run()_2]] - `references` [INFERRED]
- [[score()]] - `references` [EXTRACTED]
- [[set_1]] - `defines` [EXTRACTED]
- [[shape_7]] - `defines` [EXTRACTED]
- [[shared_ptr_14]] - `references` [EXTRACTED]
- [[slack_2]] - `defines` [EXTRACTED]
- [[tables_3]] - `defines` [EXTRACTED]
- [[uint32_t_18]] - `references` [EXTRACTED]
- [[vector_40]] - `references` [EXTRACTED]
- [[words_2]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_184