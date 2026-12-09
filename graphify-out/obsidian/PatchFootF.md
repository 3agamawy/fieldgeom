---
source_file: "include/fieldgeom/brep/brick_patch.h"
type: "code"
community: "Community 296"
location: "L86"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_296
---

# PatchFootF

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::brick::PatchFootF` · in [[brick_patch.h]] · [include/fieldgeom/brep/brick_patch.h:86](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_patch.h:86)

```cpp
struct PatchFootF {
  V3 y;       // from the nearest place to the point
  V3 n;       // the unit normal there that points out of the solid, or zero
  float far;  // the distance
  float low;  // no place of the piece is nearer than this
  int told;
};
```
<!-- context:end -->

## Connections
- [[V3]] - `references` [EXTRACTED]
- [[brick_patch.h]] - `contains` [EXTRACTED]
- [[far_1]] - `defines` [EXTRACTED]
- [[low]] - `defines` [EXTRACTED]
- [[n_5]] - `defines` [EXTRACTED]
- [[told_2]] - `defines` [EXTRACTED]
- [[y_11]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_296