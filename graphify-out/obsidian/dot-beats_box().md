---
source_file: "include/fieldgeom/brep/brick_parts.h"
type: "code"
community: "Community 11"
location: "L442"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_11
---

# .beats_box()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::brick::Corners::beats_box` · in [[brick_parts.h]] · [include/fieldgeom/brep/brick_parts.h:442](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_parts.h:442)

```cpp
  FG_HD bool beats_box(const P<R>& c, const P<R>& lo, const P<R>& hi, R pad) const {
    return beats(c, P<R>{held(c.x, lo.x, hi.x), held(c.y, lo.y, hi.y), held(c.z, lo.z, hi.z)}, R(0),
                 pad);
  }
```
<!-- context:end -->

## Connections
- [[dot-beats()]] - `calls` [EXTRACTED]
- [[Corners]] - `method` [EXTRACTED]
- [[FG_HD_1]] - `references` [EXTRACTED]
- [[P]] - `references` [EXTRACTED]
- [[held()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_11