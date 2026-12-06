---
source_file: "src/prim/primitive.cpp"
type: "code"
community: "Fixture Solid Builders"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Solid_Builders
---

# primitive.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [src/prim/primitive.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/src/prim/primitive.cpp) · 404 lines

Recent commits:

- 2026-12-05 · `1a50aae7` · prim: the seven primitives (P2 criterion 2)

Opening comment:

```cpp
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
```

> [!abstract]- Full source (404 lines)
> ```cpp
> // Sign convention: NEGATIVE inside (union = min). Units: millimetres.
> #include "fieldgeom/prim/primitive.h"
>
> #include <algorithm>
> #include <cmath>
> #include <cstdio>
> #include <initializer_list>
>
> #include "fieldgeom/prim/kernels.h"
>
> namespace fg::prim {
> namespace {
>
> // A point of one face, as the formula for that face gives it. Each formula below is written so
> // that its exact result is on the surface for ANY input: only how near it is depends on choosing
> // the right face. Evaluated on intervals, `point` therefore always contains a surface point.
> struct Foot {
>   IVec3 point;
>   Vec3 normal;  // outward unit normal of the face there
>   std::uint32_t face = 0;
> };
>
> // Keeps the nearest foot offered so far. Offers come in face order and a later one wins only when
> // it is certainly nearer, so a tie keeps the lower face number. Two faces that meet in an edge
> // are equally far from every point whose nearest point is on that edge; rounding must not decide
> // between them.
> class Nearest {
>  public:
>   void offer(const Interval& sqr_distance, const Foot& foot) {
>     if (!any_ || sqr_distance.hi() < key_) {
>       any_ = true;
>       key_ = sqr_distance.lo();
>       foot_ = foot;
>     }
>   }
>   const Foot& foot() const { return foot_; }
>
>  private:
>   bool any_ = false;
>   double key_ = 0.0;
>   Foot foot_;
> };
>
> const IVec3 kAlongX{Interval(1.0), Interval(0.0), Interval(0.0)};
>
> // The unit vector from the z axis towards p. A point on the axis gets +x: every direction is
> // equally good there, and a fixed one keeps the answer repeatable.
> IVec3 radial(const IVec3& p) {
>   IVec3 u;
>   if (!direction({p.x, p.y, Interval(0.0)}, u)) {
>     return kAlongX;
>   }
>   return {u.x, u.y, Interval(0.0)};
> }
> Interval rho_of(const IVec3& p) { return sqrt(sqr(p.x) + sqr(p.y)); }
>
> Foot plane_foot(const Params& k, const IVec3& p) {
>   const IVec3 n{Interval(k[0]), Interval(k[1]), Interval(k[2])};
>   const Interval s = (dot(n, p) - Interval(k[3])) / sqr_norm(n);
>   IVec3 unit = kAlongX;
>   direction(n, unit);
>   return {p - s * n, unit.mid(), 0};
> }
>
> Foot sphere_foot(const Params& k, const IVec3& p) {
>   IVec3 u;
>   if (!direction(p, u)) {
>     u = kAlongX;  // the centre
>   }
>   return {Interval(k[0]) * u, u.mid(), 0};
> }
>
> Foot box_foot(const Params& k, const IVec3& p) {
>   const Interval c[3] = {p.x, p.y, p.z};
>   Nearest best;
>   for (int axis = 0; axis < 3; ++axis) {
>     for (int side = 0; side < 2; ++side) {
>       // The nearest point of this rectangle: on its plane along `axis`, clamped along the others.
>       Interval q[3];
>       Interval d2(0.0);
>       for (int j = 0; j < 3; ++j) {
>         q[j] = j == axis ? Interval(side == 0 ? -k[j] : k[j]) : clamp(c[j], -k[j], k[j]);
>         d2 += sqr(c[j] - q[j]);
>       }
>       double n[3] = {0.0, 0.0, 0.0};
>       n[axis] = side == 0 ? -1.0 : 1.0;
>       best.offer(
>           d2,
>           {{q[0], q[1], q[2]}, {n[0], n[1], n[2]}, static_cast<std::uint32_t>(2 * axis + side)});
>     }
>   }
>   return best.foot();
> }
>
> // The nearest point of the disc of radius r at height z_cap, and its squared distance.
> void offer_cap(Nearest& best, double r, double z_cap, std::uint32_t face, const IVec3& p,
>                const Interval& rho, const IVec3& u) {
>   const Interval rc = min(rho, Interval(r));
>   best.offer(sqr(rho - rc) + sqr(p.z - Interval(z_cap)),
>              {{rc * u.x, rc * u.y, Interval(z_cap)}, {0.0, 0.0, z_cap < 0.0 ? -1.0 : 1.0}, face});
> }
>
> Foot cylinder_foot(const Params& k, const IVec3& p) {
>   const double r = k[0];
>   const double h = k[1];
>   const IVec3 u = radial(p);
>   const Interval rho = rho_of(p);
>   const Interval zc = clamp(p.z, -h, h);
>   Nearest best;
>   best.offer(sqr(rho - Interval(r)) + sqr(p.z - zc),
>              {{Interval(r) * u.x, Interval(r) * u.y, zc}, {u.x.mid(), u.y.mid(), 0.0}, 0});
>   offer_cap(best, r, -h, 1, p, rho, u);
>   offer_cap(best, r, h, 2, p, rho, u);
>   return best.foot();
> }
>
> Foot capsule_foot(const Params& k, const IVec3& p) {
>   const double r = k[0];
>   const double h = k[1];
>   const Interval zc = clamp(p.z, -h, h);  // the nearest point of the segment is (0, 0, zc)
>   IVec3 u;
>   if (!direction({p.x, p.y, p.z - zc}, u)) {
>     u = kAlongX;  // on the segment
>   }
>   const double z = p.z.mid();
>   const std::uint32_t face = z < -h ? 1U : (z > h ? 2U : 0U);
>   return {{Interval(r) * u.x, Interval(r) * u.y, zc + Interval(r) * u.z}, u.mid(), face};
> }
>
> Foot cone_foot(const Params& k, const IVec3& p) {
>   const double r1 = k[0];
>   const double r2 = k[1];
>   const double h = k[2];
>   const IVec3 u = radial(p);
>   const Interval rho = rho_of(p);
>   const Interval run = Interval(r2) - Interval(r1);
>   const Interval rise = Interval(2.0) * Interval(h);
>   const Interval a = rho - Interval(r1);
>   const Interval b = p.z + Interval(h);
>   // The side at parameter t in [0, 1] is the circle of radius r1 + t * run at height t * rise - h.
>   const Interval t = clamp((a * run + b * rise) / (sqr(run) + sqr(rise)), 0.0, 1.0);
>   const Interval sr = Interval(r1) + t * run;
>   const Interval sz = t * rise - Interval(h);
>   const double slope = std::sqrt(run.mid() * run.mid() + rise.mid() * rise.mid());
>   const double nr = rise.mid() / slope;  // outward normal of the side in the (rho, z) half-plane
>   const double nz = -run.mid() / slope;
>   Nearest best;
>   best.offer(sqr(rho - sr) + sqr(p.z - sz),
>              {{sr * u.x, sr * u.y, sz}, {nr * u.x.mid(), nr * u.y.mid(), nz}, 0});
>   if (r1 > 0.0) {
>     offer_cap(best, r1, -h, 1, p, rho, u);
>   }
>   if (r2 > 0.0) {
>     offer_cap(best, r2, h, 2, p, rho, u);
>   }
>   return best.foot();
> }
>
> Foot torus_foot(const Params& k, const IVec3& p) {
>   const IVec3 u = radial(p);
>   // In the half-plane through the axis and p, the tube is a circle around (R, 0).
>   IVec3 w;
>   if (!direction({rho_of(p) - Interval(k[0]), Interval(0.0), p.z}, w)) {
>     w = kAlongX;  // on the centre circle: straight out
>   }
>   const Interval ring = Interval(k[0]) + Interval(k[1]) * w.x;
>   return {{ring * u.x, ring * u.y, Interval(k[1]) * w.z},
>           {w.x.mid() * u.x.mid(), w.x.mid() * u.y.mid(), w.z.mid()},
>           0};
> }
>
> Foot foot(Shape s, const Params& k, const IVec3& p) {
>   switch (s) {
>     case Shape::Plane:
>       return plane_foot(k, p);
>     case Shape::Sphere:
>       return sphere_foot(k, p);
>     case Shape::Box:
>       return box_foot(k, p);
>     case Shape::Cylinder:
>       return cylinder_foot(k, p);
>     case Shape::Capsule:
>       return capsule_foot(k, p);
>     case Shape::Cone:
>       return cone_foot(k, p);
>     case Shape::Torus:
>       return torus_foot(k, p);
>   }
>   return {};
> }
>
> // Below this width a direction counts as known. A foot point is known to about 1e-16 of the size
> // of the shape, so the direction from it to the query point is known this well from about 1e-8 of
> // that size outwards; nearer than that the face normal is used.
> constexpr double kDirectionKnown = 1e-8;
>
> std::string number(double x) {
>   char buffer[40];
>   std::snprintf(buffer, sizeof buffer, "%.17g", x);
>   return buffer;
> }
> // "" when x is a size: finite and above zero (or zero too, when that is allowed).
> std::string size_error(std::string_view shape, std::string_view what, double x, bool zero_ok) {
>   if (std::isfinite(x) && (x > 0.0 || (zero_ok && x == 0.0))) {
>     return {};
>   }
>   return std::string(shape) + ": the " + std::string(what) + " must be " +
>          (zero_ok ? "0 or more" : "greater than 0") + ", but it is " + number(x);
> }
> std::string first_error(std::initializer_list<std::string> errors) {
>   for (const std::string& e : errors) {
>     if (!e.empty()) {
>       return e;
>     }
>   }
>   return {};
> }
>
> }  // namespace
>
> std::string_view name(Shape s) {
>   switch (s) {
>     case Shape::Plane:
>       return "plane";
>     case Shape::Sphere:
>       return "sphere";
>     case Shape::Box:
>       return "box";
>     case Shape::Cylinder:
>       return "cylinder";
>     case Shape::Capsule:
>       return "capsule";
>     case Shape::Cone:
>       return "cone";
>     case Shape::Torus:
>       return "torus";
>   }
>   return "?";
> }
>
> int param_count(Shape s) {
>   switch (s) {
>     case Shape::Plane:
>       return 4;
>     case Shape::Sphere:
>       return 1;
>     case Shape::Box:
>     case Shape::Cone:
>       return 3;
>     case Shape::Cylinder:
>     case Shape::Capsule:
>     case Shape::Torus:
>       return 2;
>   }
>   return 0;
> }
>
> std::string check(Shape s, const Params& k) {
>   switch (s) {
>     case Shape::Plane: {
>       const double longest = std::max({std::fabs(k[0]), std::fabs(k[1]), std::fabs(k[2])});
>       if (!std::isfinite(k[0] + k[1] + k[2] + k[3])) {
>         return "plane: the normal and the offset must be finite numbers";
>       }
>       if (!(longest >= 1e-100 && longest <= 1e100)) {
>         return "plane: the normal must not be the zero vector, but it is (" + number(k[0]) + ", " +
>                number(k[1]) + ", " + number(k[2]) + ")";
>       }
>       return {};
>     }
>     case Shape::Sphere:
>       return size_error("sphere", "radius", k[0], false);
>     case Shape::Box:
>       return first_error({size_error("box", "size along x", k[0], false),
>                           size_error("box", "size along y", k[1], false),
>                           size_error("box", "size along z", k[2], false)});
>     case Shape::Cylinder:
>       return first_error({size_error("cylinder", "radius", k[0], false),
>                           size_error("cylinder", "height", k[1], false)});
>     case Shape::Capsule:
>       return first_error({size_error("capsule", "radius", k[0], false),
>                           size_error("capsule", "length", k[1], true)});
>     case Shape::Cone: {
>       std::string e = first_error({size_error("cone", "bottom radius", k[0], true),
>                                    size_error("cone", "top radius", k[1], true),
>                                    size_error("cone", "height", k[2], false)});
>       if (e.empty() && k[0] == 0.0 && k[1] == 0.0) {
>         e = "cone: the two radii must not both be 0";
>       }
>       return e;
>     }
>     case Shape::Torus: {
>       std::string e = first_error({size_error("torus", "ring radius", k[0], false),
>                                    size_error("torus", "tube radius", k[1], false)});
>       if (e.empty() && !(k[1] < k[0])) {
>         e = "torus: the tube radius must be smaller than the ring radius, but they are " +
>             number(k[1]) + " and " + number(k[0]);
>       }
>       return e;
>     }
>   }
>   return "unknown shape";
> }
>
> int face_count(Shape s) {
>   switch (s) {
>     case Shape::Box:
>       return 6;
>     case Shape::Cylinder:
>     case Shape::Capsule:
>     case Shape::Cone:
>       return 3;
>     case Shape::Plane:
>     case Shape::Sphere:
>     case Shape::Torus:
>       return 1;
>   }
>   return 0;
> }
>
> std::string_view face_name(Shape s, std::uint32_t face) {
>   static constexpr std::string_view kBox[6] = {"x-", "x+", "y-", "y+", "z-", "z+"};
>   static constexpr std::string_view kRound[3] = {"side", "bottom", "top"};
>   if (face >= static_cast<std::uint32_t>(face_count(s))) {
>     return "?";
>   }
>   switch (s) {
>     case Shape::Box:
>       return kBox[face];
>     case Shape::Cylinder:
>     case Shape::Capsule:
>     case Shape::Cone:
>       return kRound[face];
>     case Shape::Plane:
>     case Shape::Sphere:
>     case Shape::Torus:
>       return "surface";
>   }
>   return "?";
> }
>
> Box3 bounds(Shape s, const Params& k) {
>   const auto centred = [](double x, double y, double z) { return Box3{{-x, -y, -z}, {x, y, z}}; };
>   switch (s) {
>     case Shape::Plane:
>       return Box3::everything();
>     case Shape::Sphere:
>       return centred(k[0], k[0], k[0]);
>     case Shape::Box:
>       return centred(k[0], k[1], k[2]);
>     case Shape::Cylinder:
>       return centred(k[0], k[0], k[1]);
>     case Shape::Capsule:
>       return centred(k[0], k[0], detail::up(k[1] + k[0]));
>     case Shape::Cone: {
>       const double r = std::max(k[0], k[1]);
>       return centred(r, r, k[2]);
>     }
>     case Shape::Torus: {
>       const double r = detail::up(k[0] + k[1]);
>       return centred(r, r, k[1]);
>     }
>   }
>   return Box3::everything();
> }
>
> Interval range(Shape s, const Params& k, const IVec3& b) {
>   switch (s) {
>     case Shape::Plane:
>       return plane_value<Interval>(k[0], k[1], k[2], k[3], b.x, b.y, b.z);
>     case Shape::Sphere:
>       return sphere_value<Interval>(k[0], b.x, b.y, b.z);
>     case Shape::Box:
>       return box_value<Interval>(k[0], k[1], k[2], b.x, b.y, b.z);
>     case Shape::Cylinder:
>       return cylinder_value<Interval>(k[0], k[1], b.x, b.y, b.z);
>     case Shape::Capsule:
>       return capsule_value<Interval>(k[0], k[1], b.x, b.y, b.z);
>     case Shape::Cone:
>       return cone_value<Interval>(k[0], k[1], k[2], b.x, b.y, b.z);
>     case Shape::Torus:
>       return torus_value<Interval>(k[0], k[1], b.x, b.y, b.z);
>   }
>   return Interval::invalid();
> }
>
> Sample eval(Shape s, const Params& k, const IVec3& p) {
>   Sample out;
>   out.value = range(s, k, p);
>   const Foot f = foot(s, k, p);
>   out.closest = f.point;
>   out.face = f.face;
>   // The distance grows fastest straight away from the nearest surface point (towards it, inside).
>   // Too close to the surface to tell that direction, the normal of the face is the same thing.
>   out.gradient = f.normal;
>   IVec3 away;
>   if (direction(p - f.point, away) &&
>       std::max({away.x.rad(), away.y.rad(), away.z.rad()}) <= kDirectionKnown) {
>     out.gradient = out.value.mid() < 0.0 ? -away.mid() : away.mid();
>   }
>   return out;
> }
>
> }  // namespace fg::prim
> ```
<!-- context:end -->

