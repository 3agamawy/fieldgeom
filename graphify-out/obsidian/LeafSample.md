---
source_file: "include/fieldgeom/compile/program.h"
type: "code"
community: "Community 329"
location: "L111"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_329
---

# LeafSample

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::compile::LeafSample` · in [[program.h]] · [include/fieldgeom/compile/program.h:111](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/compile/program.h:111)

```cpp
// The whole leaf interface. Every kind of leaf answers through these two functions.
//
// `value` is the leaf's field at the point. When lower_ok, the true signed distance to the leaf's
// shape is at least value.lo(); when upper_ok, it is at most value.hi(). A primitive sets both,
// so its value contains the true distance. `closest`, when has_closest, is a world box that
// contains a point lying exactly on the leaf's surface, a nearest one up to rounding.
struct LeafSample {
  Interval value;
  bool lower_ok = true;
  bool upper_ok = true;
  IVec3 closest;
  bool has_closest = true;
  Vec3 gradient;  // unit vector in world axes
  std::uint32_t face = 0;
};
```
<!-- context:end -->

## Connections
- [[IVec3]] - `references` [EXTRACTED]
- [[Interval]] - `references` [EXTRACTED]
- [[Scratch]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[closest_4]] - `defines` [EXTRACTED]
- [[face_26]] - `defines` [EXTRACTED]
- [[gradient_4]] - `defines` [EXTRACTED]
- [[has_closest_2]] - `defines` [EXTRACTED]
- [[leaf_eval()]] - `references` [EXTRACTED]
- [[lower_ok_1]] - `defines` [EXTRACTED]
- [[program.h]] - `contains` [EXTRACTED]
- [[uint32_t_86]] - `references` [EXTRACTED]
- [[upper_ok_1]] - `defines` [EXTRACTED]
- [[value_8]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_329