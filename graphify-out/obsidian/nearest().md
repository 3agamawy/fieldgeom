---
source_file: "tests/scene_support.h"
type: "code"
community: "Product Readiness and Identity"
location: "L197"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Product_Readiness_and_Identity
---

# nearest()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[scene_support.h]] · [tests/scene_support.h:197](vscode://file/C:/Users/3agamawy/fieldgeom/tests/scene_support.h:197)

```cpp
inline double nearest(const SurfaceCloud& cloud, Vec3 p) {
  double best = std::numeric_limits<double>::infinity();
  for (const Vec3& q : cloud.points) {
    best = std::min(best, dot(p - q, p - q));
  }
  return std::sqrt(best);
}
```
<!-- context:end -->

## Connections
- [[SurfaceCloud]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[scene_support.h]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Product_Readiness_and_Identity