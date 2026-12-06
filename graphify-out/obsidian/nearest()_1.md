---
source_file: "tests/prim_support.h"
type: "code"
community: "Product Readiness and Identity"
location: "L192"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Product_Readiness_and_Identity
---

# nearest()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[prim_support.h]] · [tests/prim_support.h:192](vscode://file/C:/Users/3agamawy/fieldgeom/tests/prim_support.h:192)

```cpp
inline double nearest(const Cloud& cloud, Vec3 p) {
  double best = std::numeric_limits<double>::infinity();
  for (const Vec3& q : cloud.points) {
    best = std::min(best, fg::dot(p - q, p - q));
  }
  return std::sqrt(best);
}
```
<!-- context:end -->

## Connections
- [[Cloud]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[prim_support.h]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Product_Readiness_and_Identity