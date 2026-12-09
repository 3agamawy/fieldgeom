---
source_file: "include/fieldgeom/brep/brick_kernel.h"
type: "code"
community: "Community 277"
location: "L81"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_277
---

# Cell

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::brick::Cell` · in [[brick_kernel.h]] · [include/fieldgeom/brep/brick_kernel.h:81](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_kernel.h:81)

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
- [[count_9]] - `defines` [EXTRACTED]
- [[error_4]] - `defines` [EXTRACTED]
- [[evaluate()_4]] - `references` [EXTRACTED]
- [[first_8]] - `defines` [EXTRACTED]
- [[side_10]] - `defines` [EXTRACTED]
- [[uint32_t_75]] - `references` [EXTRACTED]
- [[x_15]] - `defines` [EXTRACTED]
- [[y_11]] - `defines` [EXTRACTED]
- [[z_14]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_277