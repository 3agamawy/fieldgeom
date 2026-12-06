---
source_file: "src/prim/primitive.cpp"
type: "code"
community: "Fixture Solid Builders"
location: "L258"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Solid_Builders
---

# check()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[primitive.cpp]] · [src/prim/primitive.cpp:258](vscode://file/C:/Users/3agamawy/fieldgeom/src/prim/primitive.cpp:258)

```cpp
std::string check(Shape s, const Params& k) {
  switch (s) {
    case Shape::Plane: {
      const double longest = std::max({std::fabs(k[0]), std::fabs(k[1]), std::fabs(k[2])});
      if (!std::isfinite(k[0] + k[1] + k[2] + k[3])) {
        return "plane: the normal and the offset must be finite numbers";
      }
      if (!(longest >= 1e-100 && longest <= 1e100)) {
        return "plane: the normal must not be the zero vector, but it is (" + number(k[0]) + ", " +
               number(k[1]) + ", " + number(k[2]) + ")";
      }
      return {};
    }
    case Shape::Sphere:
      return size_error("sphere", "radius", k[0], false);
    case Shape::Box:
      return first_error({size_error("box", "size along x", k[0], false),
                          size_error("box", "size along y", k[1], false),
                          size_error("box", "size along z", k[2], false)});
    case Shape::Cylinder:
      return first_error({size_error("cylinder", "radius", k[0], false),
                          size_error("cylinder", "height", k[1], false)});
    case Shape::Capsule:
      return first_error({size_error("capsule", "radius", k[0], false),
                          size_error("capsule", "length", k[1], true)});
    case Shape::Cone: {
      std::string e = first_error({size_error("cone", "bottom radius", k[0], true),
                                   size_error("cone", "top radius", k[1], true),
                                   size_error("cone", "height", k[2], false)});
      if (e.empty() && k[0] == 0.0 && k[1] == 0.0) {
        e = "cone: the two radii must not both be 0";
      }
      return e;
    }
    case Shape::Torus: {
      std::string e = first_error({size_error("torus", "ring radius", k[0], false),
                                   size_error("torus", "tube radius", k[1], false)});
      if (e.empty() && !(k[1] < k[0])) {
        e = "torus: the tube radius must be smaller than the ring radius, but they are " +
            number(k[1]) + " and " + number(k[0]);
      }
      return e;
    }
  }
  return "unknown shape";
}
```
<!-- context:end -->

## Connections
- [[Params_2]] - `references` [EXTRACTED]
- [[Shape_9]] - `references` [EXTRACTED]
- [[TEST()_9]] - `calls` [INFERRED]
- [[first_error()]] - `calls` [EXTRACTED]
- [[number()_1]] - `calls` [EXTRACTED]
- [[primitive.cpp]] - `contains` [EXTRACTED]
- [[size_error()]] - `calls` [EXTRACTED]
- [[string_27]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Solid_Builders