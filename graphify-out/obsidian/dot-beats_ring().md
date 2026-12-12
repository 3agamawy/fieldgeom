---
source_file: "include/fieldgeom/brep/brick_parts.h"
type: "code"
community: "Community 11"
location: "L447"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_11
---

# .beats_ring()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::brick::Corners::beats_ring` · in [[brick_parts.h]] · [include/fieldgeom/brep/brick_parts.h:447](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_parts.h:447)

```cpp
  // For everything within r of the circle about o.
  FG_HD bool beats_ring(const P<R>& c, const P<R>& o, const P<R>& z, R big, R r, R pad) const {
    const Axial<R> l = axial(o, z, c);
    if (l.rho >= big) {
      return beats(c, o + times(big / l.rho, l.flat), r, pad);
    }
    const R len = length(big - l.rho, l.up);
    if (!(len > r + pad)) {
      return false;
    }
    R lower[8];
    for (int k = 0; k < 8; ++k) {
      const Axial<R> p = axial(o, z, at[k]);
      lower[k] = ((big - l.rho) * (big - p.rho) + l.up * p.up) / len - r;
    }
    return beats(lower, pad);
  }
```
<!-- context:end -->

## Connections
- [[dot-beats()]] - `calls` [EXTRACTED]
- [[Corners_1]] - `method` [EXTRACTED]
- [[FG_HD]] - `references` [EXTRACTED]
- [[P]] - `references` [EXTRACTED]
- [[axial()]] - `calls` [EXTRACTED]
- [[length()]] - `calls` [EXTRACTED]
- [[times()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_11