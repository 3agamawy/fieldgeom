---
source_file: "include/fieldgeom/brep/brick_parts.h"
type: "code"
community: "Community 11"
location: "L39"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_11
---

# dot()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brick_parts.h]] · [include/fieldgeom/brep/brick_parts.h:39](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_parts.h:39)

```cpp
template <class R>
FG_HD R dot(const P<R>& a, const P<R>& b) {
  return a.x * b.x + a.y * b.y + a.z * b.z;
}
```
<!-- context:end -->

## Connections
- [[dot-beats()]] - `calls` [EXTRACTED]
- [[dot-offer()_1]] - `calls` [EXTRACTED]
- [[FG_HD]] - `references` [EXTRACTED]
- [[P]] - `references` [EXTRACTED]
- [[axial()]] - `calls` [EXTRACTED]
- [[beaten()]] - `calls` [EXTRACTED]
- [[brick_parts.h]] - `contains` [EXTRACTED]
- [[curve()]] - `calls` [EXTRACTED]
- [[face()]] - `calls` [EXTRACTED]
- [[feet_of()]] - `calls` [EXTRACTED]
- [[foot()_1]] - `calls` [EXTRACTED]
- [[near_to()]] - `calls` [EXTRACTED]
- [[norm()_1]] - `calls` [EXTRACTED]
- [[span()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_11