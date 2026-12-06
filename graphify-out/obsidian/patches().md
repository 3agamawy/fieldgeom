---
source_file: "tests/prim_support.h"
type: "code"
community: "Product Readiness and Identity"
location: "L132"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Product_Readiness_and_Identity
---

# patches()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[prim_support.h]] · [tests/prim_support.h:132](vscode://file/C:/Users/3agamawy/fieldgeom/tests/prim_support.h:132)

```cpp
inline std::vector<Patch> patches(const Case& c) {
  const Params& k = c.k;
  switch (c.shape) {
    case Shape::Plane:
      return {};
    case Shape::Sphere:
      return {ball(k[0], 0, 0, kPi)};
    case Shape::Box: {
      std::vector<Patch> out;
      const double h[3] = {k[0], k[1], k[2]};
      for (int axis = 0; axis < 3; ++axis) {
        for (double side : {-1.0, 1.0}) {
          double o[3] = {-h[0], -h[1], -h[2]};
          double a[3] = {0, 0, 0};
          double b[3] = {0, 0, 0};
          o[axis] = side * h[axis];
          a[(axis + 1) % 3] = 2 * h[(axis + 1) % 3];
          b[(axis + 2) % 3] = 2 * h[(axis + 2) % 3];
          out.push_back(rect({o[0], o[1], o[2]}, {a[0], a[1], a[2]}, {b[0], b[1], b[2]}));
        }
      }
      return out;
    }
    case Shape::Cylinder:
      return {turned(k[0], -k[1], k[0], k[1]), turned(0, -k[1], k[0], -k[1]),
              turned(0, k[1], k[0], k[1])};
    case Shape::Capsule:
      return {turned(k[0], -k[1], k[0], k[1]), ball(k[0], k[1], 0, kPi / 2),
              ball(k[0], -k[1], kPi / 2, kPi)};
    case Shape::Cone:
      return {turned(k[0], -k[2], k[1], k[2]), turned(0, -k[2], k[0], -k[2]),
              turned(0, k[2], k[1], k[2])};
    case Shape::Torus:
      return {{[=](double u, double v) {
                 const double r = k[0] + k[1] * std::cos(2 * kPi * u);
                 return Vec3{r * std::cos(2 * kPi * v), r * std::sin(2 * kPi * v),
                             k[1] * std::sin(2 * kPi * u)};
               },
               2 * kPi * k[1], 2 * kPi * (k[0] + k[1])}};
  }
  return {};
}
```
<!-- context:end -->

## Connections
- [[Case]] - `references` [EXTRACTED]
- [[Patch]] - `references` [EXTRACTED]
- [[ball()]] - `calls` [EXTRACTED]
- [[prim_support.h]] - `contains` [EXTRACTED]
- [[rect()]] - `calls` [EXTRACTED]
- [[sample_surface()]] - `calls` [EXTRACTED]
- [[surface_cloud()]] - `calls` [INFERRED]
- [[turned()]] - `calls` [EXTRACTED]
- [[vector_16]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Product_Readiness_and_Identity