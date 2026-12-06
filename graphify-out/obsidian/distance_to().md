---
source_file: "src/brep/check.cpp"
type: "code"
community: "Expected Shell Data"
location: "L282"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Expected_Shell_Data
---

# distance_to()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[check.cpp]] · [src/brep/check.cpp:282](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/check.cpp:282)

```cpp
double distance_to(const Surface& s, Vec3 p) noexcept {
  const Vec3 d = p - s.frame.origin;
  const double h = dot(d, s.frame.z);
  switch (s.kind) {
    case SurfaceKind::Plane:
      return std::fabs(h);
    case SurfaceKind::Sphere:
      return std::fabs(norm(d) - s.params[0]);
    case SurfaceKind::Cylinder:
      return std::fabs(norm(d - h * s.frame.z) - s.params[0]);
    case SurfaceKind::Cone: {
      // In the half plane (distance from the axis, height) the cone is two straight lines.
      const double rho = norm(d - h * s.frame.z);
      const double ca = std::cos(s.params[1]);
      const double sa = std::sin(s.params[1]);
      const double d1 = std::fabs((rho - s.params[0]) * ca - h * sa);
      const double d2 = std::fabs((rho + s.params[0]) * ca + h * sa);
      return std::min(d1, d2);
    }
    case SurfaceKind::Torus: {
      const double rho = norm(d - h * s.frame.z) - s.params[0];
      return std::fabs(std::sqrt(rho * rho + h * h) - s.params[1]);
    }
    default:
      return 0.0;
  }
}
```
<!-- context:end -->

## Connections
- [[Surface]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[check()_1]] - `calls` [EXTRACTED]
- [[check.cpp]] - `contains` [EXTRACTED]
- [[dot()_2]] - `calls` [INFERRED]
- [[expect_foot()]] - `calls` [INFERRED]
- [[norm()_1]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Expected_Shell_Data