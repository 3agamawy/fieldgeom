---
source_file: "tests/brep_support.h"
type: "code"
community: "Community 237"
location: "L313"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_237
---

# surface_point()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brep_support.h]] · [tests/brep_support.h:313](vscode://file/C:/Users/3agamawy/fieldgeom/tests/brep_support.h:313)

```cpp
// A point of a surface from its two parameters, and the normal there, by brep/model.h.
inline FacePoint surface_point(const brep::Surface& s, double u, double v) {
  const Frame3& f = s.frame;
  const double c = std::cos(u);
  const double sn = std::sin(u);
  const Vec3 radial = c * f.x + sn * f.y;
  FacePoint out{};
  switch (s.kind) {
    case brep::SurfaceKind::Plane:
      out.point = f.origin + u * f.x + v * f.y;
      out.normal = f.z;
      break;
    case brep::SurfaceKind::Cylinder:
      out.point = f.origin + s.params[0] * radial + v * f.z;
      out.normal = radial;
      break;
    case brep::SurfaceKind::Cone: {
      const double k = std::tan(s.params[1]);
      out.point = f.origin + (s.params[0] + v * k) * radial + v * f.z;
      out.normal = (radial - k * f.z) / std::sqrt(1 + k * k);
      break;
    }
    case brep::SurfaceKind::Sphere:
      out.point = f.origin + s.params[0] * (std::cos(v) * radial + std::sin(v) * f.z);
      out.normal = std::cos(v) * radial + std::sin(v) * f.z;
      break;
    default:  // torus
      out.point = f.origin + (s.params[0] + s.params[1] * std::cos(v)) * radial +
                  (s.params[1] * std::sin(v)) * f.z;
      out.normal = std::cos(v) * radial + std::sin(v) * f.z;
      break;
  }
  return out;
}
```
<!-- context:end -->

## Connections
- [[FacePoint]] - `references` [EXTRACTED]
- [[Surface_13]] - `references` [EXTRACTED]
- [[TEST()_32]] - `calls` [INFERRED]
- [[TEST()_12]] - `calls` [INFERRED]
- [[brep_support.h]] - `contains` [EXTRACTED]
- [[face_cloud()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_237