---
source_file: "include/fieldgeom/brep/brick_tree.h"
type: "code"
community: "Community 95"
location: "L219"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_95
---

# .on_patch()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::brick::Batch::on_patch` · in [[brick_tree.h]] · [include/fieldgeom/brep/brick_tree.h:219](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_tree.h:219)

```cpp
  FG_HD OnPatch on_patch(const UseT<float>& u, u32 child, float reach) const {
    const P<float> at = centre(child);
    const float little = 0.25F * H(child);
    OnPatch o{reach, at};
    float limit = reach;
    pieces_of(
        u, child, kTriesToFind, [&limit] { return limit; },
        [&](const PatchFootF& f) {
          if (f.told == kHere && f.far < o.far) {
            o.far = f.far;
            o.x = {at.x - f.y.x, at.y - f.y.y, at.z - f.y.z};
            limit = f.far - little;
          }
        });
    return o;
  }
```
<!-- context:end -->

## Connections
- [[dot-H()]] - `calls` [EXTRACTED]
- [[dot-centre()_1]] - `calls` [EXTRACTED]
- [[dot-pieces_of()]] - `calls` [EXTRACTED]
- [[Batch]] - `method` [EXTRACTED]
- [[FG_HD_7]] - `references` [EXTRACTED]
- [[FG_HD_8]] - `references` [EXTRACTED]
- [[UseT]] - `references` [EXTRACTED]
- [[grow()_3]] - `calls` [INFERRED]
- [[u32]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_95