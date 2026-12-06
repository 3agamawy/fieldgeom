---
source_file: "tests/prim_support.h"
type: "code"
community: "Product Readiness and Identity"
location: "L180"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Product_Readiness_and_Identity
---

# sample_surface()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[prim_support.h]] · [tests/prim_support.h:180](vscode://file/C:/Users/3agamawy/fieldgeom/tests/prim_support.h:180)

```cpp
inline Cloud sample_surface(const Case& c, int n) {
  Cloud cloud;
  for (const Patch& patch : patches(c)) {
    for (int i = 0; i <= n; ++i) {
      for (int j = 0; j <= n; ++j) {
        cloud.points.push_back(patch.at(i / static_cast<double>(n), j / static_cast<double>(n)));
      }
    }
    cloud.cover = std::max(cloud.cover, 0.5 * std::hypot(patch.lu / n, patch.lv / n));
  }
  return cloud;
}
```
<!-- context:end -->

## Connections
- [[Case]] - `references` [EXTRACTED]
- [[Cloud]] - `references` [EXTRACTED]
- [[TEST()_4]] - `calls` [INFERRED]
- [[at_1]] - `calls` [EXTRACTED]
- [[patches()]] - `calls` [EXTRACTED]
- [[prim_support.h]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Product_Readiness_and_Identity