---
source_file: "include/fieldgeom/brep/brick_tree.h"
type: "code"
community: "Community 39"
location: "L62"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_39
---

# low()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brick_tree.h]] · [include/fieldgeom/brep/brick_tree.h:62](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_tree.h:62)

```cpp
FG_HD P<float> low(const P<double>& v) {
  return {static_cast<float>(v.x), static_cast<float>(v.y), static_cast<float>(v.z)};
}
```
<!-- context:end -->

## Connections
- [[dot-centre()_1]] - `calls` [EXTRACTED]
- [[FG_HD_4]] - `references` [EXTRACTED]
- [[FG_HD_5]] - `references` [EXTRACTED]
- [[P]] - `references` [EXTRACTED]
- [[brick_tree.h]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_39