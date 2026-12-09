---
source_file: "include/fieldgeom/brep/brick_tree.h"
type: "code"
community: "Community 67"
location: "L236"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_67
---

# .patch_near()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::brick::Batch::patch_near` · in [[brick_tree.h]] · [include/fieldgeom/brep/brick_tree.h:236](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_tree.h:236)

```cpp
  // May the part be nearer than `reach` to the centre of a child?
  FG_HD bool patch_near(const UseT<float>& u, u32 child, float reach) const {
    float limit = reach;
    const bool all = pieces_of(
        u, child, kTriesToTell, [&limit] { return limit; },
        [&limit](const PatchFootF&) { limit = -kOff; });  // one is enough
    return !all || limit < reach;
  }
```
<!-- context:end -->

## Connections
- [[dot-pieces_of()]] - `calls` [EXTRACTED]
- [[dot-use_stays()]] - `calls` [EXTRACTED]
- [[Batch]] - `method` [EXTRACTED]
- [[FG_HD_6]] - `references` [EXTRACTED]
- [[FG_HD_7]] - `references` [EXTRACTED]
- [[UseT]] - `references` [EXTRACTED]
- [[u32]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_67