---
source_file: "include/fieldgeom/brep/brick_tree.h"
type: "code"
community: "Community 67"
location: "L373"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_67
---

# .is_open()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::brick::Batch::is_open` · in [[brick_tree.h]] · [include/fieldgeom/brep/brick_tree.h:373](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_tree.h:373)

```cpp
  // May the surface pass through the child?
  FG_HD bool is_open(u32 child) const {
    const P<float> c = centre(child);
    const float clear = H(child) + static_cast<float>(plan.slack) + pad(0.0F);
    for (u32 k = faces_from(child); k < faces_from(child + 1); ++k) {
      if (!(new_lower[k] > clear)) {
        return true;
      }
    }
    for (u32 k = uses_from(child); k < uses_from(child + 1); ++k) {
      const UseT<float>& u = parts.uses[new_use[k]];
      const CurveT<float>& curve = parts.curves[u.curve];
      if (curve.kind == kDark || !(near_to(curve, u.n, c).dist - curve.err - curve.off > clear)) {
        return true;
      }
    }
    return false;
  }
```
<!-- context:end -->

## Connections
- [[dot-H()]] - `calls` [EXTRACTED]
- [[dot-centre()_1]] - `calls` [EXTRACTED]
- [[dot-faces_from()]] - `calls` [EXTRACTED]
- [[dot-pad()]] - `calls` [EXTRACTED]
- [[dot-uses_from()]] - `calls` [EXTRACTED]
- [[Batch]] - `method` [EXTRACTED]
- [[FG_HD_6]] - `references` [EXTRACTED]
- [[FG_HD_7]] - `references` [EXTRACTED]
- [[grow()_2]] - `calls` [INFERRED]
- [[near_to()]] - `calls` [INFERRED]
- [[post()_2]] - `calls` [INFERRED]
- [[score_poses()]] - `calls` [INFERRED]
- [[u32]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_67