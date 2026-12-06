---
source_file: "tests/kernel_test.cpp"
type: "code"
community: "Diagnostics Test Helpers"
location: "L355"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Diagnostics_Test_Helpers
---

# implicit()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[kernel_test.cpp]] · [tests/kernel_test.cpp:355](vscode://file/C:/Users/3agamawy/fieldgeom/tests/kernel_test.cpp:355)

```cpp
// An implicit function of the surface: zero on it, positive on the side the normal points to.
double implicit(const SurfaceGeom& g, const Vec3& p) {
  const Vec3 l = to_local(g.frame, p);
  const double rho = std::sqrt(l.x * l.x + l.y * l.y);
  switch (g.kind) {
    case SurfaceKind::Plane:
      return l.z;
    case SurfaceKind::Sphere:
      return norm(l) - g.r;
    case SurfaceKind::Cylinder:
      return rho - g.r;
    case SurfaceKind::Cone:
      return rho - std::max(g.r + g.k * l.z, 0.0);
    default:
      return std::sqrt((rho - g.big) * (rho - g.big) + l.z * l.z) - g.r;
  }
}
```
<!-- context:end -->

## Connections
- [[SurfaceGeom]] - `references` [EXTRACTED]
- [[TEST()_12]] - `calls` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[expect_foot()]] - `calls` [EXTRACTED]
- [[kernel_test.cpp]] - `contains` [EXTRACTED]
- [[norm()]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Diagnostics_Test_Helpers