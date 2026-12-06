---
source_file: "tests/brep_support.h"
type: "code"
community: "Exchange-File Records"
location: "L170"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Exchange-File_Records
---

# chart()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brep_support.h]] · [tests/brep_support.h:170](vscode://file/C:/Users/3agamawy/fieldgeom/tests/brep_support.h:170)

```cpp
// A flat map of the face's surface in which the face is a bounded region: the plane's own
// coordinates, a cone seen along its axis, and a cylinder opened into a ring (the height becomes
// the distance from the middle, in a way that keeps small shapes in proportion). Sphere and torus
// have no such map.
inline bool chart(const brep::Surface& s, Vec3 p, double& u, double& v) {
  const Vec3 l = to_local(s.frame, p);
  switch (s.kind) {
    case brep::SurfaceKind::Plane:
      u = l.x;
      v = l.y;
      return true;
    case brep::SurfaceKind::Cone:
      u = l.x;
      v = l.y;
      return true;
    case brep::SurfaceKind::Cylinder: {
      const double rho = std::hypot(l.x, l.y);
      const double ring = std::exp(l.z / s.params[0]);
      u = ring * l.x / rho;
      v = ring * l.y / rho;
      return true;
    }
    default:
      return false;
  }
}
```
<!-- context:end -->

## Connections
- [[Surface_7]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[brep_support.h]] - `contains` [EXTRACTED]
- [[winding()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Exchange-File_Records