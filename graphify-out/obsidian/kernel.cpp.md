---
source_file: "src/brep/kernel.cpp"
type: "code"
community: "Community 322"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_322
---

# kernel.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [src/brep/kernel.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/kernel.cpp) · 760 lines

Recent commits:

- 2026-12-09 · `234ede7d3` · Box faces by their trimmed edges, decide the cone apex once
- 2026-12-08 · `74dccfc78` · brep, gpu: freeform faces in the bricks, answered whole on the GPU (in progress)
- 2026-12-08 · `71b6088db` · A solid whose surface passes through itself is read as one body
- 2026-12-05 · `70277d37d` · brep kernel: a ray may start on a surface when the caller asks
- 2026-12-05 · `1e17a5f8c` · brep: the geometry kernel of imported solids (P2 face set, steps 1 and 2)

Opening comment:

```cpp
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
```

> [!abstract]- Full source (760 lines)
> ```cpp
> // Sign convention: NEGATIVE inside (union = min). Units: millimetres.
> #include "fieldgeom/brep/kernel.h"
>
> #include <algorithm>
> #include <cmath>
> #include <limits>
>
> namespace fg::brep {
> namespace {
>
> constexpr double kInf = std::numeric_limits<double>::infinity();
>
> // A point in the frame's own coordinates. The frame is taken to be orthonormal, which the
> // reader's frames are to within rounding (FaceSet covers that rounding in its bound).
> IVec3 local(const Frame3& f, const IVec3& p) {
>   const IVec3 d = p - IVec3(f.origin);
>   return {dot(d, IVec3(f.x)), dot(d, IVec3(f.y)), dot(d, IVec3(f.z))};
> }
> // A direction given in the frame, in the world.
> IVec3 turned(const Frame3& f, const IVec3& l) {
>   return l.x * IVec3(f.x) + l.y * IVec3(f.y) + l.z * IVec3(f.z);
> }
> IVec3 from_frame(const Frame3& f, const IVec3& l) { return IVec3(f.origin) + turned(f, l); }
>
> // The unit vector along the middle of the box: a thin box around one true direction. A nearest
> // point is built from it. Any direction gives a true point of the curve or surface, and the
> // distance to that point is then measured, so nothing rests on the box being small: close to an
> // axis or a centre, where the direction is poorly known, the result only gets a little wider.
> // At the zero vector there is no direction, and the frame's x stands in.
> IVec3 aim(const Interval& x, const Interval& y, const Interval& z) {
>   IVec3 u;
>   if (direction(IVec3(Interval(x.mid()), Interval(y.mid()), Interval(z.mid())), u)) {
>     return u;
>   }
>   return IVec3(Vec3{1.0, 0.0, 0.0});
> }
> // The same, away from the frame's z axis.
> IVec3 aim_radial(const IVec3& l) { return aim(l.x, l.y, Interval(0.0)); }
>
> bool intersect(Interval& a, const Interval& b) {
>   const double lo = std::max(a.lo(), b.lo());
>   const double hi = std::min(a.hi(), b.hi());
>   if (!(lo <= hi)) {
>     return false;
>   }
>   a = Interval(lo, hi);
>   return true;
> }
>
> Interval horner(std::span<const Interval> c, const Interval& x) {
>   Interval v = c.back();
>   for (std::size_t i = c.size() - 1; i-- > 0;) {
>     v = v * x + c[i];
>   }
>   return v;
> }
> Interval horner_slope(std::span<const Interval> c, const Interval& x) {
>   const std::size_t n = c.size() - 1;
>   Interval v = Interval(static_cast<double>(n)) * c[n];
>   for (std::size_t i = n; i-- > 1;) {
>     v = v * x + Interval(static_cast<double>(i)) * c[i];
>   }
>   return v;
> }
>
> double extent(double a, double b, double xi, double yi) {
>   return sqrt(sqr(Interval(a) * Interval(xi)) + sqr(Interval(b) * Interval(yi))).hi();
> }
>
> Nearest nearest_on_line(const Stretch& st, const IVec3& p) {
>   const IVec3 l = local(st.frame, p);
>   Nearest out;
>   const Interval t = clamp(l.x, st.t0, st.t1);
>   const bool inside = l.x.lo() > st.t0 && l.x.hi() < st.t1;
>   // Strictly between the ends the nearest point is the foot of the perpendicular.
>   const Interval along = inside ? Interval(0.0) : l.x - t;
>   out.distance = sqrt(sqr(along) + sqr(l.y) + sqr(l.z));
>   out.point = point_at(st, t);
>   if (l.x.hi() > st.t0 && l.x.lo() < st.t1) {
>     out.where |= kInside;
>   }
>   if (l.x.lo() <= st.t0) {
>     out.where |= kStart;
>   }
>   if (l.x.hi() >= st.t1) {
>     out.where |= kEnd;
>   }
>   return out;
> }
>
> // The two ends as candidates: what is common to arcs of circles and of ellipses.
> struct Ends {
>   IVec3 p0, p1;
>   Interval e0, e1;
> };
> Ends ends_of(const Stretch& st, const IVec3& p) {
>   Ends e;
>   e.p0 = start_of(st);
>   e.p1 = end_of(st);
>   e.e0 = norm(p - e.p0);
>   e.e1 = norm(p - e.p1);
>   return e;
> }
> void offer_ends(const Ends& e, double& lo, double& hi, IVec3& point) {
>   lo = std::min({lo, e.e0.lo(), e.e1.lo()});
>   if (e.e0.hi() < hi) {
>     hi = e.e0.hi();
>     point = e.p0;
>   }
>   if (e.e1.hi() < hi) {
>     hi = e.e1.hi();
>     point = e.p1;
>   }
> }
>
> Nearest nearest_on_circle(const Stretch& st, const IVec3& p) {
>   const IVec3 l = local(st.frame, p);
>   const Interval rho = sqrt(sqr(l.x) + sqr(l.y));
>   const Interval whole = sqrt(sqr(rho - Interval(st.a)) + sqr(l.z));  // to the full circle
>   // On the axis the direction is unknown and the answer is Maybe, as it should be.
>   const Tri on = on_stretch(st, l.x, l.y);
>   Nearest out;
>   if (on == Tri::Yes) {
>     const IVec3 u = aim_radial(l);
>     out.point = from_frame(st.frame, {Interval(st.a) * u.x, Interval(st.a) * u.y, 0.0});
>     out.distance = Interval(whole.lo(), std::max(whole.hi(), norm(p - out.point).hi()));
>     out.where = kInside;
>     return out;
>   }
>   // Away from the nearest point of the full circle the distance only grows, so off the stretch
>   // the nearer end is the nearest point.
>   const Ends e = ends_of(st, p);
>   double lo = kInf;
>   double hi = kInf;
>   offer_ends(e, lo, hi, out.point);
>   if (on == Tri::Maybe) {
>     lo = std::min(lo, whole.lo());
>     out.where |= kInside;
>   }
>   out.where |= e.e0.lo() <= hi ? kStart : 0;
>   out.where |= e.e1.lo() <= hi ? kEnd : 0;
>   out.distance = Interval(lo, hi);
>   return out;
> }
>
> // The nearest point of an ellipse is where the line to p is perpendicular to the ellipse. With
> // (cos t, sin t) = +-((1 - w^2), 2 w) / (1 + w^2), w in [-1, 1], that condition is a polynomial of
> // degree four in w, one for each sign. Its roots are enclosed, and each is a candidate.
> Nearest nearest_on_ellipse(const Stretch& st, const IVec3& p) {
>   const IVec3 l = local(st.frame, p);
>   const Interval a(st.a);
>   const Interval b(st.b);
>   const Interval A = a * l.x;
>   const Interval B = b * l.y;
>   const Interval E = sqr(b) - sqr(a);
>   const Interval two(2.0);
>   Nearest out;
>   double lo = kInf;
>   double hi = kInf;
>   double inside_lo = kInf;
>   std::vector<Root> found;
>   for (const double sign : {1.0, -1.0}) {
>     const Interval sg(sign);
>     const Interval c[5] = {-(sg * B), two * E + sg * two * A, Interval(0.0), sg * two * A - two * E,
>                            sg * B};
>     roots(c, -1.0, 1.0, found);
>     for (const Root& root : found) {
>       const Interval& w = root.x;
>       const Interval den = Interval(1.0) + sqr(w);
>       const Interval cs = sg * (Interval(1.0) - sqr(w));
>       const Interval sn = sg * two * w;
>       const Tri on = on_stretch(st, cs, sn);
>       if (on == Tri::No) {
>         continue;
>       }
>       const auto squared = [&](const Interval& x) {
>         const Interval d = Interval(1.0) + sqr(x);
>         return sqr(a * (sg * (Interval(1.0) - sqr(x)) / d) - l.x) +
>                sqr(b * (sg * two * x / d) - l.y) + sqr(l.z);
>       };
>       // Twice: straight, and from the middle with the slope 4 P(w) / (1 + w^2)^3, which is
>       // nearly zero at a root. The second is the tighter one on a wide interval.
>       Interval f = squared(w);
>       const Interval mid(w.mid());
>       const Interval slope = Interval(4.0) * horner(c, w) / (den * den * den);
>       if (Interval lean = squared(mid) + slope * (w - mid); intersect(lean, f)) {
>         f = lean;
>       }
>       const Interval d = sqrt(max(f, Interval(0.0)));
>       lo = std::min(lo, d.lo());
>       inside_lo = std::min(inside_lo, d.lo());
>       if (on == Tri::Yes && d.hi() < hi) {
>         hi = d.hi();
>         out.point = from_frame(st.frame, {a * (cs / den), b * (sn / den), 0.0});
>       }
>     }
>   }
>   Ends e;
>   if (st.sweep != Sweep::Full) {
>     e = ends_of(st, p);
>     offer_ends(e, lo, hi, out.point);
>     out.where |= e.e0.lo() <= hi ? kStart : 0;
>     out.where |= e.e1.lo() <= hi ? kEnd : 0;
>   } else if (!(hi < kInf)) {
>     // Cannot happen for a closed curve, which always has a nearest point. Kept honest anyway.
>     out.point = start_of(st);
>     hi = norm(p - out.point).hi();
>     lo = std::min(lo, 0.0);
>   }
>   out.where |= inside_lo <= hi ? kInside : 0;
>   out.distance = Interval(std::min(lo, hi), hi);
>   return out;
> }
>
> // A x^2 + 2 B x + C = 0 for x > 0. False when a root cannot be placed. A root that may be 0 is
> // one: with `at_zero` it is left out and reported there instead.
> bool quadratic(const Interval& A, const Interval& B, const Interval& C, std::vector<Interval>& x,
>                bool* at_zero) {
>   if (!(A.lo() > 0.0 || A.hi() < 0.0)) {
>     return false;
>   }
>   const Interval disc = sqr(B) - A * C;
>   if (disc.hi() < 0.0) {
>     return true;
>   }
>   if (!(disc.lo() > 0.0)) {
>     return false;
>   }
>   const Interval root = sqrt(disc);
>   for (const Interval& r : {(-B - root) / A, (-B + root) / A}) {
>     if (r.lo() > 0.0) {
>       x.push_back(r);
>     } else if (!(r.hi() < 0.0)) {
>       if (at_zero == nullptr) {
>         return false;
>       }
>       *at_zero = true;
>     }
>   }
>   return true;
> }
>
> }  // namespace
>
> Tri on_stretch(const Stretch& st, const Interval& c, const Interval& s) {
>   if (st.sweep == Sweep::Full) {
>     return Tri::Yes;
>   }
>   // Each is positive when the direction is on the stretch's side of that end.
>   const Interval a = Interval(st.d0.c) * s - Interval(st.d0.s) * c;
>   const Interval b = c * Interval(st.d1.s) - s * Interval(st.d1.c);
>   switch (st.sweep) {
>     case Sweep::Minor:
>       if (a.lo() > 0.0 && b.lo() > 0.0) {
>         return Tri::Yes;
>       }
>       return (a.hi() < 0.0 || b.hi() < 0.0) ? Tri::No : Tri::Maybe;
>     case Sweep::Half:
>       return a.lo() > 0.0 ? Tri::Yes : (a.hi() < 0.0 ? Tri::No : Tri::Maybe);
>     default:  // Major: what is left out is less than half a turn
>       if (a.lo() > 0.0 || b.lo() > 0.0) {
>         return Tri::Yes;
>       }
>       return (a.hi() < 0.0 && b.hi() < 0.0) ? Tri::No : Tri::Maybe;
>   }
> }
>
> IVec3 point_at(const Stretch& st, const Interval& t) {
>   return IVec3(st.frame.origin) + t * IVec3(st.frame.x);
> }
>
> IVec3 point_at(const Stretch& st, const Interval& c, const Interval& s) {
>   const Interval len = sqrt(sqr(c) + sqr(s));
>   if (!(len.lo() > 0.0)) {
>     return IVec3(box_of(st));
>   }
>   const Interval one(-1.0, 1.0);
>   Interval cu = c / len;
>   Interval su = s / len;
>   intersect(cu, one);
>   intersect(su, one);
>   return from_frame(st.frame, {Interval(st.a) * cu, Interval(st.b) * su, 0.0});
> }
>
> IVec3 start_of(const Stretch& st) {
>   return st.kind == CurveKind::Line ? point_at(st, Interval(st.t0))
>                                     : point_at(st, Interval(st.d0.c), Interval(st.d0.s));
> }
> IVec3 end_of(const Stretch& st) {
>   return st.kind == CurveKind::Line ? point_at(st, Interval(st.t1))
>                                     : point_at(st, Interval(st.d1.c), Interval(st.d1.s));
> }
>
> Box3 box_of(const Stretch& st) {
>   if (st.kind == CurveKind::Line) {
>     return hull(start_of(st), end_of(st)).box();
>   }
>   // The box of the whole curve: simple, and a stretch is seldom much smaller.
>   const Frame3& f = st.frame;
>   const Vec3 e{extent(st.a, st.b, f.x.x, f.y.x), extent(st.a, st.b, f.x.y, f.y.y),
>                extent(st.a, st.b, f.x.z, f.y.z)};
>   return (IVec3(f.origin) + IVec3(Interval(-e.x, e.x), Interval(-e.y, e.y), Interval(-e.z, e.z)))
>       .box();
> }
>
> Box3 stretch_box(const Stretch& st) {
>   const Box3 whole = box_of(st);
>   if (st.kind == CurveKind::Line || st.sweep == Sweep::Full) {
>     return whole;
>   }
>   // Along each axis the curve is origin + (a x_i, b y_i) . (cos t, sin t): highest where (cos t,
>   // sin t) points along (a x_i, b y_i), lowest where it points the other way. The stretch reaches
>   // farthest there, if it passes that place, and otherwise at one of its ends.
>   const IVec3 ends = hull(start_of(st), end_of(st));
>   Box3 out = ends.box();
>   const Frame3& f = st.frame;
>   const double xs[3] = {f.x.x, f.x.y, f.x.z};
>   const double ys[3] = {f.y.x, f.y.y, f.y.z};
>   const double os[3] = {f.origin.x, f.origin.y, f.origin.z};
>   double* lo[3] = {&out.lo.x, &out.lo.y, &out.lo.z};
>   double* hi[3] = {&out.hi.x, &out.hi.y, &out.hi.z};
>   for (int i = 0; i < 3; ++i) {
>     const Interval c = Interval(st.a) * Interval(xs[i]);
>     const Interval s = Interval(st.b) * Interval(ys[i]);
>     const Interval far = Interval(extent(st.a, st.b, xs[i], ys[i]));
>     if (on_stretch(st, c, s) != Tri::No) {
>       *hi[i] = std::max(*hi[i], (Interval(os[i]) + far).hi());
>     }
>     if (on_stretch(st, -c, -s) != Tri::No) {
>       *lo[i] = std::min(*lo[i], (Interval(os[i]) - far).lo());
>     }
>   }
>   const auto within = [](const Box3& a, const Box3& b) {
>     return Box3{{std::max(a.lo.x, b.lo.x), std::max(a.lo.y, b.lo.y), std::max(a.lo.z, b.lo.z)},
>                 {std::min(a.hi.x, b.hi.x), std::min(a.hi.y, b.hi.y), std::min(a.hi.z, b.hi.z)}};
>   };
>   out = within(out, whole);
>   if (st.sweep != Sweep::Minor) {
>     return out;
>   }
>   // On the unit circle that the curve is a stretched picture of, the arc lies between its chord and
>   // the chord moved outwards by the height of the arc.
>   const auto unit = [](const Dir2& d, Interval& c, Interval& s) {
>     const Interval len = sqrt(sqr(Interval(d.c)) + sqr(Interval(d.s)));
>     if (!(len.lo() > 0.0)) {
>       return false;
>     }
>     c = Interval(d.c) / len;
>     s = Interval(d.s) / len;
>     return true;
>   };
>   Interval c0, s0, c1, s1;
>   if (!unit(st.d0, c0, s0) || !unit(st.d1, c1, s1)) {
>     return out;
>   }
>   const Interval c = c0 + c1;
>   const Interval s = s0 + s1;
>   const Interval len = sqrt(sqr(c) + sqr(s));
>   if (!(len.lo() > 0.0)) {
>     return out;
>   }
>   const Interval height = max(Interval(1.0) - Interval(0.5) * len, Interval(0.0)) / len;
>   const IVec3 rise = (Interval(st.a) * height * c) * IVec3(st.frame.x) +
>                      (Interval(st.b) * height * s) * IVec3(st.frame.y);
>   const IVec3 from = start_of(st);
>   const IVec3 to = end_of(st);
>   return within(out, hull(hull(from, to).box(), hull(from + rise, to + rise).box()));
> }
>
> Nearest nearest_on(const Stretch& st, const Vec3& p) {
>   switch (st.kind) {
>     case CurveKind::Line:
>       return nearest_on_line(st, IVec3(p));
>     case CurveKind::Circle:
>       return nearest_on_circle(st, IVec3(p));
>     default:
>       return nearest_on_ellipse(st, IVec3(p));
>   }
> }
>
> bool prepare(const Surface& s, SurfaceGeom& out) {
>   out.kind = s.kind;
>   out.frame = s.frame;
>   out.r = out.big = out.k = 0.0;
>   const auto positive = [](double v) { return v > 0.0 && std::isfinite(v); };
>   switch (s.kind) {
>     case SurfaceKind::Plane:
>       return true;
>     case SurfaceKind::Sphere:
>     case SurfaceKind::Cylinder:
>       out.r = s.params[0];
>       return positive(out.r);
>     case SurfaceKind::Cone:
>       out.r = s.params[0];
>       // The one place a tangent is taken: once, when the solid is prepared. From here on the
>       // cone is the surface whose radius at height v is r + k v.
>       out.k = std::tan(s.params[1]);
>       return out.r >= 0.0 && std::isfinite(out.r) && s.params[1] > 0.0 && positive(out.k);
>     case SurfaceKind::Torus:
>       out.big = s.params[0];
>       out.r = s.params[1];
>       return positive(out.r) && std::isfinite(out.big) && out.big > out.r;
>     default:
>       return false;
>   }
> }
>
> Foot foot(const SurfaceGeom& g, const Vec3& p) {
>   const IVec3 l = local(g.frame, IVec3(p));
>   const Interval r(g.r);
>   Foot out;
>   IVec3 q;           // the point, in the frame
>   IVec3 n;           // the normal there, in the frame
>   Interval formula;  // the distance to the whole surface, in closed form
>   switch (g.kind) {
>     case SurfaceKind::Plane:
>       q = {l.x, l.y, 0.0};
>       n = IVec3(Vec3{0.0, 0.0, 1.0});
>       out.side = l.z;
>       formula = abs(l.z);
>       break;
>     case SurfaceKind::Sphere: {
>       const IVec3 u = aim(l.x, l.y, l.z);
>       q = r * u;
>       n = u;
>       out.side = norm(l) - r;
>       formula = abs(out.side);
>       break;
>     }
>     case SurfaceKind::Cylinder: {
>       const IVec3 u = aim_radial(l);
>       q = {r * u.x, r * u.y, l.z};
>       n = u;
>       out.side = sqrt(sqr(l.x) + sqr(l.y)) - r;
>       formula = abs(out.side);
>       break;
>     }
>     case SurfaceKind::Cone: {
>       // In the half plane through the axis and p the cone is a straight line from its apex.
>       const Interval k(g.k);
>       const Interval c1 = Interval(1.0) / sqrt(Interval(1.0) + sqr(k));  // cosine of the half angle
>       const Interval s1 = k * c1;
>       const Interval apex = -r / k;
>       const Interval up = l.z - apex;
>       const Interval rho = sqrt(sqr(l.x) + sqr(l.y));
>       const Interval along = rho * s1 + up * c1;   // along that line, from the apex
>       const Interval across = rho * c1 - up * s1;  // off it, away from the axis
>       const IVec3 u = aim_radial(l);
>       if (along.lo() > 0.0) {
>         q = {along * s1 * u.x, along * s1 * u.y, apex + along * c1};
>         n = {c1 * u.x, c1 * u.y, -s1};
>         out.side = across;
>         formula = abs(across);
>       } else {
>         // Behind the apex, or too close to that to tell: the apex itself.
>         const Interval tip = sqrt(sqr(rho) + sqr(up));
>         q = {0.0, 0.0, apex};
>         n = IVec3(Vec3{0.0, 0.0, -1.0});
>         out.apex = true;
>         out.side = along.hi() < 0.0 ? tip : hull(across, tip);
>         formula = along.hi() < 0.0 ? tip : hull(abs(across), tip);
>       }
>       break;
>     }
>     default: {  // Torus
>       const IVec3 u = aim_radial(l);
>       const Interval m1 = sqrt(sqr(l.x) + sqr(l.y)) - Interval(g.big);
>       // From the tube's centre circle towards p: (away from the axis, along the axis).
>       const IVec3 w = aim(m1, l.z, Interval(0.0));
>       const Interval ring = Interval(g.big) + r * w.x;
>       q = {ring * u.x, ring * u.y, r * w.y};
>       n = {w.x * u.x, w.x * u.y, w.y};
>       out.side = sqrt(sqr(m1) + sqr(l.z)) - r;
>       formula = abs(out.side);
>       break;
>     }
>   }
>   out.point = from_frame(g.frame, q);
>   out.normal = turned(g.frame, n);
>   // The closed form is the distance. The upper end also covers the point that is returned,
>   // which matters where a stand-in direction was used.
>   out.distance = Interval(formula.lo(), std::max(formula.hi(), norm(l - q).hi()));
>   return out;
> }
>
> bool normal_at(const SurfaceGeom& g, const IVec3& point, IVec3& normal) {
>   const IVec3 l = local(g.frame, point);
>   IVec3 u;
>   IVec3 n;
>   switch (g.kind) {
>     case SurfaceKind::Plane:
>       n = IVec3(Vec3{0.0, 0.0, 1.0});
>       break;
>     case SurfaceKind::Sphere:
>       if (!direction(l, n)) {
>         return false;
>       }
>       break;
>     case SurfaceKind::Cylinder:
>       if (!direction(IVec3(l.x, l.y, Interval(0.0)), n)) {
>         return false;
>       }
>       break;
>     case SurfaceKind::Cone: {
>       if (!direction(IVec3(l.x, l.y, Interval(0.0)), u)) {
>         return false;
>       }
>       const Interval k(g.k);
>       const Interval c1 = Interval(1.0) / sqrt(Interval(1.0) + sqr(k));
>       n = {c1 * u.x, c1 * u.y, -(k * c1)};
>       break;
>     }
>     case SurfaceKind::Torus: {
>       IVec3 w;
>       const Interval m1 = sqrt(sqr(l.x) + sqr(l.y)) - Interval(g.big);
>       if (!direction(IVec3(l.x, l.y, Interval(0.0)), u) ||
>           !direction(IVec3(m1, l.z, Interval(0.0)), w)) {
>         return false;
>       }
>       n = {w.x * u.x, w.x * u.y, w.y};
>       break;
>     }
>     default:
>       return false;
>   }
>   normal = turned(g.frame, n);
>   return true;
> }
>
> Box3 box_of(const SurfaceGeom& g, double z0, double z1) {
>   const Frame3& f = g.frame;
>   const IVec3 z(f.z);
>   // How far a circle of radius one about the axis reaches along each world axis.
>   const auto reach = [](const Interval& zi) {
>     return sqrt(max(Interval(1.0) - sqr(zi), Interval(0.0)));
>   };
>   const IVec3 across{reach(z.x), reach(z.y), reach(z.z)};
>   const Interval pm(-1.0, 1.0);
>   const auto disc = [&](double height, const Interval& radius) {
>     const IVec3 c = IVec3(f.origin) + Interval(height) * z;
>     return IVec3(c.x + pm * radius * across.x, c.y + pm * radius * across.y,
>                  c.z + pm * radius * across.z);
>   };
>   switch (g.kind) {
>     case SurfaceKind::Sphere:
>       return inflate(IVec3(f.origin), Interval(g.r).hi()).box();
>     case SurfaceKind::Torus: {
>       const IVec3 e = Interval(g.big) * across;
>       const Interval r(g.r);
>       return IVec3(Interval(f.origin.x) + pm * (e.x + r), Interval(f.origin.y) + pm * (e.y + r),
>                    Interval(f.origin.z) + pm * (e.z + r))
>           .box();
>     }
>     case SurfaceKind::Cylinder:
>       return hull(disc(z0, Interval(g.r)), disc(z1, Interval(g.r))).box();
>     case SurfaceKind::Cone: {
>       const auto radius = [&](double v) {
>         return max(Interval(g.r) + Interval(g.k) * Interval(v), Interval(0.0));
>       };
>       return hull(disc(z0, radius(z0)), disc(z1, radius(z1))).box();
>     }
>     default:
>       return Box3::everything();
>   }
> }
>
> void roots(std::span<const Interval> c, double lo, double hi, std::vector<Root>& out) {
>   out.clear();
>   if (c.empty() || !(lo <= hi)) {
>     return;
>   }
>   if (c.size() == 1) {
>     if (c[0].contains(0.0)) {
>       out.push_back({Interval(lo, hi), false});
>     }
>     return;
>   }
>   // Below this width a piece that may hold several roots is given up as one enclosure. Roots
>   // that run together (a double or triple root) are met here: around them the polynomial is too
>   // flat to tell them apart, and a handful of such pieces covers the place.
>   const double tiny = 1e-6 * std::max(hi - lo, std::numeric_limits<double>::min());
>   constexpr int kBudget = 4000;
>   struct Piece {
>     double lo, hi;
>   };
>   std::vector<Piece> stack{{lo, hi}};
>   int work = 0;
>   while (!stack.empty()) {
>     const Piece piece = stack.back();
>     stack.pop_back();
>     const Interval x(piece.lo, piece.hi);
>     const Interval value = horner(c, x);
>     if (value.lo() > 0.0 || value.hi() < 0.0) {
>       continue;
>     }
>     if (++work > kBudget) {
>       // Too many pieces: whatever is left is handed out as it is. Still nothing is lost.
>       out.push_back({x, false});
>       for (std::size_t i = stack.size(); i-- > 0;) {
>         out.push_back({Interval(stack[i].lo, stack[i].hi), false});
>       }
>       return;
>     }
>     const Interval slope = horner_slope(c, x);
>     if (slope.lo() > 0.0 || slope.hi() < 0.0) {
>       // Rising or falling throughout: at most one root. The interval Newton step closes in on
>       // it, and a step that lands strictly inside proves that it exists.
>       Interval at = x;
>       bool proved = false;
>       bool empty = false;
>       for (int i = 0; i < 80; ++i) {
>         const Interval mid(at.mid());
>         const Interval step = mid - horner(c, mid) / horner_slope(c, at);
>         proved = proved || (step.lo() > at.lo() && step.hi() < at.hi());
>         const double before = at.hi() - at.lo();
>         if (!intersect(at, step)) {
>           empty = true;
>           break;
>         }
>         if (!(at.hi() - at.lo() < 0.5 * before)) {
>           break;
>         }
>       }
>       if (!empty) {
>         out.push_back({at, proved});
>       }
>       continue;
>     }
>     if (piece.hi - piece.lo <= tiny) {
>       out.push_back({x, false});
>       continue;
>     }
>     const double mid = x.mid();
>     stack.push_back({mid, piece.hi});
>     stack.push_back({piece.lo, mid});
>   }
> }
>
> bool ray_hits(const SurfaceGeom& g, const Vec3& p, const Vec3& d, std::vector<Interval>& t,
>               bool* starts_on) {
>   t.clear();
>   if (starts_on != nullptr) {
>     *starts_on = false;
>   }
>   const IVec3 o = local(g.frame, IVec3(p));
>   const IVec3 dw(d);
>   const IVec3 v{dot(dw, IVec3(g.frame.x)), dot(dw, IVec3(g.frame.y)), dot(dw, IVec3(g.frame.z))};
>   const Interval r(g.r);
>   switch (g.kind) {
>     case SurfaceKind::Plane: {
>       if (!(v.z.lo() > 0.0 || v.z.hi() < 0.0)) {
>         return false;
>       }
>       const Interval at = -o.z / v.z;
>       if (at.lo() > 0.0) {
>         t.push_back(at);
>         return true;
>       }
>       if (at.hi() < 0.0) {
>         return true;
>       }
>       if (starts_on == nullptr) {
>         return false;
>       }
>       *starts_on = true;
>       return true;
>     }
>     case SurfaceKind::Sphere:
>       return quadratic(sqr_norm(v), dot(o, v), sqr_norm(o) - sqr(r), t, starts_on);
>     case SurfaceKind::Cylinder:
>       return quadratic(sqr(v.x) + sqr(v.y), o.x * v.x + o.y * v.y, sqr(o.x) + sqr(o.y) - sqr(r), t,
>                        starts_on);
>     case SurfaceKind::Cone: {
>       // Both halves of the double cone answer the quadratic. Only the half whose radius
>       // r + k v is positive is the surface.
>       const Interval k(g.k);
>       const Interval w0 = r + k * o.z;
>       std::vector<Interval> both;
>       if (!quadratic(sqr(v.x) + sqr(v.y) - sqr(k * v.z), o.x * v.x + o.y * v.y - k * w0 * v.z,
>                      sqr(o.x) + sqr(o.y) - sqr(w0), both, starts_on)) {
>         return false;
>       }
>       for (const Interval& at : both) {
>         const Interval radius = w0 + k * v.z * at;
>         if (radius.lo() > 0.0) {
>           t.push_back(at);
>         } else if (!(radius.hi() < 0.0)) {
>           return false;
>         }
>       }
>       return true;
>     }
>     case SurfaceKind::Torus: {
>       // Measured from the point of the ray nearest to the centre, which keeps the numbers of
>       // the degree-four equation as small as they can be.
>       const double shift = -dot(o, v).mid();
>       const IVec3 s = o + Interval(shift) * v;
>       const Interval big2 = sqr(Interval(g.big));
>       const Interval a2 = sqr_norm(v);
>       const Interval n = dot(s, v);
>       const Interval m = sqr_norm(s);
>       const Interval gg = m + big2 - sqr(r);
>       const Interval four(4.0);
>       const Interval c[5] = {
>           sqr(gg) - four * big2 * (sqr(s.x) + sqr(s.y)),
>           four * n * gg - Interval(8.0) * big2 * (s.x * v.x + s.y * v.y),
>           four * sqr(n) + Interval(2.0) * a2 * gg - four * big2 * (sqr(v.x) + sqr(v.y)),
>           four * a2 * n,
>           sqr(a2),
>       };
>       // The torus lies inside a ball about its centre, and the ray is inside that ball only
>       // on a stretch around the nearest point.
>       const double ball = 1.01 * (g.big + g.r);
>       const double half = ball * ball - m.lo();
>       if (!(half > 0.0)) {
>         return true;
>       }
>       const double reach = 1.01 * std::sqrt(half) + 1e-6;
>       const double from = std::max(-reach, -shift);
>       if (!(from <= reach)) {
>         return true;
>       }
>       std::vector<Root> found;
>       roots(c, from, reach, found);
>       for (const Root& root : found) {
>         const Interval at = root.x + Interval(shift);
>         if (!root.simple || !(at.lo() > 0.0)) {
>           return false;
>         }
>         t.push_back(at);
>       }
>       return true;
>     }
>     default:
>       return false;
>   }
> }
>
> bool ray_may_meet(const Box3& b, const Vec3& p, const Vec3& d, double pad) {
>   double t0 = 0.0;
>   double t1 = kInf;
>   const double lo[3] = {b.lo.x - pad - p.x, b.lo.y - pad - p.y, b.lo.z - pad - p.z};
>   const double hi[3] = {b.hi.x + pad - p.x, b.hi.y + pad - p.y, b.hi.z + pad - p.z};
>   const double w[3] = {d.x, d.y, d.z};
>   for (int i = 0; i < 3; ++i) {
>     if (std::fabs(w[i]) < 1e-12) {
>       if (lo[i] > 0.0 || hi[i] < 0.0) {
>         return false;
>       }
>       continue;
>     }
>     const double a = lo[i] / w[i];
>     const double c = hi[i] / w[i];
>     t0 = std::max(t0, std::min(a, c));
>     t1 = std::min(t1, std::max(a, c));
>   }
>   return t0 <= t1 + pad;
> }
>
> }  // namespace fg::brep
> ```
<!-- context:end -->

