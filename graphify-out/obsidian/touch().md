---
source_file: "include/fieldgeom/view/cells.h"
type: "code"
community: "Community 246"
location: "L89"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_246
---

# touch()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[cells.h]] · [include/fieldgeom/view/cells.h:89](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/view/cells.h:89)

```cpp
// True when the two boxes share a point.
constexpr bool touch(const Box3& a, const Box3& b) {
  return a.lo.x <= b.hi.x && b.lo.x <= a.hi.x && a.lo.y <= b.hi.y && b.lo.y <= a.hi.y &&
         a.lo.z <= b.hi.z && b.lo.z <= a.hi.z;
}
```
<!-- context:end -->

## Connections
- [[Box3]] - `references` [EXTRACTED]
- [[cells.h]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_246