## Connections
- [[Foot_1]] - `contains` [EXTRACTED]
- [[Nearest_1]] - `contains` [EXTRACTED]
- [[algorithm]] - `imports` [EXTRACTED]
- [[bounds()]] - `contains` [EXTRACTED]
- [[box_foot()]] - `contains` [EXTRACTED]
- [[capsule_foot()]] - `contains` [EXTRACTED]
- [[check()]] - `contains` [EXTRACTED]
- [[cmath]] - `imports` [EXTRACTED]
- [[cone_foot()]] - `contains` [EXTRACTED]
- [[cstdio]] - `imports` [EXTRACTED]
- [[cylinder_foot()]] - `contains` [EXTRACTED]
- [[eval()]] - `contains` [EXTRACTED]
- [[face_count()]] - `contains` [EXTRACTED]
- [[face_name()]] - `contains` [EXTRACTED]
- [[first_error()]] - `contains` [EXTRACTED]
- [[foot()_1]] - `contains` [EXTRACTED]
- [[initializer_list_3]] - `imports` [EXTRACTED]
- [[kernels.h]] - `imports` [EXTRACTED]
- [[name()_1]] - `contains` [EXTRACTED]
- [[number()_1]] - `contains` [EXTRACTED]
- [[offer_cap()]] - `contains` [EXTRACTED]
- [[param_count()]] - `contains` [EXTRACTED]
- [[plane_foot()]] - `contains` [EXTRACTED]
- [[primitive.h]] - `imports` [EXTRACTED]
- [[radial()]] - `contains` [EXTRACTED]
- [[range()]] - `contains` [EXTRACTED]
- [[rho_of()]] - `contains` [EXTRACTED]
- [[size_error()]] - `contains` [EXTRACTED]
- [[sphere_foot()]] - `contains` [EXTRACTED]
- [[torus_foot()]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Solid_Builders