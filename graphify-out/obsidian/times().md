---
source_file: "include/fieldgeom/brep/brick_parts.h"
type: "code"
community: "Community 11"
location: "L35"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_11
---

# times()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brick_parts.h]] · [include/fieldgeom/brep/brick_parts.h:35](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_parts.h:35)

```cpp
template <class R>
FG_HD P<R> times(R s, const P<R>& a) {
  return {s * a.x, s * a.y, s * a.z};
}
```
<!-- context:end -->

## Connections
- [[dot-beats()]] - `calls` [EXTRACTED]
- [[dot-beats_ring()]] - `calls` [EXTRACTED]
- [[FG_HD_1]] - `references` [EXTRACTED]
- [[P]] - `references` [EXTRACTED]
- [[across()]] - `calls` [EXTRACTED]
- [[axial()]] - `calls` [EXTRACTED]
- [[brick_parts.h]] - `contains` [EXTRACTED]
- [[curve()_1]] - `calls` [EXTRACTED]
- [[face()]] - `calls` [EXTRACTED]
- [[feet_of()]] - `calls` [EXTRACTED]
- [[foot()]] - `calls` [EXTRACTED]
- [[near_to()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_11