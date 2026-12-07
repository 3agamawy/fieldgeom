---
source_file: "src/brep/bricks_build.cpp"
type: "code"
community: "Community 89"
location: "L819"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_89
---

# .feet_of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bricks_build.cpp]] · [src/brep/bricks_build.cpp:819](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/bricks_build.cpp:819)

```cpp
  // A box around the foot points of the cell. X: none is farther than this from q, the foot of the
  // centre.
  Corners feet_of(const SurfaceGeom& g, const Lists& lists, const Vec3& q, double H, double X,
                  const Anchors& anchors) const {
    Corners o;
    const Vec3 l = to_local(g.frame, q);
    const double rho = std::hypot(l.x, l.y);
    if (g.kind == SurfaceKind::Plane) {
      for (int k = 0; k < 8; ++k) {  // the feet of the cell's corners
        const Vec3& p = lists.corners.at[k];
        o.at[k] = p - to_local(g.frame, p).z * g.frame.z;
      }
    } else if (g.kind == SurfaceKind::Cylinder && X < g.r && rho > 0.0) {
      // Along the axis the feet are as far apart as the points. Around it a chord of length X
      // leaves the tangent plane by X^2 / 2r.
      const Vec3 u = rotate(g.frame, Vec3{l.x / rho, l.y / rho, 0.0});
      o.start(q, H * (1.0 + 1e-9) * g.frame.z, X * cross(g.frame.z, u), (0.5 * X * X / g.r) * u);
    } else {
      o.start(q, X);
    }
    o.measure(anchors, 10.0 * (1e-9 * (1.0 + d_.reach) + kSame));
    return o;
  }
```
<!-- context:end -->

## Connections
- [[dot-boundary()]] - `calls` [EXTRACTED]
- [[Anchors]] - `references` [EXTRACTED]
- [[Corners]] - `references` [EXTRACTED]
- [[Encoder]] - `method` [EXTRACTED]
- [[Lists]] - `references` [EXTRACTED]
- [[SurfaceGeom]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[cross()_3]] - `calls` [INFERRED]
- [[rotate()]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_89