---
source_file: "src/boundary/curves.cpp"
type: "code"
community: "Community 20"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_20
---

# curves.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [src/boundary/curves.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/src/boundary/curves.cpp) · 832 lines

Recent commits:

- 2026-12-11 · `0749edafe` · Linux: the build runs on GitHub and passes, with the engine's own length of (x, y)
- 2026-12-07 · `eea70728e` · Boundary: the faces, edges and corners of a designed part

Opening comment:

```cpp
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
//
// Where two surfaces of a design meet. Surfaces that share an axis meet in circles, found from
// their outlines in the half plane through that axis. Lines, circles and ellipses are exact. Any
// other curve is followed step by step and stored as cubic pieces within kFit of both surfaces.
```

> [!abstract]- Full source (832 lines)
> ```cpp
> // Sign convention: NEGATIVE inside (union = min). Units: millimetres.
> //
> // Where two surfaces of a design meet. Surfaces that share an axis meet in circles, found from
> // their outlines in the half plane through that axis. Lines, circles and ellipses are exact. Any
> // other curve is followed step by step and stored as cubic pieces within kFit of both surfaces.
> #include "curves.h"
>
> #include <algorithm>
> #include <array>
> #include <cmath>
> #include <cstdio>
>
> namespace fg::boundary {
>
> using brep::CurveKind;
> using brep::SurfaceKind;
>
> namespace {
>
> constexpr double kFar = 1e30;
> // Surfaces that come this close without crossing are taken to touch, as a fillet touches a wall.
> constexpr double kTouch = 1e-8;
>
> double ring(const Vec3& l) { return std::sqrt(l.x * l.x + l.y * l.y); }
> Vec3 size_of(const Box3& b) { return b.hi - b.lo; }
> Box3 grown(const Box3& b, double by) { return {b.lo - Vec3{by, by, by}, b.hi + Vec3{by, by, by}}; }
> bool holds(const Box3& b, const Vec3& p) {
>   return p.x >= b.lo.x && p.x <= b.hi.x && p.y >= b.lo.y && p.y <= b.hi.y && p.z >= b.lo.z &&
>          p.z <= b.hi.z;
> }
> bool parallel(const Vec3& a, const Vec3& b) { return norm(cross(a, b)) < kSame; }
>
> // ------------------------------------------------------------------ outlines around one axis
> // The surface in the half plane through the axis, as (distance from the axis, height): a straight
> // line or a circle.
> struct Outline {
>   bool round = false;
>   double p = 0.0, z = 0.0;    // a point of the line, or the centre
>   double dp = 0.0, dz = 0.0;  // line: its direction, length 1
>   double r = 0.0;
> };
> struct Flat {
>   double p = 0.0, z = 0.0;
> };
>
> bool outline(const Carrier& c, const Frame3& axis, Outline& out) {
>   const Vec3 l = to_local(axis, c.f.origin);
>   out = Outline{};
>   out.z = l.z;
>   if (c.kind == SurfaceKind::Plane) {
>     out.dp = 1.0;
>     return parallel(c.f.z, axis.z);
>   }
>   if (ring(l) > kSame || (c.kind != SurfaceKind::Sphere && !parallel(c.f.z, axis.z))) {
>     return false;
>   }
>   if (c.kind == SurfaceKind::Sphere || c.kind == SurfaceKind::Torus) {
>     out.round = true;
>     out.p = c.big;
>     out.r = c.r;
>     return true;
>   }
>   const double len = std::sqrt(1.0 + c.k * c.k);  // a cylinder is a cone that does not grow
>   out.p = c.r;
>   out.dp = c.k / len;
>   out.dz = (dot(c.f.z, axis.z) > 0.0 ? 1.0 : -1.0) / len;
>   return true;
> }
>
> void meet_flat(const Outline& a, const Outline& b, std::vector<Flat>& out) {
>   if (a.round && !b.round) {
>     meet_flat(b, a, out);
>     return;
>   }
>   if (!a.round && !b.round) {
>     const double det = a.dp * b.dz - a.dz * b.dp;
>     if (std::fabs(det) > kSame) {
>       const double t = ((b.p - a.p) * b.dz - (b.z - a.z) * b.dp) / det;
>       out.push_back({a.p + t * a.dp, a.z + t * a.dz});
>     }
>     return;
>   }
>   const double wp = b.p - a.p;
>   const double wz = b.z - a.z;
>   if (!a.round) {
>     const double t = wp * a.dp + wz * a.dz;
>     const Flat foot{a.p + t * a.dp, a.z + t * a.dz};
>     const double h = hypot2(b.p - foot.p, b.z - foot.z);
>     if (h > b.r + kTouch) return;
>     if (h > b.r - kTouch) {
>       out.push_back(foot);
>       return;
>     }
>     const double s = std::sqrt(b.r * b.r - h * h);
>     out.push_back({foot.p + s * a.dp, foot.z + s * a.dz});
>     out.push_back({foot.p - s * a.dp, foot.z - s * a.dz});
>     return;
>   }
>   const double d = hypot2(wp, wz);
>   const double apart = std::fabs(a.r - b.r);
>   if (d < kSame || d > a.r + b.r + kTouch || d < apart - kTouch) return;
>   const double up = wp / d;
>   const double uz = wz / d;
>   if (d > a.r + b.r - kTouch || d < apart + kTouch) {
>     const double r = d > a.r + b.r - kTouch || a.r > b.r ? a.r : -a.r;
>     out.push_back({a.p + r * up, a.z + r * uz});
>     return;
>   }
>   const double x = (d * d + a.r * a.r - b.r * b.r) / (2.0 * d);
>   const double h = std::sqrt(std::max(0.0, a.r * a.r - x * x));
>   out.push_back({a.p + x * up - h * uz, a.z + x * uz + h * up});
>   out.push_back({a.p + x * up + h * uz, a.z + x * uz - h * up});
> }
>
> // ------------------------------------------------------------------------- exact curves
> void add_line(const Vec3& p, const Vec3& direction, const Box3& where, std::vector<Curve>& out,
>               double from = -kFar) {
>   Curve k;
>   k.kind = CurveKind::Line;
>   k.f = frame_about(p, direction);
>   std::swap(k.f.x, k.f.z);  // a line runs along x
>   k.f.y = cross(k.f.z, k.f.x);
>   k.closed = false;
>   k.lo = from;
>   k.hi = kFar;
>   const Box3 box = grown(where, 0.01);
>   const double o[3] = {p.x, p.y, p.z};
>   const double d[3] = {k.f.x.x, k.f.x.y, k.f.x.z};
>   const double lo[3] = {box.lo.x, box.lo.y, box.lo.z};
>   const double hi[3] = {box.hi.x, box.hi.y, box.hi.z};
>   for (int i = 0; i < 3; ++i) {
>     if (std::fabs(d[i]) < 1e-12) {
>       if (o[i] < lo[i] || o[i] > hi[i]) return;
>       continue;
>     }
>     const double t0 = (lo[i] - o[i]) / d[i];
>     const double t1 = (hi[i] - o[i]) / d[i];
>     k.lo = std::max(k.lo, std::min(t0, t1));
>     k.hi = std::min(k.hi, std::max(t0, t1));
>   }
>   if (k.hi > k.lo) out.push_back(k);
> }
>
> void add_round(CurveKind kind, const Frame3& f, double a, double b, const Box3& where,
>                std::vector<Curve>& out) {
>   Curve k;
>   k.kind = kind;
>   k.f = f;
>   k.a = a;
>   k.b = b;
>   if (holds(grown(where, std::max(a, b) + 0.01), f.origin)) out.push_back(k);
> }
>
> void plane_cylinder(const Carrier& p, const Carrier& c, const Box3& where,
>                     std::vector<Curve>& out) {
>   const double lean = dot(p.f.z, c.f.z);
>   const double h = dot(p.f.origin - c.f.origin, p.f.z);  // from the axis to the plane
>   if (std::fabs(lean) < kSame) {
>     if (std::fabs(h) > c.r + kTouch) return;
>     const Vec3 foot = c.f.origin + h * p.f.z;
>     if (std::fabs(h) > c.r - kTouch) {
>       add_line(foot, c.f.z, where, out);
>       return;
>     }
>     const Vec3 side = std::sqrt(c.r * c.r - h * h) * unit(cross(c.f.z, p.f.z));
>     add_line(foot + side, c.f.z, where, out);
>     add_line(foot - side, c.f.z, where, out);
>     return;
>   }
>   if (std::fabs(lean) < 1e-5) {
>     throw Refused{"a flat face and a round one are almost parallel near " + place(c.f.origin)};
>   }
>   Frame3 f;
>   f.origin = c.f.origin + (h / lean) * c.f.z;
>   f.z = p.f.z;
>   f.y = unit(cross(p.f.z, c.f.z));
>   f.x = cross(f.y, f.z);
>   add_round(CurveKind::Ellipse, f, c.r / std::fabs(lean), c.r, where, out);
> }
>
> // ------------------------------------------------------------------------- followed curves
> bool solve(const Vec3& a, const Vec3& b, const Vec3& c, const Vec3& rhs, Vec3& x) {
>   const double det = dot(a, cross(b, c));
>   if (std::fabs(det) < 1e-9) return false;
>   x = (rhs.x * cross(b, c) + rhs.y * cross(c, a) + rhs.z * cross(a, b)) / det;
>   return true;
> }
>
> // The point of both surfaces that lies in the plane through `from` across `t`.
> bool settle(const Carrier& a, const Carrier& b, const Vec3& from, const Vec3& t, Vec3& p) {
>   p = from;
>   for (int i = 0; i < 20; ++i) {
>     const double fa = value(a, p);
>     const double fb = value(b, p);
>     Vec3 step;
>     if (!solve(normal(a, p), normal(b, p), t, {-fa, -fb, dot(t, from - p)}, step)) return false;
>     p = p + step;
>     if (norm(step) < 1e-13 * (1.0 + norm(p))) return true;
>   }
>   return std::fabs(value(a, p)) < 1e-11 && std::fabs(value(b, p)) < 1e-11;
> }
>
> // Where two surfaces touch, a curve in which they also cross runs through itself, like the middle
> // of an 8. Looks for such a place near p: a point of both surfaces where they have one normal.
> bool touching_point(const Carrier& a, const Carrier& b, Vec3& p) {
>   const auto miss = [&](const Vec3& q) {
>     const Vec3 n = cross(normal(a, q), normal(b, q));
>     const double r = std::min({roundness(a, q), roundness(b, q), 1e3});
>     return std::array<double, 5>{value(a, q), value(b, q), r * n.x, r * n.y, r * n.z};
>   };
>   for (int i = 0; i < 30; ++i) {
>     const double e = 1e-5 * std::min({roundness(a, p), roundness(b, p), 1.0});
>     const std::array<double, 5> f = miss(p);
>     const Vec3 axes[3] = {{1.0, 0.0, 0.0}, {0.0, 1.0, 0.0}, {0.0, 0.0, 1.0}};
>     double m[3][3] = {};
>     double g[3] = {};
>     double d[3][5];
>     for (int x = 0; x < 3; ++x) {
>       const std::array<double, 5> hi = miss(p + e * axes[x]);
>       const std::array<double, 5> lo = miss(p - e * axes[x]);
>       for (std::size_t k = 0; k < 5; ++k) d[x][k] = (hi[k] - lo[k]) / (2.0 * e);
>     }
>     for (int x = 0; x < 3; ++x) {
>       for (std::size_t k = 0; k < 5; ++k) g[x] -= d[x][k] * f[k];
>       for (int y = 0; y < 3; ++y) {
>         for (std::size_t k = 0; k < 5; ++k) m[x][y] += d[x][k] * d[y][k];
>       }
>     }
>     Vec3 step;
>     if (!solve({m[0][0], m[0][1], m[0][2]}, {m[1][0], m[1][1], m[1][2]},
>                {m[2][0], m[2][1], m[2][2]}, {g[0], g[1], g[2]}, step)) {
>       return false;
>     }
>     p = p + step;
>     if (norm(step) < 1e-11 * (1.0 + norm(p))) {
>       const std::array<double, 5> left = miss(p);
>       return std::fabs(left[0]) < kTouch && std::fabs(left[1]) < kTouch &&
>              std::fabs(left[2]) + std::fabs(left[3]) + std::fabs(left[4]) < 1e-6;
>     }
>   }
>   return false;
> }
>
> struct Walk {
>   std::vector<Vec3> points;
>   std::vector<Vec3> ways;
>   bool closed = false;
> };
>
> // Follows the curve until it leaves the box, comes back to its start, or reaches a place where
> // the surfaces touch.
> Walk follow(const Carrier& a, const Carrier& b, const Vec3& start, double sense, double share,
>             const Box3& where) {
>   const auto across = [&](const Vec3& p) { return cross(normal(a, p), normal(b, p)); };
>   Walk w;
>   w.points.push_back(start);
>   w.ways.push_back(sense * unit(across(start)));
>   const double most = 0.05 * std::max(norm(size_of(where)), 1e-3);
>   for (int i = 0; i < 40000; ++i) {
>     const Vec3 p = w.points.back();
>     const Vec3 t = w.ways.back();
>     double h = std::min(share * std::min(roundness(a, p), roundness(b, p)), most);
>     if (norm(across(p + h * t)) < 0.3) {  // the surfaces are close to touching somewhere near
>       for (const double ahead : {0.5, 1.0, 2.0}) {
>         Vec3 x = p + (ahead * h) * t;
>         if (!touching_point(a, b, x) || norm(x - p) > 2.0 * h || norm(x - p) < 1e-9 ||
>             dot(x - p, t) < 0.9 * norm(x - p)) {
>           continue;
>         }
>         const Vec3 c = unit(x - p);
>         w.points.push_back(x);
>         w.ways.push_back(2.0 * dot(c, t) * c - t);
>         return w;
>       }
>     }
>     Vec3 q;
>     Vec3 u;
>     for (int tries = 0;; ++tries, h *= 0.5) {
>       if (tries == 20) throw Refused{"an edge cannot be followed near " + place(p)};
>       if (!settle(a, b, p + h * t, t, q) || norm(q - p) > 1.5 * h) continue;
>       u = across(q);
>       if (norm(u) < 1e-3) {
>         throw Refused{"two surfaces touch, or almost touch, where they also cross, near " +
>                       place(q)};
>       }
>       u = sense * unit(u);
>       if (dot(u, t) > std::cos(2.0 * share)) break;
>     }
>     if (i > 2 && dot(start - p, t) > 0.0 && dot(start - q, u) <= 1e-9 * h &&
>         norm(start - p) < 1.5 * h && dot(w.ways.front(), t) > 0.0) {
>       if (norm(start - p) < 0.3 * norm(q - p)) {  // no tiny last piece
>         w.points.pop_back();
>         w.ways.pop_back();
>       }
>       w.points.push_back(start);
>       w.ways.push_back(w.ways.front());
>       w.closed = true;
>       return w;
>     }
>     w.points.push_back(q);
>     w.ways.push_back(u);
>     if (!holds(where, q)) return w;
>   }
>   throw Refused{"an edge does not end near " + place(start)};
> }
>
> double to_chord(const Vec3& a, const Vec3& b, const Vec3& p) {
>   const Vec3 d = b - a;
>   const double t = std::clamp(dot(p - a, d) / std::max(dot(d, d), 1e-300), 0.0, 1.0);
>   return norm(p - a - t * d);
> }
>
> // Cubic pieces through the points of the walk. False when one is too far from a surface.
> bool fit(const Carrier& a, const Carrier& b, const Walk& w, Curve& k) {
>   k = Curve{};
>   k.kind = CurveKind::BSpline;
>   k.closed = w.closed;
>   k.hi = static_cast<double>(w.points.size() - 1);
>   k.a = kFar;
>   k.bezier.push_back(w.points[0]);
>   for (std::size_t i = 1; i < w.points.size(); ++i) {
>     const Vec3 p = w.points[i - 1];
>     const Vec3 q = w.points[i];
>     const double turn = std::acos(std::clamp(dot(w.ways[i - 1], w.ways[i]), -1.0, 1.0));
>     const double c = std::cos(0.25 * turn);
>     const double arm = norm(q - p) / (3.0 * c * c);
>     k.bezier.push_back(p + arm * w.ways[i - 1]);
>     k.bezier.push_back(q - arm * w.ways[i]);
>     k.bezier.push_back(q);
>     k.a = std::min({k.a, roundness(a, q), roundness(b, q), norm(q - p) / std::max(turn, 1e-9)});
>     for (const double u : {0.2, 0.5, 0.8}) {
>       const Vec3 m = k.at(static_cast<double>(i - 1) + u);
>       if (std::max(std::fabs(value(a, m)), std::fabs(value(b, m))) > 0.5 * kFit) return false;
>     }
>   }
>   return true;
> }
>
> // A pipe that runs straight on from a bent one of the same size, as the rounded floor of a pocket
> // does at its corners. The two touch along the circle where one goes over into the other. They
> // also cross, in a curve that runs through the circle's two ends across the bend. It is given in
> // two halves, because the surfaces swap sides there. False when they do not lie like that.
> bool pipe_and_bend(const Carrier& pipe, const Carrier& bend, const Box3& where,
>                    std::vector<Curve>& out) {
>   const Vec3 l = to_local(pipe.f, bend.f.origin);
>   if (std::fabs(pipe.r - bend.r) > kSame || std::fabs(ring(l) - bend.big) > kSame ||
>       std::fabs(dot(pipe.f.z, bend.f.z)) > kSame) {
>     return false;
>   }
>   const Vec3 foot = pipe.f.origin + l.z * pipe.f.z;
>   const Vec3 in = unit(bend.f.origin - foot);
>   if (std::fabs(dot(in, bend.f.z)) > kSame) return false;
>   add_round(CurveKind::Circle, frame_about(foot, pipe.f.z), pipe.r, pipe.r, where, out);
>   const double r = pipe.r;
>   const double far = 2.0 * std::sqrt(bend.big * r);
>   for (const double side : {1.0, -1.0}) {
>     Curve k;
>     Box3 box{foot, foot};
>     for (int n = 16;; n *= 2) {
>       if (n > 1024) throw Refused{"an edge cannot be fitted near " + place(foot)};
>       Walk w;
>       for (int i = 0; i <= n; ++i) {
>         const double s = std::sin(0.5 * kTurn * i / n);
>         const double c = std::cos(0.5 * kTurn * i / n);
>         const double q = std::sqrt(1.0 + s * s);
>         w.points.push_back(foot + (side * far * s) * pipe.f.z + (r * s * s) * in +
>                            (r * c * q) * bend.f.z);
>         w.ways.push_back(unit((side * far * c) * pipe.f.z + (2.0 * r * s * c) * in +
>                               (r * (s * c * c / q - s * q)) * bend.f.z));
>         box = hull(box, Box3{w.points.back(), w.points.back()});
>       }
>       if (fit(pipe, bend, w, k)) break;
>     }
>     const Box3 near = grown(where, 1e-3);
>     if (box.lo.x <= near.hi.x && near.lo.x <= box.hi.x && box.lo.y <= near.hi.y &&
>         near.lo.y <= box.hi.y && box.lo.z <= near.hi.z && near.lo.z <= box.hi.z) {
>       out.push_back(std::move(k));
>     }
>   }
>   return true;
> }
>
> // Every curve in which the two meet inside the box. Places to start from are found on a net of
> // lines and circles of the rounder surface.
> void followed(const Carrier& a, const Carrier& b, const Box3& box, std::vector<Curve>& out) {
>   const Vec3 middle = 0.5 * (box.lo + box.hi);
>   const Carrier& on = roundness(a, middle) < roundness(b, middle) ? a : b;
>   const Carrier& other = &on == &a ? b : a;
>   const Box3 where = grown(box, 1e-3 + 1e-3 * norm(size_of(box)));
>   std::vector<Curve> net;
>   const auto circle = [&](const Vec3& centre, const Vec3& z, double r) {
>     if (r > 1e-6) add_round(CurveKind::Circle, frame_about(centre, z), r, r, where, net);
>   };
>   const Frame3& f = on.f;
>   double low = kFar;
>   double high = -kFar;
>   for (int i = 0; i < 8; ++i) {
>     const Vec3 p{(i & 1) != 0 ? where.hi.x : where.lo.x, (i & 2) != 0 ? where.hi.y : where.lo.y,
>                  (i & 4) != 0 ? where.hi.z : where.lo.z};
>     low = std::min(low, dot(p - f.origin, f.z));
>     high = std::max(high, dot(p - f.origin, f.z));
>   }
>   for (int i = 0; i < 96; ++i) {
>     const double t = kTurn * (i + 0.3711) / 96.0;
>     const double u = (i + 0.4173) / 96.0;
>     const Vec3 side = std::cos(t) * f.x + std::sin(t) * f.y;
>     const double h = low + u * (high - low);
>     switch (on.kind) {
>       case SurfaceKind::Cylinder:
>         add_line(f.origin + on.r * side, f.z, where, net);
>         circle(f.origin + h * f.z, f.z, on.r);
>         break;
>       case SurfaceKind::Cone:
>         add_line(f.origin - (on.r / on.k) * f.z, f.z + on.k * side, where, net, 0.0);
>         circle(f.origin + h * f.z, f.z, on.r + on.k * h);
>         break;
>       case SurfaceKind::Sphere: {
>         const double up = on.r * (2.0 * u - 1.0);
>         circle(f.origin, side, on.r);
>         circle(f.origin + up * f.z, f.z, std::sqrt(on.r * on.r - up * up));
>         break;
>       }
>       case SurfaceKind::Torus:
>         circle(f.origin + on.big * side, cross(f.z, side), on.r);
>         circle(f.origin + on.r * std::sin(t) * f.z, f.z, on.big + on.r * std::cos(t));
>         break;
>       default:
>         break;  // two planes never come here
>     }
>   }
>   std::vector<Vec3> seeds;
>   std::vector<Split> hits;
>   for (const Curve& k : net) {
>     hits.clear();
>     crossings(k, k.lo, k.hi, other, hits);
>     for (const Split& s : hits) {
>       const Vec3 p = k.at(s.t);
>       if (s.slope > 1e-3 && holds(where, p)) seeds.push_back(p);
>     }
>   }
>   std::vector<char> done(seeds.size(), 0);
>   for (std::size_t i = 0; i < seeds.size(); ++i) {
>     if (done[i] != 0) continue;
>     Curve k;
>     Walk w;
>     double share = 0.32;
>     for (;; share *= 0.5) {
>       if (share < 0.004) throw Refused{"an edge cannot be fitted near " + place(seeds[i])};
>       w = follow(a, b, seeds[i], 1.0, share, where);
>       if (!w.closed) {
>         Walk back = follow(a, b, seeds[i], -1.0, share, where);
>         for (Vec3& t : back.ways) t = -t;
>         std::reverse(back.points.begin(), back.points.end());
>         std::reverse(back.ways.begin(), back.ways.end());
>         back.points.insert(back.points.end(), w.points.begin() + 1, w.points.end());
>         back.ways.insert(back.ways.end(), w.ways.begin() + 1, w.ways.end());
>         w = std::move(back);
>       }
>       if (fit(a, b, w, k)) break;
>     }
>     for (std::size_t j = i; j < seeds.size(); ++j) {
>       for (std::size_t n = 1; n < w.points.size() && done[j] == 0; ++n) {
>         const double chord = norm(w.points[n] - w.points[n - 1]);
>         if (to_chord(w.points[n - 1], w.points[n], seeds[j]) > 0.2 * chord) continue;
>         for (int part = 0; part < 8 && done[j] == 0; ++part) {
>           const double t = static_cast<double>(n - 1) + part / 8.0;
>           if (to_chord(k.at(t), k.at(t + 0.125), seeds[j]) <= 0.005 * chord) done[j] = 1;
>         }
>       }
>     }
>     out.push_back(std::move(k));
>   }
> }
>
> }  // namespace
>
> // ----------------------------------------------------------------------------- the basics
> std::string place(const Vec3& p) {
>   char text[96];
>   std::snprintf(text, sizeof text, "(%.4f, %.4f, %.4f)", p.x, p.y, p.z);
>   return text;
> }
>
> Vec3 unit(const Vec3& v) { return v / norm(v); }
>
> Frame3 frame_about(const Vec3& origin, const Vec3& z) {
>   Frame3 f;
>   f.origin = origin;
>   f.z = unit(z);
>   const double x = std::fabs(f.z.x);
>   const double y = std::fabs(f.z.y);
>   const double w = std::fabs(f.z.z);
>   const Vec3 least = x <= y && x <= w ? Vec3{1, 0, 0} : (y <= w ? Vec3{0, 1, 0} : Vec3{0, 0, 1});
>   f.x = unit(cross(least, f.z));
>   f.y = cross(f.z, f.x);
>   return f;
> }
>
> double value(const Carrier& c, const Vec3& p) {
>   const Vec3 l = to_local(c.f, p);
>   switch (c.kind) {
>     case SurfaceKind::Plane:
>       return l.z;
>     case SurfaceKind::Cylinder:
>       return ring(l) - c.r;
>     case SurfaceKind::Cone:
>       return (ring(l) - c.r - c.k * l.z) / std::sqrt(1.0 + c.k * c.k);
>     case SurfaceKind::Sphere:
>       return norm(l) - c.r;
>     default: {
>       const double w = ring(l) - c.big;
>       return std::sqrt(w * w + l.z * l.z) - c.r;
>     }
>   }
> }
>
> Vec3 normal(const Carrier& c, const Vec3& p) {
>   const Vec3 l = to_local(c.f, p);
>   const double ro = ring(l);
>   const Vec3 side = ro > 0.0 ? (l.x / ro) * c.f.x + (l.y / ro) * c.f.y : c.f.x;
>   switch (c.kind) {
>     case SurfaceKind::Plane:
>       return c.f.z;
>     case SurfaceKind::Cylinder:
>       return side;
>     case SurfaceKind::Cone:
>       return unit(side - c.k * c.f.z);
>     case SurfaceKind::Sphere:
>       return norm(l) > 0.0 ? unit(p - c.f.origin) : c.f.z;
>     default: {
>       const Vec3 n = (ro - c.big) * side + l.z * c.f.z;
>       return norm(n) > 0.0 ? unit(n) : c.f.z;
>     }
>   }
> }
>
> double roundness(const Carrier& c, const Vec3& p) {
>   switch (c.kind) {
>     case SurfaceKind::Plane:
>       return kFar;
>     case SurfaceKind::Cone:
>       return std::max(ring(to_local(c.f, p)) * std::sqrt(1.0 + c.k * c.k), 1e-4);
>     case SurfaceKind::Torus:
>       return std::min(c.r, c.big - c.r);
>     default:
>       return c.r;
>   }
> }
>
> bool same(const Carrier& a, const Carrier& b, double& sign) {
>   sign = 1.0;
>   if (a.kind != b.kind || std::fabs(a.r - b.r) > kSame || std::fabs(a.big - b.big) > kSame) {
>     // A cone may be written from another height, with another radius there.
>     if (a.kind != b.kind || a.kind != SurfaceKind::Cone) return false;
>   }
>   const Vec3 l = to_local(a.f, b.f.origin);
>   switch (a.kind) {
>     case SurfaceKind::Plane:
>       sign = dot(a.f.z, b.f.z) < 0.0 ? -1.0 : 1.0;
>       return parallel(a.f.z, b.f.z) && std::fabs(l.z) < kSame;
>     case SurfaceKind::Cylinder:
>       return parallel(a.f.z, b.f.z) && ring(l) < kSame;
>     case SurfaceKind::Cone:
>       return parallel(a.f.z, b.f.z) && dot(a.f.z, b.f.z) > 0.0 && ring(l) < kSame &&
>              std::fabs(a.k - b.k) < kSame && std::fabs(a.r + a.k * l.z - b.r) < kSame;
>     case SurfaceKind::Sphere:
>       return norm(l) < kSame;
>     default:
>       return norm(l) < kSame && parallel(a.f.z, b.f.z);
>   }
> }
>
> Vec3 Curve::at(double t) const {
>   if (kind == CurveKind::Line) return f.origin + t * f.x;
>   if (kind != CurveKind::BSpline) {
>     return f.origin + (a * std::cos(t)) * f.x + (b * std::sin(t)) * f.y;
>   }
>   const auto pieces = static_cast<double>(bezier.size() / 3);
>   const double i = std::clamp(std::floor(t), 0.0, pieces - 1.0);
>   const double u = t - i;
>   const double v = 1.0 - u;
>   const Vec3* const p = &bezier[3 * static_cast<std::size_t>(i)];
>   return (v * v * v) * p[0] + (3.0 * u * v * v) * p[1] + (3.0 * u * u * v) * p[2] +
>          (u * u * u) * p[3];
> }
>
> Vec3 Curve::along(double t) const {
>   if (kind == CurveKind::Line) return f.x;
>   if (kind != CurveKind::BSpline) return (-a * std::sin(t)) * f.x + (b * std::cos(t)) * f.y;
>   const auto pieces = static_cast<double>(bezier.size() / 3);
>   const double i = std::clamp(std::floor(t), 0.0, pieces - 1.0);
>   const double u = t - i;
>   const double v = 1.0 - u;
>   const Vec3* const p = &bezier[3 * static_cast<std::size_t>(i)];
>   return (3.0 * v * v) * (p[1] - p[0]) + (6.0 * u * v) * (p[2] - p[1]) +
>          (3.0 * u * u) * (p[3] - p[2]);
> }
>
> double Curve::speed() const {
>   if (kind == CurveKind::Line) return 1.0;
>   if (kind != CurveKind::BSpline) return std::max(a, b);
>   double most = 0.0;
>   for (std::size_t i = 1; i < bezier.size(); ++i) {
>     most = std::max(most, 3.0 * norm(bezier[i] - bezier[i - 1]));
>   }
>   return most;
> }
>
> double Curve::radius() const {
>   if (kind == CurveKind::Line) return kFar;
>   return kind == CurveKind::BSpline ? a : std::min(a * a / b, b * b / a);
> }
>
> void meet(const Carrier& first, const Carrier& second, const Box3& where, std::vector<Curve>& out) {
>   const bool turned = first.kind > second.kind;
>   const Carrier& a = turned ? second : first;
>   const Carrier& b = turned ? first : second;
>   if (b.kind == SurfaceKind::Plane) {
>     const Vec3 d = cross(a.f.z, b.f.z);
>     if (norm(d) < kSame) return;
>     if (norm(d) < 1e-6) {
>       throw Refused{"two flat faces are almost parallel near " + place(a.f.origin)};
>     }
>     // The point of both planes nearest to the middle of the box.
>     const Vec3 m = 0.5 * (where.lo + where.hi);
>     Vec3 step;
>     solve(a.f.z, b.f.z, unit(d), {-value(a, m), -value(b, m), 0.0}, step);
>     add_line(m + step, d, where, out);
>     return;
>   }
>   // Around one axis both surfaces are an outline that turns, and they meet in circles.
>   Frame3 axis = b.f;
>   if (b.kind == SurfaceKind::Sphere) {
>     if (a.kind == SurfaceKind::Sphere) {
>       if (norm(b.f.origin - a.f.origin) < kSame) return;
>       axis = frame_about(a.f.origin, b.f.origin - a.f.origin);
>     } else {
>       axis = a.kind == SurfaceKind::Plane ? frame_about(b.f.origin, a.f.z) : a.f;
>     }
>   }
>   Outline oa;
>   Outline ob;
>   if (outline(a, axis, oa) && outline(b, axis, ob)) {
>     std::vector<Flat> points;
>     meet_flat(oa, ob, points);
>     for (const Flat& p : points) {
>       Frame3 f = axis;
>       f.origin = axis.origin + p.z * axis.z;
>       if (p.p > 1e-6) add_round(CurveKind::Circle, f, p.p, p.p, where, out);
>     }
>     return;
>   }
>   if (a.kind == SurfaceKind::Plane && b.kind == SurfaceKind::Cylinder) {
>     plane_cylinder(a, b, where, out);
>     return;
>   }
>   if (a.kind == SurfaceKind::Plane && b.kind == SurfaceKind::Cone) {
>     const Vec3 tip = b.f.origin - (b.r / b.k) * b.f.z;
>     if (std::fabs(value(a, tip)) < kSame) {
>       const Vec3 n{dot(a.f.z, b.f.x), dot(a.f.z, b.f.y), dot(a.f.z, b.f.z)};
>       const double c = -n.z / (b.k * ring(n));
>       if (std::fabs(c) > 1.0 + kSame) return;  // only the tip itself
>       const double half = std::acos(std::clamp(c, -1.0, 1.0));
>       const double at = std::atan2(n.y, n.x);
>       for (const double t : {at + half, at - half}) {
>         add_line(tip, b.f.z + b.k * (std::cos(t) * b.f.x + std::sin(t) * b.f.y), where, out, 0.0);
>         if (half < 1e-7 || half > 0.5 * kTurn - 1e-7) break;  // the plane touches along one line
>       }
>       return;
>     }
>   }
>   if (a.kind == SurfaceKind::Plane && b.kind == SurfaceKind::Torus &&
>       std::fabs(dot(a.f.z, b.f.z)) < kSame && std::fabs(value(a, b.f.origin)) < kSame) {
>     const Vec3 side = unit(cross(a.f.z, b.f.z));
>     for (const double s : {1.0, -1.0}) {
>       add_round(CurveKind::Circle, frame_about(b.f.origin + (s * b.big) * side, a.f.z), b.r, b.r,
>                 where, out);
>     }
>     return;
>   }
>   if (a.kind == SurfaceKind::Cylinder && b.kind == SurfaceKind::Cylinder) {
>     const Vec3 l = to_local(a.f, b.f.origin);
>     if (parallel(a.f.z, b.f.z)) {
>       Outline ca;
>       Outline cb;
>       ca.round = cb.round = true;
>       ca.r = a.r;
>       cb.r = b.r;
>       cb.p = l.x;
>       cb.z = l.y;
>       std::vector<Flat> points;
>       meet_flat(ca, cb, points);
>       for (const Flat& p : points) {
>         add_line(a.f.origin + p.p * a.f.x + p.z * a.f.y, a.f.z, where, out);
>       }
>       return;
>     }
>     const Vec3 up = cross(a.f.z, b.f.z);
>     if (std::fabs(a.r - b.r) < kSame && std::fabs(dot(b.f.origin - a.f.origin, unit(up))) < kSame) {
>       // Two pipes of one size whose axes cross meet in the two planes between the axes.
>       Vec3 step;
>       solve(cross(a.f.z, unit(up)), cross(b.f.z, unit(up)), unit(up),
>             {0.0, dot(b.f.origin - a.f.origin, cross(b.f.z, unit(up))), 0.0}, step);
>       for (const double s : {1.0, -1.0}) {
>         Carrier between;
>         between.f = frame_about(a.f.origin + step, a.f.z + s * b.f.z);
>         plane_cylinder(between, a, where, out);
>       }
>       return;
>     }
>   }
>   if (a.kind == SurfaceKind::Cylinder && b.kind == SurfaceKind::Torus &&
>       pipe_and_bend(a, b, where, out)) {
>     return;
>   }
>   followed(a, b, where, out);
> }
>
> bool common_point(const Carrier& a, const Carrier& b, const Carrier& c, Vec3& p) {
>   Vec3 q = p;
>   for (int i = 0; i < 20; ++i) {
>     Vec3 step;
>     if (!solve(normal(a, q), normal(b, q), normal(c, q), {-value(a, q), -value(b, q), -value(c, q)},
>                step)) {
>       return false;
>     }
>     q = q + step;
>     if (norm(q - p) > 1e-2) return false;
>     if (norm(step) < 1e-13 * (1.0 + norm(q))) {
>       p = q;
>       return true;
>     }
>   }
>   return false;
> }
>
> void crossings(const Curve& k, double lo, double hi, const Carrier& c, std::vector<Split>& out) {
>   const double speed = k.speed();
>   const double ends = 1e-8 / speed;
>   const double touch = k.kind == CurveKind::BSpline ? 3.0 * kFit : kTouch;
>   const std::size_t first = out.size();
>   const auto g = [&](double t) { return value(c, k.at(t)); };
>   const auto add = [&](double t) {
>     if (t < lo - ends || t > hi + ends) return;
>     const Vec3 d = k.along(t);
>     out.push_back(
>         {std::clamp(t, lo, hi), std::fabs(dot(normal(c, k.at(t)), d)) / std::max(norm(d), 1e-300)});
>   };
>   if (k.kind == CurveKind::Line && c.kind == SurfaceKind::Plane) {
>     const double slope = dot(k.f.x, c.f.z);
>     if (std::fabs(slope) > kSame) add(-value(c, k.f.origin) / slope);
>     return;
>   }
>   // On a short stretch the value is a parabola to within very little.
>   const auto local = [&](double t0, double t1) {
>     const double m = 0.5 * (t0 + t1);
>     const double h = 0.5 * (t1 - t0);
>     const double g0 = g(t0);
>     const double g1 = g(m);
>     const double g2 = g(t1);
>     const double qa = 0.5 * (g0 + g2) - g1;
>     const double qb = 0.5 * (g2 - g0);
>     if (std::fabs(qa) > 1e-13) {
>       // The turning point, made sharper on a tenth of the stretch.
>       double t = m - h * std::clamp(qb / (2.0 * qa), -2.0, 2.0);
>       for (const double part : {0.1, 0.03}) {
>         const double e = part * h;
>         const double a0 = g(t - e);
>         const double a1 = g(t);
>         const double a2 = g(t + e);
>         const double bend = a0 + a2 - 2.0 * a1;
>         if (std::fabs(bend) > 1e-15) t -= e * std::clamp(0.5 * (a2 - a0) / bend, -2.0, 2.0);
>       }
>       if (std::fabs(g(t)) <= touch && std::fabs(t - m) <= 2.0 * h) return;  // it only touches
>     }
>     const double disc = qb * qb - 4.0 * qa * g1;
>     if (disc < 0.0) return;
>     const double q = -0.5 * (qb + (qb < 0.0 ? -1.0 : 1.0) * std::sqrt(disc));
>     const double guess[2] = {std::fabs(qa) > 1e-300 ? q / qa : 9.0,
>                              std::fabs(q) > 1e-300 ? g1 / q : 9.0};
>     for (const double s : guess) {
>       if (!(std::fabs(s) <= 1.2)) continue;
>       double t = m + s * h;
>       for (int i = 0; i < 12; ++i) {
>         const double slope = dot(normal(c, k.at(t)), k.along(t));
>         if (std::fabs(slope) < 1e-14) break;
>         const double step = std::clamp(g(t) / slope, -h, h);
>         t -= step;
>         if (std::fabs(step) * speed < 1e-14) break;
>       }
>       if (t >= t0 - 0.01 * h && t <= t1 + 0.01 * h && std::fabs(g(t)) < 1e-9) add(t);
>     }
>   };
>   const auto search = [&](const auto& self, double t0, double t1, int depth) -> void {
>     const double m = 0.5 * (t0 + t1);
>     const Vec3 p = k.at(m);
>     const double reach = 0.5 * speed * (t1 - t0);
>     if (std::fabs(value(c, p)) > reach + 1e-7) return;
>     if (2.0 * reach <= 0.1 * std::min(k.radius(), roundness(c, p)) || depth > 44) {
>       local(t0, t1);
>       return;
>     }
>     self(self, t0, m, depth + 1);
>     self(self, m, t1, depth + 1);
>   };
>   // A fitted curve is searched piece by piece.
>   const int parts = k.kind == CurveKind::BSpline
>                         ? std::max(1, static_cast<int>(std::ceil(hi) - std::floor(lo)))
>                         : (k.kind == CurveKind::Line ? 1 : 3);
>   for (int i = 0; i < parts; ++i) {
>     const double t0 = k.kind == CurveKind::BSpline ? std::max(lo, std::floor(lo) + i)
>                                                    : lo + (hi - lo) * i / parts;
>     const double t1 = k.kind == CurveKind::BSpline ? std::min(hi, std::floor(lo) + i + 1.0)
>                                                    : lo + (hi - lo) * (i + 1) / parts;
>     if (t1 > t0) search(search, t0, t1, 0);
>   }
>   std::sort(out.begin() + static_cast<std::ptrdiff_t>(first), out.end(),
>             [](const Split& x, const Split& y) { return x.t < y.t; });
>   std::size_t kept = first;
>   for (std::size_t i = first; i < out.size(); ++i) {
>     const double near =
>         kept > first && std::max(out[i].slope, out[kept - 1].slope) < 1e-3 ? 2e-6 : 1e-8;
>     if (kept > first && (out[i].t - out[kept - 1].t) * speed <= near) {
>       if (out[i].slope > out[kept - 1].slope) out[kept - 1] = out[i];
>     } else {
>       out[kept++] = out[i];
>     }
>   }
>   out.resize(kept);
> }
>
> }  // namespace fg::boundary
> ```
<!-- context:end -->

