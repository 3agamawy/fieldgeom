---
source_file: "src/prim/primitive.cpp"
type: "code"
community: "Fixture Solid Builders"
location: "L172"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Solid_Builders
---

# foot()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[primitive.cpp]] · [src/prim/primitive.cpp:172](vscode://file/C:/Users/3agamawy/fieldgeom/src/prim/primitive.cpp:172)

```cpp
Foot foot(Shape s, const Params& k, const IVec3& p) {
  switch (s) {
    case Shape::Plane:
      return plane_foot(k, p);
    case Shape::Sphere:
      return sphere_foot(k, p);
    case Shape::Box:
      return box_foot(k, p);
    case Shape::Cylinder:
      return cylinder_foot(k, p);
    case Shape::Capsule:
      return capsule_foot(k, p);
    case Shape::Cone:
      return cone_foot(k, p);
    case Shape::Torus:
      return torus_foot(k, p);
  }
  return {};
}
```
<!-- context:end -->

## Connections
- [[Foot_1]] - `references` [EXTRACTED]
- [[IVec3]] - `references` [EXTRACTED]
- [[Params_2]] - `references` [EXTRACTED]
- [[Shape_9]] - `references` [EXTRACTED]
- [[box_foot()]] - `calls` [EXTRACTED]
- [[capsule_foot()]] - `calls` [EXTRACTED]
- [[cone_foot()]] - `calls` [EXTRACTED]
- [[cylinder_foot()]] - `calls` [EXTRACTED]
- [[eval()]] - `calls` [EXTRACTED]
- [[plane_foot()]] - `calls` [EXTRACTED]
- [[primitive.cpp]] - `contains` [EXTRACTED]
- [[sphere_foot()]] - `calls` [EXTRACTED]
- [[torus_foot()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Solid_Builders