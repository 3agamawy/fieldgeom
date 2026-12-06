---
source_file: "src/prim/primitive.cpp"
type: "code"
community: "Fixture Solid Builders"
location: "L321"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Solid_Builders
---

# face_name()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[primitive.cpp]] · [src/prim/primitive.cpp:321](vscode://file/C:/Users/3agamawy/fieldgeom/src/prim/primitive.cpp:321)

```cpp
std::string_view face_name(Shape s, std::uint32_t face) {
  static constexpr std::string_view kBox[6] = {"x-", "x+", "y-", "y+", "z-", "z+"};
  static constexpr std::string_view kRound[3] = {"side", "bottom", "top"};
  if (face >= static_cast<std::uint32_t>(face_count(s))) {
    return "?";
  }
  switch (s) {
    case Shape::Box:
      return kBox[face];
    case Shape::Cylinder:
    case Shape::Capsule:
    case Shape::Cone:
      return kRound[face];
    case Shape::Plane:
    case Shape::Sphere:
    case Shape::Torus:
      return "surface";
  }
  return "?";
}
```
<!-- context:end -->

## Connections
- [[Shape_9]] - `references` [EXTRACTED]
- [[face_count()]] - `calls` [EXTRACTED]
- [[primitive.cpp]] - `contains` [EXTRACTED]
- [[string_view_19]] - `references` [EXTRACTED]
- [[uint32_t_19]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Solid_Builders