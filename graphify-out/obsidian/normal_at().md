---
source_file: "src/brep/kernel.cpp"
type: "code"
community: "Brief, Phases and Plan"
location: "L422"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Brief_Phases_and_Plan
---

# normal_at()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[kernel.cpp]] · [src/brep/kernel.cpp:422](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/kernel.cpp:422)

```cpp
bool normal_at(const SurfaceGeom& g, const IVec3& point, IVec3& normal) {
  const IVec3 l = local(g.frame, point);
  IVec3 u;
  IVec3 n;
  switch (g.kind) {
    case SurfaceKind::Plane:
      n = IVec3(Vec3{0.0, 0.0, 1.0});
      break;
    case SurfaceKind::Sphere:
      if (!direction(l, n)) {
        return false;
      }
      break;
    case SurfaceKind::Cylinder:
      if (!direction(IVec3(l.x, l.y, Interval(0.0)), n)) {
        return false;
      }
      break;
    case SurfaceKind::Cone: {
      if (!direction(IVec3(l.x, l.y, Interval(0.0)), u)) {
        return false;
      }
      const Interval k(g.k);
      const Interval c1 = Interval(1.0) / sqrt(Interval(1.0) + sqr(k));
      n = {c1 * u.x, c1 * u.y, -(k * c1)};
      break;
    }
    case SurfaceKind::Torus: {
      IVec3 w;
      const Interval m1 = sqrt(sqr(l.x) + sqr(l.y)) - Interval(g.big);
      if (!direction(IVec3(l.x, l.y, Interval(0.0)), u) ||
          !direction(IVec3(m1, l.z, Interval(0.0)), w)) {
        return false;
      }
      n = {w.x * u.x, w.x * u.y, w.y};
      break;
    }
    default:
      return false;
  }
  normal = turned(g.frame, n);
  return true;
}
```
<!-- context:end -->

## Connections
- [[dot-corners()]] - `calls` [INFERRED]
- [[dot-edge_entries()]] - `calls` [INFERRED]
- [[FaceSeteval()]] - `calls` [INFERRED]
- [[IVec3]] - `references` [EXTRACTED]
- [[SurfaceGeom]] - `references` [EXTRACTED]
- [[TEST()_11]] - `calls` [INFERRED]
- [[direction()]] - `calls` [INFERRED]
- [[edge_sign()]] - `calls` [INFERRED]
- [[kernel.cpp]] - `contains` [EXTRACTED]
- [[left_of()]] - `calls` [INFERRED]
- [[local()]] - `calls` [EXTRACTED]
- [[side_by_nearest()]] - `calls` [INFERRED]
- [[sqr()]] - `calls` [INFERRED]
- [[sqrt()]] - `calls` [INFERRED]
- [[turned()]] - `calls` [EXTRACTED]

#graphify/code #graphify/INFERRED #community/Brief_Phases_and_Plan