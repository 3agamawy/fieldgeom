---
source_file: "src/brep/bricks_build.cpp"
type: "code"
community: "Community 28"
location: "L157"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_28
---

# bend()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bricks_build.cpp]] · [src/brep/bricks_build.cpp:157](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/bricks_build.cpp:157)

```cpp
// How fast the normal of a surface may turn within L of a point of it, in radians per mm.
double bend(const SurfaceGeom& g, const Vec3& x, double L) {
  const Vec3 l = to_local(g.frame, x);
  const double least = hypot2(l.x, l.y) - L;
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
- [[hypot2()]] - `calls` [INFERRED]
- [[to_local_1]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_28