## Connections
- [[Ends]] - `contains` [EXTRACTED]
- [[aim()]] - `contains` [EXTRACTED]
- [[aim_radial()]] - `contains` [EXTRACTED]
- [[algorithm]] - `imports` [EXTRACTED]
- [[box_of()_2]] - `contains` [EXTRACTED]
- [[cmath]] - `imports` [EXTRACTED]
- [[end_of()_1]] - `contains` [EXTRACTED]
- [[ends_of()]] - `contains` [EXTRACTED]
- [[extent()]] - `contains` [EXTRACTED]
- [[foot()_3]] - `contains` [EXTRACTED]
- [[from_frame()]] - `contains` [EXTRACTED]
- [[horner()]] - `contains` [EXTRACTED]
- [[horner_slope()]] - `contains` [EXTRACTED]
- [[intersect()_1]] - `contains` [EXTRACTED]
- [[kernel.h]] - `imports` [EXTRACTED]
- [[limits_1]] - `imports` [EXTRACTED]
- [[local()_1]] - `contains` [EXTRACTED]
- [[nearest_on()_1]] - `contains` [EXTRACTED]
- [[nearest_on_circle()]] - `contains` [EXTRACTED]
- [[nearest_on_ellipse()]] - `contains` [EXTRACTED]
- [[nearest_on_line()]] - `contains` [EXTRACTED]
- [[normal_at()]] - `contains` [EXTRACTED]
- [[offer_ends()]] - `contains` [EXTRACTED]
- [[on_stretch()]] - `contains` [EXTRACTED]
- [[point_at()_2]] - `contains` [EXTRACTED]
- [[prepare()_1]] - `contains` [EXTRACTED]
- [[quadratic()_1]] - `contains` [EXTRACTED]
- [[ray_hits()]] - `contains` [EXTRACTED]
- [[ray_may_meet()]] - `contains` [EXTRACTED]
- [[roots()]] - `contains` [EXTRACTED]
- [[start_of()]] - `contains` [EXTRACTED]
- [[stretch_box()]] - `contains` [EXTRACTED]
- [[turned()_2]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_322