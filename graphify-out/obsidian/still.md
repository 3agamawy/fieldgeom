---
source_file: "include/fieldgeom/brep/brick_scene.h"
type: "code"
community: "Community 223"
location: "L29"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_223
---

# still

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brick_scene.h]] · [include/fieldgeom/brep/brick_scene.h:29](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_scene.h:29)

```cpp
  double lo[3], hi[3];  // the solid's box, in its own frame
  float more;           // what the place itself may add to an error, in mm
  std::uint32_t still;  // 1: it is where it was read. Float64 is slow on many cards
```
<!-- context:end -->

## Connections
- [[Placed_2]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_223