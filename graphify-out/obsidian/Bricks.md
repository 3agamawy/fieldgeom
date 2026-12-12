---
source_file: "include/fieldgeom/brep/bricks.h"
type: "code"
community: "Community 44"
location: "L49"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_44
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
- [[dot-copy()_3]] - `references` [EXTRACTED]
- [[dot-load()_3]] - `references` [EXTRACTED]
- [[dot-swap()_1]] - `references` [EXTRACTED]
- [[dot-view()_1]] - `method` [EXTRACTED]
- [[BrickEnginecreate()]] - `references` [EXTRACTED]
- [[BrickEnginecreate()_1]] - `references` [EXTRACTED]
- [[Bricksbytes()]] - `method` [EXTRACTED]
- [[Bricksview()]] - `method` [EXTRACTED]
- [[Cell_14]] - `references` [EXTRACTED]
- [[FaceSet_22]] - `references` [EXTRACTED]
- [[Fine_6]] - `references` [EXTRACTED]
- [[Solid_1]] - `references` [EXTRACTED]
- [[Standing]] - `references` [EXTRACTED]
- [[TEST()_44]] - `references` [EXTRACTED]
- [[Tables_1]] - `references` [EXTRACTED]
- [[View_16]] - `references` [EXTRACTED]
- [[bricks.h]] - `contains` [EXTRACTED]
- [[bricks_of()_1]] - `references` [EXTRACTED]
- [[build_bricks()]] - `references` [EXTRACTED]
- [[can_split()]] - `references` [EXTRACTED]
- [[cells_9]] - `defines` [EXTRACTED]
- [[compare()_2]] - `references` [EXTRACTED]
- [[dump()]] - `references` [EXTRACTED]
- [[entry_of()]] - `references` [EXTRACTED]
- [[evaluate()_3]] - `references` [EXTRACTED]
- [[fine_5]] - `defines` [EXTRACTED]
- [[grid_2]] - `defines` [EXTRACTED]
- [[impl__1]] - `references` [EXTRACTED]
- [[make_runs()]] - `references` [EXTRACTED]
- [[motion_of()]] - `references` [EXTRACTED]
- [[near_points()]] - `references` [EXTRACTED]
- [[nodes_5]] - `defines` [EXTRACTED]
- [[part_bricks()]] - `references` [EXTRACTED]
- [[part_bytes()]] - `references` [EXTRACTED]
- [[part_of()_1]] - `references` [EXTRACTED]
- [[passes()]] - `references` [EXTRACTED]
- [[points_of()_2]] - `references` [EXTRACTED]
- [[report()_2]] - `references` [EXTRACTED]
- [[run()_1]] - `references` [INFERRED]
- [[score()]] - `references` [EXTRACTED]
- [[set_11]] - `defines` [EXTRACTED]
- [[shape_23]] - `defines` [EXTRACTED]
- [[shared_ptr_50]] - `references` [EXTRACTED]
- [[slack_4]] - `defines` [EXTRACTED]
- [[split_bricks()]] - `references` [EXTRACTED]
- [[tables_6]] - `defines` [EXTRACTED]
- [[uint32_t_23]] - `references` [EXTRACTED]
- [[vector_135]] - `references` [EXTRACTED]
- [[word_ends()]] - `references` [EXTRACTED]
- [[words_2]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_44