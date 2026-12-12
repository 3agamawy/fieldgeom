---
source_file: "include/fieldgeom/brep/brick_kernel.h"
type: "code"
community: "Community 308"
location: "L255"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_308
---

# FootF

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::brick::FootF` · in [[brick_kernel.h]] · [include/fieldgeom/brep/brick_kernel.h:255](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_kernel.h:255)

```cpp
// The foot of a point on the whole surface of a face.
struct FootF {
  float s;        // the signed distance to the surface, positive outside the solid
  V3 n;           // the unit normal of the surface's own side
  float off;      // the distance along n
  float sense;    // +1: n points out of the solid. -1: into it
  float stretch;  // how much a small error across an axis grows on the way to the surface
  bool valid;
};
```
<!-- context:end -->

## Connections
- [[V3]] - `references` [EXTRACTED]
- [[brick_kernel.h]] - `contains` [EXTRACTED]
- [[n_5]] - `defines` [EXTRACTED]
- [[off_6]] - `defines` [EXTRACTED]
- [[s_1]] - `defines` [EXTRACTED]
- [[sense_2]] - `defines` [EXTRACTED]
- [[stretch_3]] - `defines` [EXTRACTED]
- [[valid]] - `defines` [EXTRACTED]
- [[vote()]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_308