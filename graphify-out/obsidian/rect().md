---
source_file: "tests/prim_support.h"
type: "code"
community: "Product Readiness and Identity"
location: "L112"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Product_Readiness_and_Identity
---

# rect()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[prim_support.h]] · [tests/prim_support.h:112](vscode://file/C:/Users/3agamawy/fieldgeom/tests/prim_support.h:112)

```cpp
inline Patch rect(Vec3 corner, Vec3 a, Vec3 b) {
  return {[=](double u, double v) { return corner + u * a + v * b; }, fg::norm(a), fg::norm(b)};
}
```
<!-- context:end -->

## Connections
- [[Patch]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[patches()]] - `calls` [EXTRACTED]
- [[prim_support.h]] - `contains` [EXTRACTED]
- [[surface_cloud()]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Product_Readiness_and_Identity