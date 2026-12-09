---
source_file: "src/brep/bricks_build.cpp"
type: "code"
community: "Community 320"
location: "L156"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_320
---

# bend()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bricks_build.cpp]] · [src/brep/bricks_build.cpp:156](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/bricks_build.cpp:156)

```cpp
// How fast the normal of a surface may turn within L of a point of it, in radians per mm.
double bend(const SurfaceGeom& g, const Vec3& x, double L) {
  const Vec3 l = to_local(g.frame, x);
  const double least = std::hypot(l.x, l.y) - L;
  switch (g.kind) {
    case SurfaceKind::Plane:
      return 0.0;
    case SurfaceKind::Cone:
      return least > 0.0 ? 1.0 / least : kInf;
    case SurfaceKind::Torus:
      return least > 0.0 ? std::max(1.0 / g.r, 1.0 / least) : kInf;
    default:
      return 1.0 / g.r;
  }
}
```
<!-- context:end -->

## Connections
- [[SurfaceGeom]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[bricks_build.cpp]] - `contains` [EXTRACTED]
- [[chain_of()]] - `calls` [EXTRACTED]
- [[to_local_1]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_320