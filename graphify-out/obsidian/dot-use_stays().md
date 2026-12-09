---
source_file: "include/fieldgeom/brep/brick_tree.h"
type: "code"
community: "Community 39"
location: "L243"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_39
---

# .use_stays()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::brick::Batch::use_stays` · in [[brick_tree.h]] · [include/fieldgeom/brep/brick_tree.h:243](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_tree.h:243)

```cpp
  FG_HD bool use_stays(u32 child, const P<float>& c, float h, const Corners<float>& at,
                       u32 id) const {
    const UseT<float>& u = parts.uses[id];
    const CurveT<float>& k = parts.curves[u.curve];
    const float T = cell[child].upper + 2.0F * h;
    const NearT<float> n = near_to(k, u.n, c);
    if (k.kind == kDark) {
      return n.dist - k.err <= T + static_cast<float>(plan.slack) + 0.01F;
    }
    if (n.dist - k.err - k.off > T + pad(k.err) || span(k, c, h) == kNone ||
        (k.kind == kPoint && beaten(parts, u, c, h)) || at.beats(c, k, n.x, pad(k.err))) {
      return false;
    }
    // A slanted face fills little of its box.
    const float reach = T + pad(k.err) + k.err + k.off;
    return k.kind != kPatch || patch_near(u, child, reach);
  }
```
<!-- context:end -->

## Connections
- [[dot-pad()]] - `calls` [EXTRACTED]
- [[dot-patch_near()]] - `calls` [EXTRACTED]
- [[Batch]] - `method` [EXTRACTED]
- [[Corners_4]] - `references` [EXTRACTED]
- [[FG_HD_4]] - `references` [EXTRACTED]
- [[FG_HD_5]] - `references` [EXTRACTED]
- [[P]] - `references` [EXTRACTED]
- [[beaten()]] - `calls` [INFERRED]
- [[grow()_2]] - `calls` [INFERRED]
- [[near_to()]] - `calls` [INFERRED]
- [[span()]] - `calls` [INFERRED]
- [[u32]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_39