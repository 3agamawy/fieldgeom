---
source_file: "include/fieldgeom/brep/brick_scene.h"
type: "code"
community: "Community 223"
location: "L72"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_223
---

# turn_out()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brick_scene.h]] · [include/fieldgeom/brep/brick_scene.h:72](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_scene.h:72)

```cpp
FG_HD void turn_out(const Placed& s, float& x, float& y, float& z) {
  if (s.still != 0) {
    return;
  }
  const float g[3] = {x, y, z};
  float* const out[3] = {&x, &y, &z};
  for (int i = 0; i < 3; ++i) {
    *out[i] = static_cast<float>(s.turn[i]) * g[0] + static_cast<float>(s.turn[3 + i]) * g[1] +
              static_cast<float>(s.turn[6 + i]) * g[2];
  }
}
```
<!-- context:end -->

## Connections
- [[FG_HD_4]] - `references` [EXTRACTED]
- [[Placed_3]] - `references` [EXTRACTED]
- [[brick_scene.h]] - `contains` [EXTRACTED]
- [[lookup()]] - `calls` [EXTRACTED]
- [[score_solid()]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_223