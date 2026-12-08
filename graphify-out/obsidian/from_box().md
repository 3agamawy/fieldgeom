---
source_file: "include/fieldgeom/brep/brick_scene.h"
type: "code"
community: "Community 223"
location: "L84"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_223
---

# from_box()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brick_scene.h]] · [include/fieldgeom/brep/brick_scene.h:84](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_scene.h:84)

```cpp
// No surface of the solid is nearer to q than this. Above 0, q is outside the solid.
FG_HD float from_box(const Placed& s, const double* q) {
  double sum = 0.0;
  for (int i = 0; i < 3; ++i) {
    const double d = q[i] < s.lo[i] ? s.lo[i] - q[i] : (q[i] > s.hi[i] ? q[i] - s.hi[i] : 0.0);
    sum += d * d;
  }
  return (1.0F - 4.8e-7F) * root(static_cast<float>(sum)) - s.more;
}
```
<!-- context:end -->

## Connections
- [[FG_HD_2]] - `references` [EXTRACTED]
- [[Placed_2]] - `references` [EXTRACTED]
- [[brick_scene.h]] - `contains` [EXTRACTED]
- [[lookup()]] - `calls` [EXTRACTED]
- [[root()_1]] - `calls` [INFERRED]
- [[score_pose()]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_223