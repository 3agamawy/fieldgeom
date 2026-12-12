---
source_file: "include/fieldgeom/prim/formula.h"
type: "code"
community: "Community 303"
location: "L128"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_303
---

# Answer

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::prim::formula::Answer` · in [[primformula.h]] · [include/fieldgeom/prim/formula.h:128](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/prim/formula.h:128)

```cpp
// The true distance is between lo and hi, always. An end that is not known is -kFar or kFar.
struct Answer {
  float lo, hi;
  float gx, gy, gz;    // the way in which the distance grows
  std::uint32_t step;  // whose shape is nearest
  std::uint32_t face;  // as prim/primitive.h numbers them. kPlate: see foot()
  std::uint32_t state;
};
```
<!-- context:end -->

## Connections
- [[close_look()]] - `references` [EXTRACTED]
- [[face_24]] - `defines` [EXTRACTED]
- [[gx_1]] - `defines` [EXTRACTED]
- [[gy_1]] - `defines` [EXTRACTED]
- [[gz_1]] - `defines` [EXTRACTED]
- [[hi_20]] - `defines` [EXTRACTED]
- [[lo_21]] - `defines` [EXTRACTED]
- [[primformula.h]] - `contains` [EXTRACTED]
- [[rim_look()]] - `references` [EXTRACTED]
- [[state_12]] - `defines` [EXTRACTED]
- [[step_9]] - `defines` [EXTRACTED]
- [[uint32_t_21]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_303