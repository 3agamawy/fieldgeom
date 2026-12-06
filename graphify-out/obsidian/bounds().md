---
source_file: "src/prim/primitive.cpp"
type: "code"
community: "Fixture Solid Builders"
location: "L342"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Solid_Builders
---

# bounds()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[primitive.cpp]] · [src/prim/primitive.cpp:342](vscode://file/C:/Users/3agamawy/fieldgeom/src/prim/primitive.cpp:342)

```cpp
Box3 bounds(Shape s, const Params& k) {
  const auto centred = [](double x, double y, double z) { return Box3{{-x, -y, -z}, {x, y, z}}; };
  switch (s) {
    case Shape::Plane:
      return Box3::everything();
    case Shape::Sphere:
      return centred(k[0], k[0], k[0]);
    case Shape::Box:
      return centred(k[0], k[1], k[2]);
    case Shape::Cylinder:
      return centred(k[0], k[0], k[1]);
    case Shape::Capsule:
      return centred(k[0], k[0], detail::up(k[1] + k[0]));
    case Shape::Cone: {
      const double r = std::max(k[0], k[1]);
      return centred(r, r, k[2]);
    }
    case Shape::Torus: {
      const double r = detail::up(k[0] + k[1]);
      return centred(r, r, k[1]);
    }
  }
  return Box3::everything();
}
```
<!-- context:end -->

## Connections
- [[dot-everything()]] - `calls` [EXTRACTED]
- [[Box3]] - `references` [EXTRACTED]
- [[Params_2]] - `references` [EXTRACTED]
- [[Shape_9]] - `references` [EXTRACTED]
- [[primitive.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Solid_Builders