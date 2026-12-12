---
source_file: "include/fieldgeom/brep/brick_kernel.h"
type: "code"
community: "Community 446"
location: "L134"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_446
---

# Radial

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::brick::Radial` · in [[brick_kernel.h]] · [include/fieldgeom/brep/brick_kernel.h:134](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_kernel.h:134)

```cpp
// Where a point is in the frame of an axis: r points from the axis to it, rho is the length of r
// and m is rho minus the radius. `a` is r at the centre of the brick.
struct Radial {
  V3 r;
  float rho, m, up;
};
```
<!-- context:end -->

## Connections
- [[V3]] - `references` [EXTRACTED]
- [[brick_kernel.h]] - `contains` [EXTRACTED]
- [[m_4]] - `defines` [EXTRACTED]
- [[r_6]] - `defines` [EXTRACTED]
- [[rho_2]] - `defines` [EXTRACTED]
- [[unit_of()]] - `references` [EXTRACTED]
- [[up_3]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_446