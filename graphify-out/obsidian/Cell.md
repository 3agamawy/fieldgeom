---
source_file: "include/fieldgeom/brep/brick_kernel.h"
type: "code"
community: "Community 292"
location: "L79"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_292
---

# Cell

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::brick::Cell` · in [[brick_kernel.h]] · [include/fieldgeom/brep/brick_kernel.h:79](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_kernel.h:79)

```cpp
struct Cell {
  double x, y, z;       // the centre
  std::uint32_t first;  // where its list starts, in words
  std::uint32_t count;  // how many entries it has
  std::uint32_t side;
  float error;  // no feature's distance is off by more than this
};
```
<!-- context:end -->

## Connections
- [[View]] - `references` [EXTRACTED]
- [[brick_kernel.h]] - `contains` [EXTRACTED]
- [[count_10]] - `defines` [EXTRACTED]
- [[error_5]] - `defines` [EXTRACTED]
- [[evaluate()_5]] - `references` [EXTRACTED]
- [[first_9]] - `defines` [EXTRACTED]
- [[side_14]] - `defines` [EXTRACTED]
- [[uint32_t_81]] - `references` [EXTRACTED]
- [[x_16]] - `defines` [EXTRACTED]
- [[y_12]] - `defines` [EXTRACTED]
- [[z_15]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_292