---
source_file: "include/fieldgeom/brep/brick_tree.h"
type: "code"
community: "Community 106"
location: "L1071"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_106
---

# fine_of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brick_tree.h]] · [include/fieldgeom/brep/brick_tree.h:1071](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_tree.h:1071)

```cpp
// What the second look needs, with the tables wherever they were put.
inline Fine fine_of(const Tables& t, const PartsT<double>& parts, const u32* face_at) {
  return {parts, face_at, static_cast<u32>(t.face_at.size()), t.plan.mid,
          2.0 * (kSame + t.plan.tolerance) + t.plan.eps};
}
```
<!-- context:end -->

## Connections
- [[dot-keep()_2]] - `calls` [INFERRED]
- [[Fine_2]] - `references` [EXTRACTED]
- [[PartsT]] - `references` [EXTRACTED]
- [[Tables]] - `references` [EXTRACTED]
- [[brick_tree.h]] - `contains` [EXTRACTED]
- [[build_bricks()]] - `calls` [INFERRED]
- [[u32]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_106