---
source_file: "include/fieldgeom/query/query.h"
type: "code"
community: "Community 391"
location: "L82"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_391
---

# Highest

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::query::Highest` · in [[query.h]] · [include/fieldgeom/query/query.h:82](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/query/query.h:82)

```cpp
// The highest point of a shape over a window: the largest z at which a point (x, y, z) of the
// window is in the shape (docs/specs/PHASE_2_M1.md, C1). The search splits boxes and keeps only
// what the field's range says: a box that is certainly outside is dropped, and a box, or a
// point on the floor of a box, that is certainly inside raises the height known so far. So `z`
// encloses the height whatever the field looks like: nothing is decided by a value that has no
// bound.
struct Highest {
  bool found = false;       // false: no box of the window was certainly in the shape
  bool complete = true;     // false: the boxes ran out before `z` was as narrow as asked
  Interval z;               // encloses the height when found. Its radius is the error bound
  Vec3 at;                  // a point of the shape at the height z.lo()
  std::uint64_t boxes = 0;  // boxes looked at
  std::uint64_t cuts[3] = {0, 0, 0};  // how often a box was halved along x, y and z
  Box3 last;                          // the last box looked at
};
```
<!-- context:end -->

## Connections
- [[Box3]] - `references` [EXTRACTED]
- [[Interval]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[at_28]] - `defines` [EXTRACTED]
- [[boxes]] - `defines` [EXTRACTED]
- [[complete_4]] - `defines` [EXTRACTED]
- [[cuts_2]] - `defines` [EXTRACTED]
- [[found_10]] - `defines` [EXTRACTED]
- [[highest_point()]] - `references` [EXTRACTED]
- [[last_2]] - `defines` [EXTRACTED]
- [[query.h]] - `contains` [EXTRACTED]
- [[uint64_t_51]] - `references` [EXTRACTED]
- [[z_22]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_391