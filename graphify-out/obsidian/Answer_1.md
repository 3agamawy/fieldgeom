---
source_file: "include/fieldgeom/prim/formula.h"
type: "code"
community: "Community 260"
location: "L106"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_260
---

# Answer

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::prim::formula::Answer` · in [[primformula.h]] · [include/fieldgeom/prim/formula.h:106](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/prim/formula.h:106)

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
- [[face_19]] - `defines` [EXTRACTED]
- [[gx_2]] - `defines` [EXTRACTED]
- [[gy_2]] - `defines` [EXTRACTED]
- [[gz_2]] - `defines` [EXTRACTED]
- [[hi_7]] - `defines` [EXTRACTED]
- [[lo_8]] - `defines` [EXTRACTED]
- [[primformula.h]] - `contains` [EXTRACTED]
- [[state_6]] - `defines` [EXTRACTED]
- [[step_2]] - `defines` [EXTRACTED]
- [[uint32_t_26]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_260