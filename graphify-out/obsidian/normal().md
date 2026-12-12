---
source_file: "src/boundary/curves.cpp"
type: "code"
community: "Community 20"
location: "L517"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_20
---

# normal()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[curves.cpp]] · [src/boundary/curves.cpp:517](vscode://file/C:/Users/3agamawy/fieldgeom/src/boundary/curves.cpp:517)

```cpp
Vec3 normal(const Carrier& c, const Vec3& p) {
  const Vec3 l = to_local(c.f, p);
  const double ro = ring(l);
  const Vec3 side = ro > 0.0 ? (l.x / ro) * c.f.x + (l.y / ro) * c.f.y : c.f.x;
  switch (c.kind) {
    case SurfaceKind::Plane:
      return c.f.z;
    case SurfaceKind::Cylinder:
      return side;
    case SurfaceKind::Cone:
      return unit(side - c.k * c.f.z);
    case SurfaceKind::Sphere:
      return norm(l) > 0.0 ? unit(p - c.f.origin) : c.f.z;
    default: {
      const Vec3 n = (ro - c.big) * side + l.z * c.f.z;
      return norm(n) > 0.0 ? unit(n) : c.f.z;
    }
  }
}
```
<!-- context:end -->

## Connections
- [[dot-faces()]] - `calls` [INFERRED]
- [[dot-hold_against_the_formula()]] - `calls` [INFERRED]
- [[dot-join()_2]] - `calls` [INFERRED]
- [[dot-stretch()]] - `calls` [INFERRED]
- [[Carrier]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[common_point()]] - `calls` [EXTRACTED]
- [[crossings()]] - `calls` [EXTRACTED]
- [[curves.cpp]] - `contains` [EXTRACTED]
- [[follow()]] - `calls` [EXTRACTED]
- [[norm()_2]] - `calls` [INFERRED]
- [[ring()]] - `calls` [EXTRACTED]
- [[settle()_1]] - `calls` [EXTRACTED]
- [[to_local_1]] - `calls` [INFERRED]
- [[touching_point()]] - `calls` [EXTRACTED]
- [[unit()_3]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_20