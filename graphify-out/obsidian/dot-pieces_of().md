---
source_file: "include/fieldgeom/brep/brick_tree.h"
type: "code"
community: "Community 95"
location: "L207"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_95
---

# .pieces_of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::brick::Batch::pieces_of` · in [[brick_tree.h]] · [include/fieldgeom/brep/brick_tree.h:207](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_tree.h:207)

```cpp
  template <class Limit, class See>
  FG_HD bool pieces_of(const UseT<float>& u, u32 child, int tries, const Limit& limit,
                       const See& see) const {
    const P<double> c = centre_of(plan, place[child]);
    return each_piece(patches, u.by, plan.mid.x + c.x, plan.mid.y + c.y, plan.mid.z + c.z,
                      {0.0F, 0.0F, 0.0F}, 0.0F, tries, limit, see);
  }
```
<!-- context:end -->

## Connections
- [[dot-on_patch()]] - `calls` [EXTRACTED]
- [[dot-patch_near()]] - `calls` [EXTRACTED]
- [[Batch]] - `method` [EXTRACTED]
- [[FG_HD_7]] - `references` [EXTRACTED]
- [[FG_HD_8]] - `references` [EXTRACTED]
- [[UseT]] - `references` [EXTRACTED]
- [[centre_of()]] - `calls` [EXTRACTED]
- [[each_piece()]] - `calls` [INFERRED]
- [[u32]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_95