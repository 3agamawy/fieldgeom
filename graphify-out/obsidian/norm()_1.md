---
source_file: "include/fieldgeom/brep/brick_parts.h"
type: "code"
community: "Community 11"
location: "L47"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_11
---

# norm()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brick_parts.h]] · [include/fieldgeom/brep/brick_parts.h:47](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_parts.h:47)

```cpp
template <class R>
FG_HD R norm(const P<R>& a) {
  return root(dot(a, a));
}
```
<!-- context:end -->

## Connections
- [[dot-beats()]] - `calls` [EXTRACTED]
- [[dot-measure()]] - `calls` [EXTRACTED]
- [[FG_HD]] - `references` [EXTRACTED]
- [[P]] - `references` [EXTRACTED]
- [[across()]] - `calls` [EXTRACTED]
- [[axial()]] - `calls` [EXTRACTED]
- [[brick_parts.h]] - `contains` [EXTRACTED]
- [[dot()_1]] - `calls` [EXTRACTED]
- [[face()]] - `calls` [EXTRACTED]
- [[foot()_1]] - `calls` [EXTRACTED]
- [[near_to()]] - `calls` [EXTRACTED]
- [[root()]] - `calls` [EXTRACTED]
- [[spread()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_11