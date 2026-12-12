---
source_file: "src/brep/curvature.cpp"
type: "code"
community: "Community 56"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_56
---

# brep/curvature.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [src/brep/curvature.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/curvature.cpp) · 212 lines

Recent commits:

- 2026-12-11 · `e7fd5d6b8` · Phase 1.5: three surface paths, scan read-outs, curvature, making checks, round features and their edits

Opening comment:

```cpp
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
```

> [!abstract]- Full source (212 lines)
> ```cpp
> // Sign convention: NEGATIVE inside (union = min). Units: millimetres.
> #include "fieldgeom/brep/curvature.h"
>
> #include <cmath>
> #include <utility>
>
> #include "face_set_data.h"
>
> namespace fg::brep {
> namespace {
>
> SurfaceCurvature none(const char* why) {
>   SurfaceCurvature c;
>   c.why = why;
>   return c;
> }
>
> // Two directions of length 1, square to n and to each other.
> void basis(const Vec3& n, Vec3& a, Vec3& b) {
>   const Vec3 other =
>       std::abs(n.x) <= std::abs(n.y) && std::abs(n.x) <= std::abs(n.z)
>           ? Vec3{1.0, 0.0, 0.0}
>           : (std::abs(n.y) <= std::abs(n.z) ? Vec3{0.0, 1.0, 0.0} : Vec3{0.0, 0.0, 1.0});
>   a = cross(n, other);
>   a = a / norm(a);
>   b = cross(n, a);
> }
>
> // ka along da and kb along db, both for the normal n. Turned to the side of `out` and put in
> // order.
> SurfaceCurvature finish(double ka, const Vec3& da, double kb, const Vec3& db, const Vec3& n,
>                         const Vec3& out, bool closed) {
>   SurfaceCurvature c;
>   c.found = true;
>   c.closed_form = closed;
>   const double side = dot(n, out) < 0.0 ? -1.0 : 1.0;
>   ka *= side;
>   kb *= side;
>   c.normal = side * n;
>   if (ka >= kb) {
>     c.k1 = ka;
>     c.d1 = da;
>     c.k2 = kb;
>     c.d2 = db;
>   } else {
>     c.k1 = kb;
>     c.d1 = db;
>     c.k2 = ka;
>     c.d2 = da;
>   }
>   return c;
> }
>
> }  // namespace
>
> SurfaceCurvature curvature(const SurfaceGeom& g, const Vec3& p, const Vec3& out) {
>   const Vec3 d = p - g.frame.origin;
>   const Vec3& z = g.frame.z;
>   switch (g.kind) {
>     case SurfaceKind::Plane:
>       return finish(0.0, g.frame.x, 0.0, g.frame.y, z, out, true);
>     case SurfaceKind::Sphere: {
>       const double far = norm(d);
>       if (!(far > 0.0) || !(g.r > 0.0)) return none("the point is the middle of the sphere");
>       const Vec3 n = d / far;
>       Vec3 a;
>       Vec3 b;
>       basis(n, a, b);
>       return finish(1.0 / g.r, a, 1.0 / g.r, b, n, out, true);
>     }
>     case SurfaceKind::Cylinder: {
>       const Vec3 across = d - dot(d, z) * z;
>       const double rho = norm(across);
>       if (!(rho > 0.0) || !(g.r > 0.0)) return none("the point is on the axis of the cylinder");
>       const Vec3 n = across / rho;
>       return finish(1.0 / g.r, cross(z, n), 0.0, z, n, out, true);
>     }
>     case SurfaceKind::Cone: {
>       const double height = dot(d, z);
>       const Vec3 across = d - height * z;
>       const double rho = norm(across);
>       if (!(rho > 0.0)) return none("the point is on the axis of the cone");
>       const Vec3 e = across / rho;
>       // The foot of p on the cone. With c and s the cosine and sine of the half angle, the
>       // surface point at height v is (r + k v) e + v z, and the normal there is c e - s z.
>       const double c = 1.0 / std::sqrt(1.0 + g.k * g.k);
>       const double s = g.k * c;
>       const double off = c * (rho - (g.r + g.k * height));  // signed distance along the normal
>       const double at = height + off * s;                   // the height of the foot
>       const double radius = g.r + g.k * at;
>       if (!(radius > 0.0)) return none("the point is at the apex of the cone");
>       const Vec3 n = c * e - s * z;
>       return finish(c / radius, cross(z, e), 0.0, s * e + c * z, n, out, true);
>     }
>     case SurfaceKind::Torus: {
>       const Vec3 across = d - dot(d, z) * z;
>       const double rho = norm(across);
>       if (!(rho > 0.0)) return none("the point is on the axis of the torus");
>       const Vec3 e = across / rho;
>       const Vec3 from_ring = d - g.big * e;
>       const double far = norm(from_ring);
>       if (!(far > 0.0) || !(g.r > 0.0))
>         return none("the point is on the middle circle of the torus");
>       const Vec3 n = from_ring / far;
>       const double cosine = dot(n, e);
>       const double around = g.big + g.r * cosine;  // the distance of the foot from the axis
>       if (!(around > 0.0)) return none("the torus touches its own axis there");
>       const Vec3 turn = cross(z, e);
>       return finish(1.0 / g.r, cross(turn, n), cosine / around, turn, n, out, true);
>     }
>     default:
>       return none("the surface has no closed form here");
>   }
> }
>
> SurfaceCurvature curvature(const PatchSurface& s, double u, double v, const Vec3& out) {
>   const SurfacePoint at = point_at(s, u, v);
>   Vec3 n = cross(at.u, at.v);
>   const double area = norm(n);
>   const double e = dot(at.u, at.u);
>   const double f = dot(at.u, at.v);
>   const double g = dot(at.v, at.v);
>   const double det = e * g - f * f;
>   if (!(area > 0.0) || !(det > 0.0) || !std::isfinite(area)) {
>     return none("the surface has no normal there");
>   }
>   n = n / area;
>   // The second form with the sign of this file: a curvature is positive where the surface bends
>   // away from n. A = inverse(first form) * (-second form), and its eigenvalues are the curvatures.
>   const double l = -dot(at.uu, n);
>   const double m = -dot(at.uv, n);
>   const double nn = -dot(at.vv, n);
>   const double a11 = (g * l - f * m) / det;
>   const double a12 = (g * m - f * nn) / det;
>   const double a21 = (e * m - f * l) / det;
>   const double a22 = (e * nn - f * m) / det;
>   const double mean = 0.5 * (a11 + a22);
>   const double gauss = a11 * a22 - a12 * a21;
>   const double spread = std::sqrt(std::max(0.0, mean * mean - gauss));
>   const double k1 = mean + spread;
>   const double k2 = mean - spread;
>   // The direction of k1: a vector x with (A - k1) x = 0, from the row that says more.
>   double xu = a12;
>   double xv = k1 - a11;
>   if (std::abs(k1 - a22) + std::abs(a21) > std::abs(xu) + std::abs(xv)) {
>     xu = k1 - a22;
>     xv = a21;
>   }
>   Vec3 d1 = xu * at.u + xv * at.v;
>   const double length = norm(d1);
>   const double size = std::sqrt(e) + std::sqrt(g);
>   if (!(length > 1e-12 * size * (std::abs(k1) + std::abs(k2) + 1e-300))) {
>     d1 = at.u / std::sqrt(e);  // the same curvature every way: any direction will do
>   } else {
>     d1 = d1 / length;
>   }
>   const Vec3 d2 = cross(n, d1);
>   return finish(k1, d1, k2, d2, n, out, false);
> }
>
> FaceSurface surface_of(const FaceSet& set, std::uint32_t face) {
>   FaceSurface out;
>   const FaceSet::Data& d = set.data();
>   if (face >= d.of_model.size() || d.of_model[face] == kNoIndex) {
>     out.why = "the solid has no such face";
>     return out;
>   }
>   const PFace& f = d.faces[d.of_model[face]];
>   if (!f.exact) {
>     out.why = "the face is not evaluated: only a box around it is known";
>     return out;
>   }
>   out.found = true;
>   out.g = f.g;
>   out.free = f.free;
>   return out;
> }
>
> SurfaceCurvature curvature(const FaceSet& set, std::uint32_t face, const Vec3& p, const Vec3& out) {
>   return curvature(surface_of(set, face), p, out);
> }
>
> SurfaceCurvature curvature(const FaceSurface& s, const Vec3& p, const Vec3& out) {
>   if (!s.found) return none(s.why);
>   if (s.free == nullptr) return curvature(s.g, p, out);
>   const PatchFoot foot = s.free->nearest_untrimmed(p);
>   if (!(norm(foot.normal) > 0.0)) return none("the nearest place of the face was not found");
>   return curvature(s.free->surface(), foot.u, foot.v, out);
> }
>
> SurfaceFoot foot_on(const FaceSurface& s, const Vec3& p) {
>   SurfaceFoot out;
>   if (!s.found) return out;
>   if (s.free != nullptr) {
>     const PatchFoot foot = s.free->nearest_untrimmed(p);
>     if (!(norm(foot.normal) > 0.0)) return out;
>     out.found = true;
>     out.point = foot.at;
>     out.normal = foot.normal;
>     return out;
>   }
>   const Foot foot = brep::foot(s.g, p);
>   const Vec3 n = foot.normal.mid();
>   const double length = norm(n);
>   if (!(length > 0.0) || !std::isfinite(length) || !is_finite(foot.point.mid())) return out;
>   out.found = true;
>   out.point = foot.point.mid();
>   out.normal = n / length;
>   return out;
> }
>
> }  // namespace fg::brep
> ```
<!-- context:end -->

## Connections
- [[basis()_1]] - `contains` [EXTRACTED]
- [[brepcurvature.h]] - `imports` [EXTRACTED]
- [[cmath]] - `imports` [EXTRACTED]
- [[curvature()_1]] - `contains` [EXTRACTED]
- [[face_set_data.h]] - `imports` [EXTRACTED]
- [[finish()_1]] - `contains` [EXTRACTED]
- [[foot_on()_1]] - `contains` [EXTRACTED]
- [[none()]] - `contains` [EXTRACTED]
- [[surface_of()]] - `contains` [EXTRACTED]
- [[utility]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_56