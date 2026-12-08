---
source_file: "include/fieldgeom/brep/brick_kernel.h"
type: "code"
community: "Community 86"
location: "L191"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_86
---

# loosened()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brick_kernel.h]] · [include/fieldgeom/brep/brick_kernel.h:191](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_kernel.h:191)

```cpp
// Takes away what the normal of a loose entry may be off.
FG_HD Near loosened(std::uint32_t flags, Near o) {
  if ((flags & kLoose) != 0U) {
    const float by = kLooseBy * o.dist;
    o.w = o.w > by ? o.w - by : (o.w < -by ? o.w + by : 0.0F);
  }
  return o;
}
```
<!-- context:end -->

## Connections
- [[FG_HD_5]] - `references` [EXTRACTED]
- [[Near]] - `references` [EXTRACTED]
- [[brick_kernel.h]] - `contains` [EXTRACTED]
- [[nearby()]] - `calls` [EXTRACTED]
- [[uint32_t_62]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_86