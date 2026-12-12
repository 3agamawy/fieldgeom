---
source_file: "include/fieldgeom/brep/bricks.h"
type: "code"
community: "Community 96"
location: "L25"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_96
---

# BrickOptions

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::BrickOptions` · in [[bricks.h]] · [include/fieldgeom/brep/bricks.h:25](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/bricks.h:25)

```cpp
struct BrickOptions {
  double margin = 0.25;  // how far the cube reaches past the solid, as a part of its size
  // No answer's bound is more than most_error + 3 allow: below 0.001 mm, the pass mark of step 4.
  double most_error = 6.5e-4;  // the largest arithmetic error a cell may have, in mm
  // Where the surface is far away a cell may have this error per mm of distance instead, if that is
  // more. Float32 cannot keep 0.001 mm at any distance. 0: it has to.
  double far_error = 0.0;
  double allow = 1e-4;        // what a decision right beside a face's boundary may add, in mm
  std::uint32_t entries = 8;  // a cell with more work than this is split,
  double worth = 3e-5;        // if its share of the cube times its work is more than this
  int deepest = 12;           // how often the cube may be halved, at most brick::kLevels
  std::uint32_t cells = 16'000'000;  // a last limit: past it nothing is split
  unsigned threads = 1;
};
```
<!-- context:end -->

## Connections
- [[dot-in_parts()]] - `references` [EXTRACTED]
- [[Settings]] - `references` [EXTRACTED]
- [[allow_1]] - `defines` [EXTRACTED]
- [[brick_tables()]] - `references` [EXTRACTED]
- [[bricks.h]] - `contains` [EXTRACTED]
- [[build_bricks()]] - `references` [EXTRACTED]
- [[cells_10]] - `defines` [EXTRACTED]
- [[deepest_1]] - `defines` [EXTRACTED]
- [[entries_2]] - `defines` [EXTRACTED]
- [[far_error_1]] - `defines` [EXTRACTED]
- [[margin_1]] - `defines` [EXTRACTED]
- [[most_error_1]] - `defines` [EXTRACTED]
- [[motion_options()]] - `references` [EXTRACTED]
- [[simulate()]] - `references` [EXTRACTED]
- [[threads_9]] - `defines` [EXTRACTED]
- [[uint32_t_111]] - `references` [EXTRACTED]
- [[worth_1]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_96