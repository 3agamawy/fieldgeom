---
source_file: "include/fieldgeom/brep/brick_kernel.h"
type: "code"
community: "Community 86"
location: "L159"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_86
---

# finish_radial()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brick_kernel.h]] · [include/fieldgeom/brep/brick_kernel.h:159](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_kernel.h:159)

```cpp
FG_HD Radial finish_radial(V3 a, V3 flat, float radius, float c, bool direct) {
  Radial o;
  o.r = a + flat;
  o.rho = norm(o.r);
  o.m = direct ? o.rho - radius
               : c + (2.0F * dot(a, flat) + dot(flat, flat)) / (o.rho + (radius + c));
  o.up = 0.0F;
  return o;
}
```
<!-- context:end -->

## Connections
- [[FG_HD_2]] - `references` [EXTRACTED]
- [[V3]] - `references` [EXTRACTED]
- [[brick_kernel.h]] - `contains` [EXTRACTED]
- [[dot()_3]] - `calls` [EXTRACTED]
- [[foot_of()]] - `calls` [EXTRACTED]
- [[norm()_4]] - `calls` [EXTRACTED]
- [[radial()_1]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_86