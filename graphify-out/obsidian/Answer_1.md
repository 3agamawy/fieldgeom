---
source_file: "include/fieldgeom/prim/formula.h"
type: "code"
community: "Community 260"
location: "L128"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_260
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
- [[face_21]] - `defines` [EXTRACTED]
- [[gx_2]] - `defines` [EXTRACTED]
- [[gy_2]] - `defines` [EXTRACTED]
- [[gz_2]] - `defines` [EXTRACTED]
- [[hi_10]] - `defines` [EXTRACTED]
- [[lo_11]] - `defines` [EXTRACTED]
- [[primformula.h]] - `contains` [EXTRACTED]
- [[rim_look()]] - `references` [EXTRACTED]
- [[state_6]] - `defines` [EXTRACTED]
- [[step_4]] - `defines` [EXTRACTED]
- [[uint32_t_21]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_260