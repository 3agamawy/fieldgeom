---
source_file: "include/fieldgeom/sweep/sweep.h"
type: "code"
community: "Community 14"
location: "L63"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_14
---

# SweptSample

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::sweep::SweptSample` · in [[sweep.h]] · [include/fieldgeom/sweep/sweep.h:63](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/sweep/sweep.h:63)

```cpp
struct SweptSample {
  // The field at the point. When lower_ok, the true signed distance to the swept solid is at
  // least value.lo(); when upper_ok, at most value.hi().
  Interval value;
  bool lower_ok = false;
  bool upper_ok = true;
  // When has_closest: a box that contains a point lying exactly on the surface of the swept
  // solid. One end of the box was found inside the solid and the other outside it.
  IVec3 closest;
  bool has_closest = false;
  Vec3 gradient;            // unit vector, the direction in which the field grows
  std::uint32_t move = 0;   // the move the answer comes from
  std::uint32_t stage = 0;  // the stage of the tool the answer comes from
};
```
<!-- context:end -->

## Connections
- [[dot-eval()_12]] - `references` [EXTRACTED]
- [[dot-eval_all()]] - `references` [EXTRACTED]
- [[IVec3]] - `references` [EXTRACTED]
- [[Interval]] - `references` [EXTRACTED]
- [[Sweptsample()]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[closest_1]] - `defines` [EXTRACTED]
- [[gradient_2]] - `defines` [EXTRACTED]
- [[has_closest]] - `defines` [EXTRACTED]
- [[lower_ok_1]] - `defines` [EXTRACTED]
- [[move_3]] - `defines` [EXTRACTED]
- [[stage_2]] - `defines` [EXTRACTED]
- [[sweep.h]] - `contains` [EXTRACTED]
- [[uint32_t_16]] - `references` [EXTRACTED]
- [[upper_ok_1]] - `defines` [EXTRACTED]
- [[value_6]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_14