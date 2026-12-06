---
source_file: "src/prim/primitive.cpp"
type: "code"
community: "Fixture Generator Geometry"
location: "L367"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Fixture_Generator_Geometry
---

# range()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[primitive.cpp]] · [src/prim/primitive.cpp:367](vscode://file/C:/Users/3agamawy/fieldgeom/src/prim/primitive.cpp:367)

```cpp
Interval range(Shape s, const Params& k, const IVec3& b) {
  switch (s) {
    case Shape::Plane:
      return plane_value<Interval>(k[0], k[1], k[2], k[3], b.x, b.y, b.z);
    case Shape::Sphere:
      return sphere_value<Interval>(k[0], b.x, b.y, b.z);
    case Shape::Box:
      return box_value<Interval>(k[0], k[1], k[2], b.x, b.y, b.z);
    case Shape::Cylinder:
      return cylinder_value<Interval>(k[0], k[1], b.x, b.y, b.z);
    case Shape::Capsule:
      return capsule_value<Interval>(k[0], k[1], b.x, b.y, b.z);
    case Shape::Cone:
      return cone_value<Interval>(k[0], k[1], k[2], b.x, b.y, b.z);
    case Shape::Torus:
      return torus_value<Interval>(k[0], k[1], b.x, b.y, b.z);
  }
  return Interval::invalid();
}
```
<!-- context:end -->

## Connections
- [[dot-invalid()]] - `calls` [EXTRACTED]
- [[IVec3]] - `references` [EXTRACTED]
- [[Interval]] - `references` [EXTRACTED]
- [[Params_2]] - `references` [EXTRACTED]
- [[Shape_5]] - `references` [EXTRACTED]
- [[box_value()]] - `calls` [INFERRED]
- [[capsule_value()]] - `calls` [INFERRED]
- [[cone_value()]] - `calls` [INFERRED]
- [[cylinder_value()]] - `calls` [INFERRED]
- [[plane_value()]] - `calls` [INFERRED]
- [[primitive.cpp]] - `contains` [EXTRACTED]
- [[sphere_value()]] - `calls` [INFERRED]
- [[torus_value()]] - `calls` [INFERRED]

#graphify/code #graphify/INFERRED #community/Fixture_Generator_Geometry