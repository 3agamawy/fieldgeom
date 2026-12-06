---
source_file: "include/fieldgeom/prim/primitive.h"
type: "code"
community: "Fixture Solid Builders"
location: "L26"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Solid_Builders
---

# Params

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[primitive.h]] · [include/fieldgeom/prim/primitive.h:26](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/prim/primitive.h:26)

```cpp
// The sizes of one primitive, in the order kernels.h lists them:
//   plane (nx, ny, nz, d)   sphere (r)        box (hx, hy, hz)   cylinder (r, h)
//   capsule (r, h)          cone (r1, r2, h)  torus (R, r)
// Entries that a shape does not use are zero.
using Params = std::array<double, 8>;
```
<!-- context:end -->

## Connections
- [[dot-sizes()]] - `references` [EXTRACTED]
- [[Case]] - `references` [EXTRACTED]
- [[Hand]] - `references` [EXTRACTED]
- [[Leaf]] - `references` [EXTRACTED]
- [[Placed_1]] - `references` [EXTRACTED]
- [[bounds()]] - `references` [EXTRACTED]
- [[box_foot()]] - `references` [EXTRACTED]
- [[capsule_foot()]] - `references` [EXTRACTED]
- [[check()]] - `references` [EXTRACTED]
- [[cone_foot()]] - `references` [EXTRACTED]
- [[cylinder_foot()]] - `references` [EXTRACTED]
- [[eval()]] - `references` [EXTRACTED]
- [[foot()_1]] - `references` [EXTRACTED]
- [[kernel_sizes()]] - `references` [EXTRACTED]
- [[plain_value()]] - `references` [EXTRACTED]
- [[plane_foot()]] - `references` [EXTRACTED]
- [[primitive.h]] - `contains` [EXTRACTED]
- [[range()]] - `references` [EXTRACTED]
- [[sphere_foot()]] - `references` [EXTRACTED]
- [[torus_foot()]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Solid_Builders