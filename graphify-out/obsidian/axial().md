---
source_file: "include/fieldgeom/brep/brick_parts.h"
type: "code"
community: "Community 11"
location: "L176"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_11
---

# axial()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brick_parts.h]] · [include/fieldgeom/brep/brick_parts.h:176](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_parts.h:176)

```cpp
template <class R>
FG_HD Axial<R> axial(const P<R>& o, const P<R>& z, const P<R>& p) {
  Axial<R> a;
  const P<R> d = p - o;
  a.up = dot(d, z);
  a.flat = d - times(a.up, z);
  a.rho = norm(a.flat);
  return a;
}
```
<!-- context:end -->

## Connections
- [[dot-beats()]] - `calls` [EXTRACTED]
- [[dot-beats_ring()]] - `calls` [EXTRACTED]
- [[FG_HD]] - `references` [EXTRACTED]
- [[P]] - `references` [EXTRACTED]
- [[brick_parts.h]] - `contains` [EXTRACTED]
- [[dot()_1]] - `calls` [EXTRACTED]
- [[face()]] - `calls` [EXTRACTED]
- [[feet_of()]] - `calls` [EXTRACTED]
- [[foot()_1]] - `calls` [EXTRACTED]
- [[near_to()]] - `calls` [EXTRACTED]
- [[norm()_1]] - `calls` [EXTRACTED]
- [[spread()]] - `calls` [EXTRACTED]
- [[times()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_11