---
source_file: "include/fieldgeom/core/ivec.h"
type: "code"
community: "Product Readiness and Identity"
location: "L35"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Product_Readiness_and_Identity
---

# hull()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[ivec.h]] · [include/fieldgeom/core/ivec.h:35](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/core/ivec.h:35)

```cpp
constexpr Box3 hull(const Box3& a, const Box3& b) {
  return {{std::min(a.lo.x, b.lo.x), std::min(a.lo.y, b.lo.y), std::min(a.lo.z, b.lo.z)},
          {std::max(a.hi.x, b.hi.x), std::max(a.hi.y, b.hi.y), std::max(a.hi.z, b.hi.z)}};
}
```
<!-- context:end -->

## Connections
- [[Box3]] - `references` [EXTRACTED]
- [[IVec3]] - `references` [EXTRACTED]
- [[box_of()]] - `calls` [INFERRED]
- [[cross_edge()]] - `calls` [INFERRED]
- [[foot()]] - `calls` [INFERRED]
- [[hull()_1]] - `calls` [EXTRACTED]
- [[ivec.h]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Product_Readiness_and_Identity