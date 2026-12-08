---
source_file: "include/fieldgeom/brep/brick_kernel.h"
type: "code"
community: "Community 86"
location: "L178"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_86
---

# unit_of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brick_kernel.h]] · [include/fieldgeom/brep/brick_kernel.h:178](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_kernel.h:178)

```cpp
FG_HD V3 unit_of(const Radial& o) {
  return o.rho > 0.0F ? (1.0F / o.rho) * o.r : V3{1.0F, 0.0F, 0.0F};
}
```
<!-- context:end -->

## Connections
- [[FG_HD_4]] - `references` [EXTRACTED]
- [[Radial]] - `references` [EXTRACTED]
- [[brick_kernel.h]] - `contains` [EXTRACTED]
- [[foot_of()]] - `calls` [EXTRACTED]
- [[nearby()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_86