---
source_file: "include/fieldgeom/brep/brick_scene.h"
type: "code"
community: "Community 223"
location: "L23"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_223
---

# Placed

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::brick::Placed` · in [[brick_scene.h]] · [include/fieldgeom/brep/brick_scene.h:23](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_scene.h:23)

```cpp
struct Placed {
  View view;
  double turn[9];  // from the world to the solid's own frame: turn * p + move
  double move[3];
  double lo[3], hi[3];  // the solid's box, in its own frame
  float more;           // what the place itself may add to an error, in mm
  std::uint32_t still;  // 1: it is where it was read. Float64 is slow on many cards
};
```
<!-- context:end -->

## Connections
- [[View_15]] - `references` [EXTRACTED]
- [[answer_at()]] - `references` [EXTRACTED]
- [[brick_scene.h]] - `contains` [EXTRACTED]
- [[from_box()]] - `references` [EXTRACTED]
- [[hi_10]] - `defines` [EXTRACTED]
- [[into()_1]] - `references` [EXTRACTED]
- [[lo_10]] - `defines` [EXTRACTED]
- [[lookup()]] - `references` [EXTRACTED]
- [[more]] - `defines` [EXTRACTED]
- [[move]] - `defines` [EXTRACTED]
- [[placed()_1]] - `references` [EXTRACTED]
- [[still]] - `defines` [EXTRACTED]
- [[turn_5]] - `defines` [EXTRACTED]
- [[turn_out()]] - `references` [EXTRACTED]
- [[uint32_t_41]] - `references` [EXTRACTED]
- [[view_10]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_223