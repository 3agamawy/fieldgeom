---
source_file: "include/fieldgeom/brep/brick_kernel.h"
type: "code"
community: "Community 223"
location: "L103"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_223
---

# Answer

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::brick::Answer` · in [[brick_kernel.h]] · [include/fieldgeom/brep/brick_kernel.h:103](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_kernel.h:103)

```cpp
// SideOpen: only between evaluate() and settle_side().
struct Answer {
  // Certified: the signed distance. Else: no surface is nearer than this, on either side, and g is
  // the way off the nearest thing.
  float value = 0.0F;
  float bound = 0.0F;  // of the arithmetic. The gaps of the file come on top
  float gx = 0.0F, gy = 0.0F, gz = 0.0F;
  std::uint32_t face = 0;  // the nearest face. With kAskReference: a Why
  std::uint32_t state = kAskReference;
  std::uint32_t solid = 0;  // whose face it is, when there are several (brick_scene.h)
};
```
<!-- context:end -->

## Connections
- [[dot-evaluate()_2]] - `references` [EXTRACTED]
- [[Engine]] - `references` [EXTRACTED]
- [[answer_at()]] - `references` [EXTRACTED]
- [[ask()]] - `references` [EXTRACTED]
- [[bound_2]] - `defines` [EXTRACTED]
- [[brick_kernel.h]] - `contains` [EXTRACTED]
- [[evaluate()]] - `references` [EXTRACTED]
- [[face_13]] - `defines` [EXTRACTED]
- [[gx_1]] - `defines` [EXTRACTED]
- [[gy_1]] - `defines` [EXTRACTED]
- [[gz_1]] - `defines` [EXTRACTED]
- [[may_look_again()]] - `references` [EXTRACTED]
- [[settle_side()]] - `references` [EXTRACTED]
- [[side_of()_1]] - `references` [EXTRACTED]
- [[solid_5]] - `defines` [EXTRACTED]
- [[state_3]] - `defines` [EXTRACTED]
- [[uint32_t_55]] - `references` [EXTRACTED]
- [[value_6]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_223