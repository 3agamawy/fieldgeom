---
source_file: "src/prim/primitive.cpp"
type: "code"
community: "Fixture Solid Builders"
location: "L221"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Solid_Builders
---

# name()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[primitive.cpp]] · [src/prim/primitive.cpp:221](vscode://file/C:/Users/3agamawy/fieldgeom/src/prim/primitive.cpp:221)

```cpp
std::string_view name(Shape s) {
  switch (s) {
    case Shape::Plane:
      return "plane";
    case Shape::Sphere:
      return "sphere";
    case Shape::Box:
      return "box";
    case Shape::Cylinder:
      return "cylinder";
    case Shape::Capsule:
      return "capsule";
    case Shape::Cone:
      return "cone";
    case Shape::Torus:
      return "torus";
  }
  return "?";
}
```
<!-- context:end -->

## Connections
- [[Shape_9]] - `references` [EXTRACTED]
- [[primitive.cpp]] - `contains` [EXTRACTED]
- [[string_view_19]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Solid_Builders