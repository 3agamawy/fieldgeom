---
source_file: "tests/kernel_test.cpp"
type: "code"
community: "Diagnostics Test Helpers"
location: "L375"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Diagnostics_Test_Helpers
---

# cone_distance()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[kernel_test.cpp]] · [tests/kernel_test.cpp:375](vscode://file/C:/Users/3agamawy/fieldgeom/tests/kernel_test.cpp:375)

```cpp
// The distance to the half of a cone that widens along its axis: in the half plane through the
// axis it is a ray from the apex, and the nearest point is the foot of the perpendicular or
// the apex.
double cone_distance(const SurfaceGeom& g, const Vec3& p) {
  const Vec3 l = to_local(g.frame, p);
  const double rho = std::sqrt(l.x * l.x + l.y * l.y);
  const double up = l.z + g.r / g.k;
  const double len = std::sqrt(1.0 + g.k * g.k);
  const double along = std::max(0.0, (rho * g.k + up) / len);
  return std::hypot(rho - along * g.k / len, up - along / len);
}
```
<!-- context:end -->

## Connections
- [[SurfaceGeom]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[expect_foot()]] - `calls` [EXTRACTED]
- [[kernel_test.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Diagnostics_Test_Helpers