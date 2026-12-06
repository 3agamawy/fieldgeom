---
source_file: "src/brep/kernel.cpp"
type: "code"
community: "Product Readiness and Identity"
location: "L306"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Product_Readiness_and_Identity
---

# nearest_on()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[kernel.cpp]] · [src/brep/kernel.cpp:306](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/kernel.cpp:306)

```cpp
Nearest nearest_on(const Stretch& st, const Vec3& p) {
  switch (st.kind) {
    case CurveKind::Line:
      return nearest_on_line(st, IVec3(p));
    case CurveKind::Circle:
      return nearest_on_circle(st, IVec3(p));
    default:
      return nearest_on_ellipse(st, IVec3(p));
  }
}
```
<!-- context:end -->

## Connections
- [[Nearest_3]] - `references` [EXTRACTED]
- [[Stretch]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[by_rays()]] - `calls` [INFERRED]
- [[expect_nearest()]] - `calls` [INFERRED]
- [[kernel.cpp]] - `contains` [EXTRACTED]
- [[near_of()]] - `calls` [INFERRED]
- [[nearest_on_circle()]] - `calls` [EXTRACTED]
- [[nearest_on_ellipse()]] - `calls` [EXTRACTED]
- [[nearest_on_line()]] - `calls` [EXTRACTED]
- [[prepare_sphere()]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Product_Readiness_and_Identity