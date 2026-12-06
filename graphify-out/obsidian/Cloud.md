---
source_file: "tests/prim_support.h"
type: "code"
community: "Product Readiness and Identity"
location: "L176"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Product_Readiness_and_Identity
---

# Cloud

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::test::Cloud` · in [[prim_support.h]] · [tests/prim_support.h:176](vscode://file/C:/Users/3agamawy/fieldgeom/tests/prim_support.h:176)

```cpp
// Points on the surface, and a distance within which every surface point has one of them.
struct Cloud {
  std::vector<Vec3> points;
  double cover = 0.0;
};
```
<!-- context:end -->

## Connections
- [[Vec3]] - `references` [EXTRACTED]
- [[cover_2]] - `defines` [EXTRACTED]
- [[nearest()_1]] - `references` [EXTRACTED]
- [[points_2]] - `defines` [EXTRACTED]
- [[prim_support.h]] - `contains` [EXTRACTED]
- [[sample_surface()]] - `references` [EXTRACTED]
- [[vector_16]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Product_Readiness_and_Identity