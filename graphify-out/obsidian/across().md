---
source_file: "include/fieldgeom/brep/brick_parts.h"
type: "code"
community: "Community 11"
location: "L72"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_11
---

# across()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brick_parts.h]] · [include/fieldgeom/brep/brick_parts.h:72](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_parts.h:72)

```cpp
// Some unit vector across z.
template <class R>
FG_HD P<R> across(const P<R>& z) {
  const P<R> o = away(z.x) < R(0.6) ? P<R>{R(1), R(0), R(0)} : P<R>{R(0), R(1), R(0)};
  const P<R> v = cross(z, o);
  return times(R(1) / norm(v), v);
}
```
<!-- context:end -->

## Connections
- [[FG_HD]] - `references` [EXTRACTED]
- [[P]] - `references` [EXTRACTED]
- [[away()]] - `calls` [EXTRACTED]
- [[brick_parts.h]] - `contains` [EXTRACTED]
- [[cross()]] - `calls` [EXTRACTED]
- [[foot()_1]] - `calls` [EXTRACTED]
- [[near_to()]] - `calls` [EXTRACTED]
- [[norm()_1]] - `calls` [EXTRACTED]
- [[times()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_11