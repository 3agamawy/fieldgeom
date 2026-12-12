---
source_file: "src/brep/curvature.cpp"
type: "code"
community: "Community 56"
location: "L56"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_56
---

# curvature()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brepcurvature.cpp]] · [src/brep/curvature.cpp:56](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/curvature.cpp:56)

```cpp
SurfaceCurvature curvature(const SurfaceGeom& g, const Vec3& p, const Vec3& out) {
  const Vec3 d = p - g.frame.origin;
  const Vec3& z = g.frame.z;
  switch (g.kind) {
    case SurfaceKind::Plane:
      return finish(0.0, g.frame.x, 0.0, g.frame.y, z, out, true);
    case SurfaceKind::Sphere: {
      const double far = norm(d);
      if (!(far > 0.0) || !(g.r > 0.0)) return none("the point is the middle of the sphere");
      const Vec3 n = d / far;
      Vec3 a;
      Vec3 b;
      basis(n, a, b);
      return finish(1.0 / g.r, a, 1.0 / g.r, b, n, out, true);
    }
    case SurfaceKind::Cylinder: {
      const Vec3 across = d - dot(d, z) * z;
      const double rho = norm(across);
      if (!(rho > 0.0) || !(g.r > 0.0)) return none("the point is on the axis of the cylinder");
      const Vec3 n = across / rho;
      return finish(1.0 / g.r, cross(z, n), 0.0, z, n, out, true);
    }
    case SurfaceKind::Cone: {
      const double height = dot(d, z);
      const Vec3 across = d - height * z;
      const double rho = norm(across);
      if (!(rho > 0.0)) return none("the point is on the axis of the cone");
      const Vec3 e = across / rho;
      // The foot of p on the cone. With c and s the cosine and sine of the half angle, the
      // surface point at height v is (r + k v) e + v z, and the normal there is c e - s z.
      const double c = 1.0 / std::sqrt(1.0 + g.k * g.k);
      const double s = g.k * c;
      const double off = c * (rho - (g.r + g.k * height));  // signed distance along the normal
      const double at = height + off * s;                   // the height of the foot
      const double radius = g.r + g.k * at;
      if (!(radius > 0.0)) return none("the point is at the apex of the cone");
      const Vec3 n = c * e - s * z;
      return finish(c / radius, cross(z, e), 0.0, s * e + c * z, n, out, true);
    }
    case SurfaceKind::Torus: {
      const Vec3 across = d - dot(d, z) * z;
      const double rho = norm(across);
      if (!(rho > 0.0)) return none("the point is on the axis of the torus");
      const Vec3 e = across / rho;
      const Vec3 from_ring = d - g.big * e;
      const double far = norm(from_ring);
      if (!(far > 0.0) || !(g.r > 0.0))
        return none("the point is on the middle circle of the torus");
      const Vec3 n = from_ring / far;
      const double cosine = dot(n, e);
      const double around = g.big + g.r * cosine;  // the distance of the foot from the axis
      if (!(around > 0.0)) return none("the torus touches its own axis there");
      const Vec3 turn = cross(z, e);
      return finish(1.0 / g.r, cross(turn, n), cosine / around, turn, n, out, true);
    }
    default:
      return none("the surface has no closed form here");
  }
}
```
<!-- context:end -->

## Connections
- [[dot-surface()_5]] - `calls` [INFERRED]
- [[FaceSet_23]] - `references` [EXTRACTED]
- [[FaceSurface]] - `references` [EXTRACTED]
- [[PatchFace]] - `references` [INFERRED]
- [[PatchSurface]] - `references` [EXTRACTED]
- [[SurfaceCurvature]] - `references` [EXTRACTED]
- [[SurfaceGeom]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[basis()_2]] - `calls` [EXTRACTED]
- [[brepcurvature.cpp]] - `contains` [EXTRACTED]
- [[cross()_3]] - `calls` [INFERRED]
- [[curvature()_1]] - `calls` [EXTRACTED]
- [[dot()_5]] - `calls` [INFERRED]
- [[finish()_1]] - `calls` [EXTRACTED]
- [[none()]] - `calls` [EXTRACTED]
- [[norm()_3]] - `calls` [INFERRED]
- [[surface_of()]] - `calls` [EXTRACTED]
- [[uint32_t_97]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_56