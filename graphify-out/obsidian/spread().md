---
source_file: "src/brep/bricks_build.cpp"
type: "code"
community: "Community 120"
location: "L413"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_120
---

# spread()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bricks_build.cpp]] · [src/brep/bricks_build.cpp:413](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/bricks_build.cpp:413)

```cpp
// How far the foot points of a ball of radius H about c may lie from the foot of c.
double spread(const SurfaceGeom& g, const Vec3& c, double H) {
  if (g.kind == SurfaceKind::Plane) {
    return H;
  }
  const Vec3 l = to_local(g.frame, c);
  const double rho = g.kind == SurfaceKind::Sphere ? norm(l) : std::hypot(l.x, l.y);
  const double least = rho - H;
  if (!(least > 1e-9 * (1.0 + g.r + g.big))) {
    return kInf;
  }
  switch (g.kind) {
    case SurfaceKind::Cone: {
      const double c1 = 1.0 / std::sqrt(1.0 + g.k * g.k);
      const double across = std::fabs(rho - g.r - g.k * l.z) * c1;
      return H * (1.0 + (rho + across + 2.0 * H) / least);
    }
    case SurfaceKind::Torus: {
      const double t = std::hypot(rho - g.big, l.z) - H;
      return t > 1e-9 * g.r ? H * (g.r / t + (g.big + g.r) / least) : kInf;
    }
    default:
      return H * std::max(1.0, g.r / least);
  }
}
```
<!-- context:end -->

## Connections
- [[dot-boundary()]] - `calls` [EXTRACTED]
- [[dot-narrow()]] - `calls` [EXTRACTED]
- [[SurfaceGeom]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[bricks_build.cpp]] - `contains` [EXTRACTED]
- [[norm()_3]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_120