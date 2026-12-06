---
source_file: "tests/prim_support.h"
type: "code"
community: "Product Readiness and Identity"
location: "L70"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Product_Readiness_and_Identity
---

# query_points()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[prim_support.h]] · [tests/prim_support.h:70](vscode://file/C:/Users/3agamawy/fieldgeom/tests/prim_support.h:70)

```cpp
// Query points all around a shape, and others a hair's breadth from its surface.
inline std::vector<Vec3> query_points(const Case& c, std::mt19937_64& rng, int count) {
  std::vector<Vec3> points;
  for (int i = 0; i < count; ++i) {
    const Vec3 p = random_point(rng, 1.5 * c.size);
    points.push_back(p);
    if (i % 4 == 0) {
      points.push_back(at(c, p).closest.mid() + random_point(rng, 1e-6));
    }
  }
  return points;
}
```
<!-- context:end -->

## Connections
- [[Case]] - `references` [EXTRACTED]
- [[TEST()_4]] - `calls` [INFERRED]
- [[Vec3]] - `references` [EXTRACTED]
- [[at_1]] - `calls` [EXTRACTED]
- [[mt19937_64_3]] - `references` [EXTRACTED]
- [[prim_support.h]] - `contains` [EXTRACTED]
- [[random_point()]] - `calls` [EXTRACTED]
- [[vector_16]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Product_Readiness_and_Identity