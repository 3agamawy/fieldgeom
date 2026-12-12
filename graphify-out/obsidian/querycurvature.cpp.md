---
source_file: "src/query/curvature.cpp"
type: "code"
community: "Community 56"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_56
---

# query/curvature.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [src/query/curvature.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/src/query/curvature.cpp) · 315 lines

Recent commits:

- 2026-12-11 · `e7fd5d6b8` · Phase 1.5: three surface paths, scan read-outs, curvature, making checks, round features and their edits

Opening comment:

```cpp
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
```

> [!abstract]- Full source (315 lines)
> ```cpp
> // Sign convention: NEGATIVE inside (union = min). Units: millimetres.
> #include "fieldgeom/query/curvature.h"
>
> #include <algorithm>
> #include <cmath>
> #include <utility>
>
> #include "fieldgeom/brep/model.h"
> #include "fieldgeom/prim/primitive.h"
>
> namespace fg::query {
> namespace {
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
> Vec3 unit(const Vec3& v) {
>   const double l = norm(v);
>   return l > 0.0 && std::isfinite(l) ? v / l : v;
> }
>
> // The own frame of a piece: own = m * world + c, and a length of the world is a length of the
> // own frame times `stretch`.
> struct Own {
>   double m[3][3] = {{1.0, 0.0, 0.0}, {0.0, 1.0, 0.0}, {0.0, 0.0, 1.0}};
>   Vec3 c;
>   double stretch = 1.0;
>   double g = 1.0;  // transpose(m) * m = g * identity, nearly
>
>   explicit Own(const compile::Placement& place) {
>     if (place.identity) return;
>     for (int i = 0; i < 3; ++i) {
>       for (int j = 0; j < 3; ++j) m[i][j] = place.to_local.m[i][j].mid();
>     }
>     c = place.to_local.c.mid();
>     stretch = place.stretch.mid();
>     g = place.g;
>   }
>   Vec3 linear(const Vec3& v) const {
>     return {m[0][0] * v.x + m[0][1] * v.y + m[0][2] * v.z,
>             m[1][0] * v.x + m[1][1] * v.y + m[1][2] * v.z,
>             m[2][0] * v.x + m[2][1] * v.y + m[2][2] * v.z};
>   }
>   Vec3 transposed(const Vec3& v) const {
>     return {m[0][0] * v.x + m[1][0] * v.y + m[2][0] * v.z,
>             m[0][1] * v.x + m[1][1] * v.y + m[2][1] * v.z,
>             m[0][2] * v.x + m[1][2] * v.y + m[2][2] * v.z};
>   }
>   Vec3 point(const Vec3& world) const { return linear(world) + c; }
>   Vec3 point_back(const Vec3& own) const { return transposed(own - c) / g; }
>   Vec3 way(const Vec3& world) const { return unit(linear(world)); }
>   Vec3 way_back(const Vec3& own) const { return unit(transposed(own)); }
> };
>
> brep::FaceSurface plane(const Vec3& origin, const Vec3& normal) {
>   brep::FaceSurface s;
>   s.found = true;
>   s.g.kind = brep::SurfaceKind::Plane;
>   Vec3 a;
>   Vec3 b;
>   basis(normal, a, b);
>   s.g.frame = Frame3{origin, a, b, normal};  // x, y and the normal in the order of a right hand
>   return s;
> }
>
> brep::FaceSurface curved(brep::SurfaceKind kind, const Vec3& origin, double r, double big = 0.0,
>                          double k = 0.0) {
>   brep::FaceSurface s;
>   s.found = true;
>   s.g.kind = kind;
>   s.g.frame.origin = origin;
>   s.g.r = r;
>   s.g.big = big;
>   s.g.k = k;
>   return s;
> }
>
> brep::FaceSurface no_surface(const char* why) {
>   brep::FaceSurface s;
>   s.why = why;
>   return s;
> }
>
> // The surface of one face of a piece, in the piece's own frame (prim/primitive.h says how a piece
> // lies there and how its faces are numbered).
> brep::FaceSurface surface_of(const compile::Program& program, const compile::Leaf& leaf,
>                              std::uint32_t face) {
>   const prim::Params& k = leaf.params;
>   const auto cap = [&](double h) {
>     return face == 1 ? plane({0.0, 0.0, -h}, {0.0, 0.0, -1.0})
>                      : plane({0.0, 0.0, h}, {0.0, 0.0, 1.0});
>   };
>   switch (leaf.kind) {
>     case compile::LeafKind::Plane: {
>       const Vec3 n{k[0], k[1], k[2]};
>       const double l2 = dot(n, n);
>       if (!(l2 > 0.0)) return no_surface("the plane has no normal");
>       return plane(n * (k[3] / l2), n / std::sqrt(l2));
>     }
>     case compile::LeafKind::Sphere:
>       return curved(brep::SurfaceKind::Sphere, {}, k[0]);
>     case compile::LeafKind::Box: {
>       if (face >= 6) return no_surface("a box has six faces");
>       const double side = face % 2 == 1 ? 1.0 : -1.0;
>       Vec3 origin;
>       Vec3 normal;
>       const std::uint32_t axis = face / 2;
>       (axis == 0 ? origin.x : axis == 1 ? origin.y : origin.z) = side * k[axis];
>       (axis == 0 ? normal.x : axis == 1 ? normal.y : normal.z) = side;
>       return plane(origin, normal);
>     }
>     case compile::LeafKind::Cylinder:
>       if (face == 0) return curved(brep::SurfaceKind::Cylinder, {}, k[0]);
>       return face < 3 ? cap(k[1]) : no_surface("a cylinder has three faces");
>     case compile::LeafKind::Capsule:
>       if (face == 0) return curved(brep::SurfaceKind::Cylinder, {}, k[0]);
>       if (face >= 3) return no_surface("a capsule has three faces");
>       return curved(brep::SurfaceKind::Sphere, {0.0, 0.0, face == 1 ? -k[1] : k[1]}, k[0]);
>     case compile::LeafKind::Cone:
>       if (face == 0) {
>         if (!(k[2] > 0.0)) return no_surface("the cone has no height");
>         return curved(brep::SurfaceKind::Cone, {}, 0.5 * (k[0] + k[1]), 0.0,
>                       (k[1] - k[0]) / (2.0 * k[2]));
>       }
>       return face < 3 ? cap(k[2]) : no_surface("a cone has three faces");
>     case compile::LeafKind::Torus:
>       return curved(brep::SurfaceKind::Torus, {}, k[1], k[0]);
>     case compile::LeafKind::FaceSet:
>       if (leaf.resource >= program.face_sets.size() ||
>           program.face_sets[leaf.resource] == nullptr) {
>         return no_surface("the solid is not loaded");
>       }
>       return brep::surface_of(*program.face_sets[leaf.resource], face);
>     case compile::LeafKind::Revolve:
>     case compile::LeafKind::Sweep:
>       return no_surface("a turned or swept piece has no closed form");
>   }
>   return no_surface("the piece is of no known kind");
> }
>
> Curvature refuse(Curvature out, std::string why) {
>   out.found = false;
>   out.by = CurvatureBy::None;
>   out.why = std::move(why);
>   return out;
> }
>
> }  // namespace
>
> FaceGeometry face_geometry(const compile::Program& program, PatchId patch) {
>   FaceGeometry out;
>   if (patch.none()) {
>     out.why = "there is no face";
>     return out;
>   }
>   for (std::uint32_t i = 0; i < program.leaves.size(); ++i) {
>     const compile::Leaf& leaf = program.leaves[i];
>     bool mine = false;
>     std::uint32_t face = patch.face();
>     if (leaf.from != nullptr) {
>       // A solid whose faces are named after the pieces of a design: look the name up.
>       for (std::uint32_t f = 0; f < leaf.from->size() && !mine; ++f) {
>         if (compile::patch_of(leaf, f).bits == patch.bits) {
>           mine = true;
>           face = f;
>         }
>       }
>     }
>     if (!mine && compile::patch_of(leaf, face).bits == patch.bits) mine = true;
>     if (!mine) continue;
>     out.piece = true;
>     out.leaf = i;
>     out.face = face;
>     out.surface = surface_of(program, leaf, face);
>     out.found = out.surface.found;
>     out.why = out.surface.why;
>     return out;
>   }
>   out.why = "no piece of the shape has that face";
>   return out;
> }
>
> FaceFoot foot(const compile::Program& program, const FaceGeometry& face, const Vec3& p) {
>   FaceFoot out;
>   if (!face.found || face.leaf >= program.leaves.size()) return out;
>   const Own own(program.leaves[face.leaf].place);
>   const brep::SurfaceFoot at = brep::foot_on(face.surface, own.point(p));
>   if (!at.found) return out;
>   out.found = true;
>   out.point = own.point_back(at.point);
>   out.normal = own.way_back(at.normal);
>   return out;
> }
>
> Curvature curvature(const compile::Program& program, const Vec3& p, double reach) {
>   Curvature out;
>   if (program.tape.empty() || !is_finite(p)) return refuse(out, "there is no shape or no point");
>   const eval::Detail at = eval::evaluate(program, p);
>   out.status = at.sample.status;
>   out.patch = at.sample.patch;
>   out.off = std::abs(at.sample.value);
>   if (at.sample.status == eval::Status::Unknown || at.sample.patch.none()) {
>     return refuse(out, "the field has no answer at the point");
>   }
>   if (!(std::abs(at.sample.value) <= reach + at.sample.error_bound)) {
>     return refuse(out, "the point is not on the surface");
>   }
>   // The point of the surface next to p.
>   const Vec3 on = at.has_closest ? at.closest.mid() : p - at.sample.value * at.sample.gradient;
>   out.point = on;
>
>   const FaceGeometry face = face_geometry(program, at.sample.patch);
>   // Without a closed form the piece is still needed, for the differences below.
>   if (!face.piece) return refuse(out, face.why);
>   const std::uint32_t leaf_index = face.leaf;
>   const compile::Leaf& leaf = program.leaves[leaf_index];
>   const Own own(leaf.place);
>
>   // The piece's own distance at the point. Its gradient says on which side its material lies,
>   // and its value is the level the piece is cut at: 0, or the size of an offset above it.
>   const compile::LeafSample mine = compile::leaf_eval(program, leaf_index, on);
>   const Vec3 n = unit(mine.gradient);
>   if (!(norm(n) > 0.5) || !std::isfinite(mine.value.mid())) {
>     return refuse(out, "the winning piece has no direction at the point");
>   }
>   const bool flipped = dot(at.sample.gradient, n) < 0.0;  // the piece is cut away, not added
>   const double level = mine.value.mid();
>   const auto give = [&](double k1, const Vec3& d1, double k2, const Vec3& d2) {
>     out.found = true;
>     out.normal = flipped ? -1.0 * n : n;
>     if (flipped) {
>       out.k1 = -k2;
>       out.d1 = d2;
>       out.k2 = -k1;
>       out.d2 = d1;
>     } else {
>       out.k1 = k1;
>       out.d1 = d1;
>       out.k2 = k2;
>       out.d2 = d2;
>     }
>   };
>
>   const bool same_face = compile::patch_of(leaf, mine.face).bits == at.sample.patch.bits;
>   if (face.found && same_face) {
>     const Vec3 foot_own = own.point(on - level * n);
>     const Vec3 n_own = own.way(n);
>     const brep::SurfaceCurvature c = brep::curvature(face.surface, foot_own, n_own);
>     // The closed form holds where the nearest place lies inside the smooth face: there the
>     // piece's gradient is the face's normal. Beside an edge it is not.
>     if (c.found && dot(c.normal, n_own) >= 1.0 - 1e-9) {
>       // The surface through the point is the face moved out by the level: 1/k grows by it.
>       const double v = level / own.stretch;
>       const double s1 = 1.0 + v * c.k1;
>       const double s2 = 1.0 + v * c.k2;
>       if (!(s1 > 0.0) || !(s2 > 0.0)) {
>         return refuse(out, "the offset is past the middle of the face's curvature");
>       }
>       out.by = c.closed_form ? CurvatureBy::ClosedForm : CurvatureBy::SecondDerivatives;
>       out.evaluations = 1;
>       give(c.k1 / s1 / own.stretch, own.way_back(c.d1), c.k2 / s2 / own.stretch,
>            own.way_back(c.d2));
>       return out;
>     }
>   }
>
>   // Differences of the one piece's gradient, on the plane square to it.
>   Vec3 t[2];
>   basis(n, t[0], t[1]);
>   const Vec3 size = program.bounds.hi - program.bounds.lo;
>   const double whole = std::isfinite(norm(size)) ? norm(size) : 100.0;
>   const double h = std::clamp(1e-6 * whole, 1e-5, 1e-2);
>   double a[2][2] = {};
>   for (int j = 0; j < 2; ++j) {
>     const compile::LeafSample plus = compile::leaf_eval(program, leaf_index, on + h * t[j]);
>     const compile::LeafSample minus = compile::leaf_eval(program, leaf_index, on - h * t[j]);
>     const Vec3 turn = plus.gradient - minus.gradient;
>     if (!is_finite(turn) || norm(turn) > 0.1 || dot(plus.gradient, n) < 0.9 ||
>         dot(minus.gradient, n) < 0.9) {
>       return refuse(out, "two faces meet at the point, or the surface turns too sharply there");
>     }
>     for (int i = 0; i < 2; ++i) a[i][j] = dot(t[i], turn) / (2.0 * h);
>   }
>   const double b = 0.5 * (a[0][1] + a[1][0]);
>   const double mean = 0.5 * (a[0][0] + a[1][1]);
>   const double half = 0.5 * (a[0][0] - a[1][1]);
>   const double spread = std::sqrt(half * half + b * b);
>   const double k1 = mean + spread;
>   const double k2 = mean - spread;
>   double x = b;
>   double y = k1 - a[0][0];
>   if (std::abs(k1 - a[1][1]) + std::abs(b) > std::abs(x) + std::abs(y)) {
>     x = k1 - a[1][1];
>     y = b;
>   }
>   const double length = std::sqrt(x * x + y * y);
>   Vec3 d1 = t[0];
>   if (length > 1e-9 * (std::abs(k1) + std::abs(k2)) && length > 0.0) {
>     d1 = (x / length) * t[0] + (y / length) * t[1];
>   }
>   out.by = CurvatureBy::Differences;
>   out.evaluations = 4;
>   give(k1, d1, k2, cross(n, d1));
>   return out;
> }
>
> }  // namespace fg::query
> ```
<!-- context:end -->

## Connections
- [[Own]] - `contains` [EXTRACTED]
- [[algorithm]] - `imports` [EXTRACTED]
- [[basis()_3]] - `contains` [EXTRACTED]
- [[cmath]] - `imports` [EXTRACTED]
- [[curvature()_2]] - `contains` [EXTRACTED]
- [[curved()]] - `contains` [EXTRACTED]
- [[face_geometry()]] - `contains` [EXTRACTED]
- [[foot()_3]] - `contains` [EXTRACTED]
- [[model_37]] - `imports` [EXTRACTED]
- [[no_surface()]] - `contains` [EXTRACTED]
- [[plane()_1]] - `contains` [EXTRACTED]
- [[primitive.h]] - `imports` [EXTRACTED]
- [[querycurvature.h]] - `imports` [EXTRACTED]
- [[refuse()_1]] - `contains` [EXTRACTED]
- [[surface_of()_1]] - `contains` [EXTRACTED]
- [[unit()_10]] - `contains` [EXTRACTED]
- [[utility]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_56