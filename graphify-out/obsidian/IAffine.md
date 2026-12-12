---
source_file: "include/fieldgeom/core/ivec.h"
type: "code"
community: "Community 251"
location: "L107"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_251
---

# IAffine

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::IAffine` · in [[ivec.h]] · [include/fieldgeom/core/ivec.h:107](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/core/ivec.h:107)

```cpp
// The affine map p -> m p + c, known up to the widths of its entries.
struct IAffine {
  Interval m[3][3] = {{1.0, 0.0, 0.0}, {0.0, 1.0, 0.0}, {0.0, 0.0, 1.0}};
  IVec3 c{};

  IVec3 linear(const IVec3& v) const {
    return {m[0][0] * v.x + m[0][1] * v.y + m[0][2] * v.z,
            m[1][0] * v.x + m[1][1] * v.y + m[1][2] * v.z,
            m[2][0] * v.x + m[2][1] * v.y + m[2][2] * v.z};
  }
  IVec3 transposed(const IVec3& v) const {
    return {m[0][0] * v.x + m[1][0] * v.y + m[2][0] * v.z,
            m[0][1] * v.x + m[1][1] * v.y + m[2][1] * v.z,
            m[0][2] * v.x + m[1][2] * v.y + m[2][2] * v.z};
  }
  IVec3 apply(const IVec3& p) const { return linear(p) + c; }
};
```
<!-- context:end -->

## Connections
- [[dot-apply()_1]] - `method` [EXTRACTED]
- [[dot-linear()_2]] - `method` [EXTRACTED]
- [[dot-transform_of()]] - `references` [EXTRACTED]
- [[dot-transposed()_1]] - `method` [EXTRACTED]
- [[Context_1]] - `references` [EXTRACTED]
- [[IVec3]] - `references` [EXTRACTED]
- [[Interval]] - `references` [EXTRACTED]
- [[Link]] - `references` [EXTRACTED]
- [[One_1]] - `references` [EXTRACTED]
- [[Placement]] - `references` [EXTRACTED]
- [[c_6]] - `defines` [EXTRACTED]
- [[inverse_of()]] - `references` [EXTRACTED]
- [[ivec.h]] - `contains` [EXTRACTED]
- [[m_3]] - `defines` [EXTRACTED]
- [[stretch_of()]] - `references` [EXTRACTED]
- [[then()]] - `references` [EXTRACTED]
- [[then_divide()]] - `references` [EXTRACTED]
- [[world_to_frame()]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_251