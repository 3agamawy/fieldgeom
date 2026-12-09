---
source_file: "include/fieldgeom/brep/brick_scene.h"
type: "code"
community: "Community 223"
location: "L61"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_223
---

# into()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brick_scene.h]] · [include/fieldgeom/brep/brick_scene.h:61](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_scene.h:61)

```cpp
FG_HD void into(const Placed& s, double px, double py, double pz, double* q) {
  if (s.still != 0) {
    q[0] = px;
    q[1] = py;
    q[2] = pz;
    return;
  }
  for (int i = 0; i < 3; ++i) {
    q[i] = (s.turn[3 * i] * px + s.turn[3 * i + 1] * py + s.turn[3 * i + 2] * pz) + s.move[i];
  }
}
```
<!-- context:end -->

## Connections
- [[FG_HD_4]] - `references` [EXTRACTED]
- [[Placed_2]] - `references` [EXTRACTED]
- [[brick_scene.h]] - `contains` [EXTRACTED]
- [[lookup()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_223