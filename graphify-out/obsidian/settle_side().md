---
source_file: "include/fieldgeom/brep/brick_kernel.h"
type: "code"
community: "Community 86"
location: "L657"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_86
---

# settle_side()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brick_kernel.h]] · [include/fieldgeom/brep/brick_kernel.h:657](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_kernel.h:657)

```cpp
template <bool kPatches = true>
FG_HD Answer settle_side(const View& view, double px, double py, double pz, const Answer& from) {
  Answer o = from;
  const float side = side_of<kPatches>(view, px, py, pz, from);
  if (side == 0.0F) {
    o.state = kAskReference;
    o.face = kNoSide;
    o.value = larger(from.value - from.bound, 0.0F);
    o.bound = 0.0F;
    return o;
  }
  o.state = kCertified;
  o.value = side * from.value;
  o.gx = side * from.gx;
  o.gy = side * from.gy;
  o.gz = side * from.gz;
  return o;
}
```
<!-- context:end -->

## Connections
- [[Answer]] - `references` [EXTRACTED]
- [[FG_HD_7]] - `references` [EXTRACTED]
- [[View]] - `references` [EXTRACTED]
- [[brick_kernel.h]] - `contains` [EXTRACTED]
- [[lookup()_1]] - `calls` [EXTRACTED]
- [[second_look()]] - `calls` [INFERRED]
- [[side_of()_1]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_86