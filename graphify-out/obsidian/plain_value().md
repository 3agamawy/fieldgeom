---
source_file: "tests/scene_support.h"
type: "code"
community: "View Page Builder"
location: "L24"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/View_Page_Builder
---

# plain_value()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[scene_support.h]] · [tests/scene_support.h:24](vscode://file/C:/Users/3agamawy/fieldgeom/tests/scene_support.h:24)

```cpp
// The plain double kernel of one primitive.
inline double plain_value(Shape s, const Params& k, Vec3 p) {
  switch (s) {
    case Shape::Plane:
      return prim::plane_value<double>(k[0], k[1], k[2], k[3], p.x, p.y, p.z);
    case Shape::Sphere:
      return prim::sphere_value<double>(k[0], p.x, p.y, p.z);
    case Shape::Box:
      return prim::box_value<double>(k[0], k[1], k[2], p.x, p.y, p.z);
    case Shape::Cylinder:
      return prim::cylinder_value<double>(k[0], k[1], p.x, p.y, p.z);
    case Shape::Capsule:
      return prim::capsule_value<double>(k[0], k[1], p.x, p.y, p.z);
    case Shape::Cone:
      return prim::cone_value<double>(k[0], k[1], k[2], p.x, p.y, p.z);
    case Shape::Torus:
      return prim::torus_value<double>(k[0], k[1], p.x, p.y, p.z);
  }
  return 0.0;
}
```
<!-- context:end -->

## Connections
- [[Params_1]] - `references` [EXTRACTED]
- [[Shape_8]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[plain_field()]] - `calls` [EXTRACTED]
- [[scene_support.h]] - `contains` [EXTRACTED]
- [[surface_cloud()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/View_Page_Builder