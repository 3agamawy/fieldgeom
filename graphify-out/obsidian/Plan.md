---
source_file: "include/fieldgeom/brep/brick_tree.h"
type: "code"
community: "Community 282"
location: "L31"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_282
---

# Plan

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::brick::Plan` · in [[brick_tree.h]] · [include/fieldgeom/brep/brick_tree.h:31](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_tree.h:31)

```cpp
struct Plan {
  P<double> mid;  // the centre of the cube, in the world
  double half;    // half its side
  double most_error;
  double far_error;
  double worth;
  double tolerance;
  double slack;
  double eps;  // the rounding of float64 on a solid of this size
  u32 entries;
  u32 most_cells;
  int deepest;
  float same;  // points this close together are one for float32
};
```
<!-- context:end -->

## Connections
- [[Batch]] - `references` [EXTRACTED]
- [[P]] - `references` [EXTRACTED]
- [[Tables]] - `references` [EXTRACTED]
- [[brick_tree.h]] - `contains` [EXTRACTED]
- [[build_tree()]] - `references` [EXTRACTED]
- [[centre_of()]] - `references` [EXTRACTED]
- [[corner_of()]] - `references` [EXTRACTED]
- [[deepest_1]] - `defines` [EXTRACTED]
- [[entries_1]] - `defines` [EXTRACTED]
- [[eps]] - `defines` [EXTRACTED]
- [[far_error_1]] - `defines` [EXTRACTED]
- [[grow()_3]] - `references` [EXTRACTED]
- [[half_1]] - `defines` [EXTRACTED]
- [[half_of()]] - `references` [EXTRACTED]
- [[mid_1]] - `defines` [EXTRACTED]
- [[most_cells]] - `defines` [EXTRACTED]
- [[most_error_1]] - `defines` [EXTRACTED]
- [[same_2]] - `defines` [EXTRACTED]
- [[sides()_1]] - `references` [EXTRACTED]
- [[slack_6]] - `defines` [EXTRACTED]
- [[tolerance_5]] - `defines` [EXTRACTED]
- [[u32]] - `references` [EXTRACTED]
- [[worth_1]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_282