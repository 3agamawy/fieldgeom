---
source_file: "include/fieldgeom/brep/brick_kernel.h"
type: "code"
community: "Community 324"
location: "L159"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_324
---

# Near

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::brick::Near` · in [[brick_kernel.h]] · [include/fieldgeom/brep/brick_kernel.h:159](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_kernel.h:159)

```cpp
// What one edge, corner or box says about a point: the way from its nearest point to the point,
// and how far that way goes along the stored normal.
struct Near {
  V3 y;
  float dist;  // kFar: the nearest point of the curve is not on the edge
  float w;
};
```
<!-- context:end -->

## Connections
- [[V3]] - `references` [EXTRACTED]
- [[brick_kernel.h]] - `contains` [EXTRACTED]
- [[dist_2]] - `defines` [EXTRACTED]
- [[loosened()]] - `references` [EXTRACTED]
- [[w_2]] - `defines` [EXTRACTED]
- [[y_13]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_324