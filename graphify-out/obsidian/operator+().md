---
source_file: "include/fieldgeom/brep/brick_parts.h"
type: "code"
community: "Community 11"
location: "L27"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_11
---

# operator+()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brick_parts.h]] · [include/fieldgeom/brep/brick_parts.h:27](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_parts.h:27)

```cpp
template <class R>
FG_HD P<R> operator+(const P<R>& a, const P<R>& b) {
  return {a.x + b.x, a.y + b.y, a.z + b.z};
}
```
<!-- context:end -->

## Connections
- [[FG_HD_1]] - `references` [EXTRACTED]
- [[P]] - `references` [EXTRACTED]
- [[brick_parts.h]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_11