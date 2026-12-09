---
source_file: "include/fieldgeom/brep/brick_tree.h"
type: "code"
community: "Community 67"
location: "L266"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_67
---

# .vote_stays()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::brick::Batch::vote_stays` · in [[brick_tree.h]] · [include/fieldgeom/brep/brick_tree.h:266](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_tree.h:266)

```cpp
  FG_HD bool vote_stays(u32 s, const Corners<float>& at, u32 id) const {
    const FaceSum& f = seg[s];
    const UseT<float>& u = parts.uses[id];
    const CurveT<float>& k = parts.curves[u.curve];
    const NearT<float> n = near_to(k, u.n, f.q);
    return !(n.dist - k.err - k.off > f.limit) && span(k, f.q, f.wide) != kNone &&
           !(k.kind == kPoint && beaten(parts, u, f.q, f.wide)) &&
           !at.beats(f.q, k, n.x, pad(k.err) + f.own);
  }
```
<!-- context:end -->

## Connections
- [[dot-pad()]] - `calls` [EXTRACTED]
- [[Batch]] - `method` [EXTRACTED]
- [[Corners_4]] - `references` [EXTRACTED]
- [[FG_HD_6]] - `references` [EXTRACTED]
- [[FG_HD_7]] - `references` [EXTRACTED]
- [[beaten()]] - `calls` [INFERRED]
- [[grow()_2]] - `calls` [INFERRED]
- [[near_to()]] - `calls` [INFERRED]
- [[span()]] - `calls` [INFERRED]
- [[u32]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_67