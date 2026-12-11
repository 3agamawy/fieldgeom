---
source_file: "include/fieldgeom/prim/formula_edges.h"
type: "code"
community: "Community 159"
location: "L146"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_159
---

# std::uint32_t face_count()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::prim::formula::std::uint32_t face_count` · in [[formula_edges.h]] · [include/fieldgeom/prim/formula_edges.h:146](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/prim/formula_edges.h:146)

```cpp
FG_HOT std::uint32_t face_count(const Step& l) {
  switch (l.shape) {
    case 2:
      return 6;
    case 3:
    case 5:
      return 3;
    case kPlate:
      return l.round > 0.0F && (l.open & 1U) == 0U ? 18 : 10;
    default:
      return 1;
  }
}
```
<!-- context:end -->

## Connections
- [[FG_HOT_1]] - `references` [EXTRACTED]
- [[Step]] - `references` [EXTRACTED]
- [[formula_edges.h]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_159