## Connections
- [[dot-along()]] - `contains` [EXTRACTED]
- [[dot-at()_1]] - `contains` [EXTRACTED]
- [[dot-radius()]] - `contains` [EXTRACTED]
- [[dot-speed()]] - `contains` [EXTRACTED]
- [[Array_15]] - `imports` [EXTRACTED]
- [[Flat]] - `contains` [EXTRACTED]
- [[Outline]] - `contains` [EXTRACTED]
- [[Walk]] - `contains` [EXTRACTED]
- [[add_line()]] - `contains` [EXTRACTED]
- [[add_round()]] - `contains` [EXTRACTED]
- [[algorithm]] - `imports` [EXTRACTED]
- [[cmath]] - `imports` [EXTRACTED]
- [[common_point()]] - `contains` [EXTRACTED]
- [[crossings()]] - `contains` [EXTRACTED]
- [[cstdio]] - `imports` [EXTRACTED]
- [[curves.h]] - `imports` [EXTRACTED]
- [[fit()]] - `contains` [EXTRACTED]
- [[follow()_1]] - `contains` [EXTRACTED]
- [[followed()]] - `contains` [EXTRACTED]
- [[frame_about()]] - `contains` [EXTRACTED]
- [[grown()_1]] - `contains` [EXTRACTED]
- [[holds()]] - `contains` [EXTRACTED]
- [[meet()_1]] - `contains` [EXTRACTED]
- [[meet_flat()]] - `contains` [EXTRACTED]
- [[normal()]] - `contains` [EXTRACTED]
- [[outline()_1]] - `contains` [EXTRACTED]
- [[parallel()]] - `contains` [EXTRACTED]
- [[pipe_and_bend()]] - `contains` [EXTRACTED]
- [[place()_2]] - `contains` [EXTRACTED]
- [[plane_cylinder()]] - `contains` [EXTRACTED]
- [[ring()]] - `contains` [EXTRACTED]
- [[roundness()]] - `contains` [EXTRACTED]
- [[same()_2]] - `contains` [EXTRACTED]
- [[settle()_1]] - `contains` [EXTRACTED]
- [[size_of()]] - `contains` [EXTRACTED]
- [[solve()]] - `contains` [EXTRACTED]
- [[to_chord()]] - `contains` [EXTRACTED]
- [[touching_point()]] - `contains` [EXTRACTED]
- [[unit()_3]] - `contains` [EXTRACTED]
- [[value()]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_20