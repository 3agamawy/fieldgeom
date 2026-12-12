---
source_file: "src/boundary/curves.cpp"
type: "code"
community: "Community 20"
location: "L499"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_20
---

# value()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[curves.cpp]] · [src/boundary/curves.cpp:499](vscode://file/C:/Users/3agamawy/fieldgeom/src/boundary/curves.cpp:499)

```cpp
double value(const Carrier& c, const Vec3& p) {
  const Vec3 l = to_local(c.f, p);
  switch (c.kind) {
    case SurfaceKind::Plane:
      return l.z;
    case SurfaceKind::Cylinder:
      return ring(l) - c.r;
    case SurfaceKind::Cone:
      return (ring(l) - c.r - c.k * l.z) / std::sqrt(1.0 + c.k * c.k);
    case SurfaceKind::Sphere:
      return norm(l) - c.r;
    default: {
      const double w = ring(l) - c.big;
      return std::sqrt(w * w + l.z * l.z) - c.r;
    }
  }
}
```
<!-- context:end -->

## Connections
- [[dot-faces()]] - `calls` [INFERRED]
- [[dot-hold_against_the_formula()]] - `calls` [INFERRED]
- [[dot-in_piece()]] - `calls` [INFERRED]
- [[dot-keep()_2]] - `calls` [INFERRED]
- [[dot-on_face()]] - `calls` [INFERRED]
- [[dot-stretch()]] - `calls` [INFERRED]
- [[Carrier]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[common_point()]] - `calls` [EXTRACTED]
- [[crossings()]] - `calls` [EXTRACTED]
- [[curves.cpp]] - `contains` [EXTRACTED]
- [[fit()]] - `calls` [EXTRACTED]
- [[meet()]] - `calls` [EXTRACTED]
- [[norm()_2]] - `calls` [INFERRED]
- [[ring()]] - `calls` [EXTRACTED]
- [[settle()_1]] - `calls` [EXTRACTED]
- [[to_local_1]] - `calls` [INFERRED]
- [[touching_point()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_20