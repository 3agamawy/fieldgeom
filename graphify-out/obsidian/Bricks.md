---
source_file: "include/fieldgeom/brep/bricks.h"
type: "code"
community: "Community 184"
location: "L48"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_184
---

# Bricks

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::Bricks` · in [[bricks.h]] · [include/fieldgeom/brep/bricks.h:48](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/bricks.h:48)

```cpp
struct Bricks {
  std::vector<std::uint32_t> grid;
  std::vector<std::uint32_t> nodes;
  std::vector<brick::Cell> cells;
  std::vector<float> words;
  brick::View shape{};  // all but the four arrays
  double slack = 0.0;   // the part of every bound that comes from the gaps of the file
  std::shared_ptr<const FaceSet> set;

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
- [[Cell_2]] - `references` [EXTRACTED]
- [[FaceSet_7]] - `references` [EXTRACTED]
- [[TEST()_11]] - `references` [EXTRACTED]
- [[View]] - `references` [EXTRACTED]
- [[bricks.h]] - `contains` [EXTRACTED]
- [[bricks_of()]] - `references` [EXTRACTED]
- [[build_bricks()]] - `references` [EXTRACTED]
- [[cells_3]] - `defines` [EXTRACTED]
- [[compare()]] - `references` [EXTRACTED]
- [[dump()]] - `references` [EXTRACTED]
- [[evaluate()]] - `references` [EXTRACTED]
- [[grid]] - `defines` [EXTRACTED]
- [[make_runs()]] - `references` [EXTRACTED]
- [[motion_of()]] - `references` [EXTRACTED]
- [[nodes]] - `defines` [EXTRACTED]
- [[points_of()]] - `references` [EXTRACTED]
- [[report()]] - `references` [EXTRACTED]
- [[run()_2]] - `references` [INFERRED]
- [[score()]] - `references` [EXTRACTED]
- [[set_3]] - `defines` [EXTRACTED]
- [[shape_8]] - `defines` [EXTRACTED]
- [[shared_ptr_14]] - `references` [EXTRACTED]
- [[slack]] - `defines` [EXTRACTED]
- [[uint32_t_18]] - `references` [EXTRACTED]
- [[vector_36]] - `references` [EXTRACTED]
- [[words]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_184