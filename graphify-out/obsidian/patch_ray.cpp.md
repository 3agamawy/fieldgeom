---
source_file: "src/brep/patch_ray.cpp"
type: "code"
community: "Community 185"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_185
---

# patch_ray.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [src/brep/patch_ray.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/patch_ray.cpp) · 281 lines

Recent commits:

- 2026-12-11 · `0749edafe` · Linux: the build runs on GitHub and passes, with the engine's own length of (x, y)
- 2026-12-08 · `71b6088db` · A solid whose surface passes through itself is read as one body

Opening comment:

```cpp
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
//
// Where a ray passes through a freeform face.
//
// Seen along the ray the surface is a map from its parameters (s, t) to a plane, and the ray is the
// point 0 of that plane. In the numerators of the patch, control points X - p w, the two
// coordinates across the ray are polynomials (A, B), and the ray passes through the surface where
// both are 0. The weights are positive and do not matter for that.
//
// Let M be the inverse of the derivative of (A, B) at the middle of a part, and F = M (A, B). Then
// G(x) = x - F(x) has the derivative 0 in the middle, and how far it is from 0 elsewhere follows
// from the differences of F's control values. Where it stays below some rho < 1 in the largest row
// sum, G brings any two places closer together by that factor. So the part has at most one place
// with F = 0. With x a place of the part and e = |F(x)|, that place lies within
// e rho / (1 - rho) of G(x), and it exists when all of that square lies in the part, because G maps
// the square into itself. A part where rho is too large is cut in two.
//
// A ray that touches the surface finds no such part, and is given up. So is one that comes within a
// margin of a side of a leaf: the faces of a file meet only up to its gaps, and a ray that slips
// between two of them must not be counted. Each leaf is therefore looked at a margin beyond its
// sides. A polynomial goes on there.
```

> [!abstract]- Full source (281 lines)
> ```cpp
> // Sign convention: NEGATIVE inside (union = min). Units: millimetres.
> //
> // Where a ray passes through a freeform face.
> //
> // Seen along the ray the surface is a map from its parameters (s, t) to a plane, and the ray is the
> // point 0 of that plane. In the numerators of the patch, control points X - p w, the two
> // coordinates across the ray are polynomials (A, B), and the ray passes through the surface where
> // both are 0. The weights are positive and do not matter for that.
> //
> // Let M be the inverse of the derivative of (A, B) at the middle of a part, and F = M (A, B). Then
> // G(x) = x - F(x) has the derivative 0 in the middle, and how far it is from 0 elsewhere follows
> // from the differences of F's control values. Where it stays below some rho < 1 in the largest row
> // sum, G brings any two places closer together by that factor. So the part has at most one place
> // with F = 0. With x a place of the part and e = |F(x)|, that place lies within
> // e rho / (1 - rho) of G(x), and it exists when all of that square lies in the part, because G maps
> // the square into itself. A part where rho is too large is cut in two.
> //
> // A ray that touches the surface finds no such part, and is given up. So is one that comes within a
> // margin of a side of a leaf: the faces of a file meet only up to its gaps, and a ray that slips
> // between two of them must not be counted. Each leaf is therefore looked at a margin beyond its
> // sides. A polynomial goes on there.
> #include <algorithm>
> #include <cmath>
> #include <limits>
> #include <vector>
>
> #include "fieldgeom/brep/patch.h"
> #include "patch_math.h"
>
> namespace fg::brep {
> namespace {
>
> constexpr double kInf = std::numeric_limits<double>::infinity();
> constexpr double kEps = 1.1102230246251565e-16;
>
> }  // namespace
>
> class PatchRay {
>  public:
>   PatchRay(const PatchFace& f, const Vec3& p, const Vec3& way, double margin)
>       : f_(f),
>         p_(p),
>         way_(way),
>         right_(any_perpendicular(way)),
>         up_(cross(way, right_)),
>         size_(static_cast<std::size_t>(f.surface_.size())),
>         err_(f.surface_.error +
>              64.0 * kEps * (1.0 + f.reach_ + std::fabs(p.x) + std::fabs(p.y) + std::fabs(p.z))),
>         margin_(margin + 4.0 * err_) {}
>
>   bool run(std::vector<PatchCrossing>& out) {
>     out.clear();
>     std::uint32_t stack[64];
>     int depth = 0;
>     if (!f_.nodes_.empty()) {
>       stack[depth++] = 0;
>     }
>     while (depth > 0) {
>       const PatchFace::Node& node = f_.nodes_[stack[--depth]];
>       if (!ray_may_meet(node.box, p_, way_, margin_)) {
>         continue;
>       }
>       if (node.child[0] == kNoIndex) {
>         for (std::uint32_t i = 0; i < node.count; ++i) {
>           const PatchFace::Leaf& l = f_.leaves_[node.first + i];
>           if (ray_may_meet(l.box, p_, way_, margin_) && !leaf(l, out)) {
>             return false;
>           }
>         }
>         continue;
>       }
>       stack[depth++] = node.child[1];
>       stack[depth++] = node.child[0];
>     }
>     return true;
>   }
>
>  private:
>   // A part of a leaf that was made larger by its collar, in shares of it.
>   struct Part {
>     double s0, s1, t0, t1;
>     int depth;
>   };
>   enum class Look { Nothing, Found, Unsure, Cut };
>   static constexpr int kDeepest = 44;
>   static constexpr int kMostParts = kDeepest + 4;
>
>   Control* room(int slot) const {
>     thread_local std::vector<Control> all;
>     const std::size_t needed = static_cast<std::size_t>(kMostParts + 2) * size_;
>     if (all.size() < needed) {
>       all.resize(needed);
>     }
>     return &all[static_cast<std::size_t>(slot) * size_];
>   }
>
>   bool leaf(const PatchFace::Leaf& l, std::vector<PatchCrossing>& out) {
>     const int du = f_.surface_.du;
>     const int dv = f_.surface_.dv;
>     // The control points as seen along the ray: to the right of it, above it, along it.
>     Control* c = room(0);
>     for (std::size_t i = 0; i < size_; ++i) {
>       const Control& q = f_.points_[l.first + i];
>       const Vec3 d{q.x - p_.x * q.w, q.y - p_.y * q.w, q.z - p_.z * q.w};
>       c[i] = {dot(d, right_), dot(d, up_), dot(d, way_), q.w};
>     }
>     // The margin as a share of the leaf.
>     double across[2] = {0.0, 0.0};
>     for (int i = 0; i < 9; ++i) {
>       const SurfacePoint q =
>           patch::divided(patch::evaluate(c, du, dv, 0.5 * (i % 3), 0.5 * (i / 3)));
>       across[0] += norm(q.u) / 9.0;
>       across[1] += norm(q.v) / 9.0;
>     }
>     double collar[2];
>     for (const int k : {0, 1}) {
>       collar[k] = across[k] > 0.0 ? std::clamp(2.0 * margin_ / across[k], 1e-9, 0.1) : 0.1;
>       patch::keep(c, du, dv, k, -collar[k], 1.0 + collar[k]);
>     }
>     Part parts[kMostParts];
>     parts[0] = {0.0, 1.0, 0.0, 1.0, 0};
>     int count = 1;
>     while (count > 0) {
>       const Part part = parts[--count];
>       c = room(count);
>       double at[2] = {0.0, 0.0};
>       PatchCrossing x;
>       switch (look(c, at, x)) {
>         case Look::Nothing:
>           continue;
>         case Look::Unsure:
>           return false;
>         case Look::Found: {
>           // Where in the leaf: from 0 to 1 without the collar.
>           const double s = part.s0 + at[0] * (part.s1 - part.s0);
>           const double t = part.t0 + at[1] * (part.t1 - part.t0);
>           const double in[2] = {s * (1.0 + 2.0 * collar[0]) - collar[0],
>                                 t * (1.0 + 2.0 * collar[1]) - collar[1]};
>           if (std::min(in[0], 1.0 - in[0]) < collar[0] ||
>               std::min(in[1], 1.0 - in[1]) < collar[1] || std::fabs(x.t) <= 4.0 * err_) {
>             return false;
>           }
>           if (x.t > 0.0) {
>             x.at = p_ + x.t * way_;
>             x.in = l.cut ? f_.inside(l.u0 + in[0] * (l.u1 - l.u0), l.v0 + in[1] * (l.v1 - l.v0))
>                          : Tri::Yes;
>             out.push_back(x);
>           }
>           continue;
>         }
>         case Look::Cut:
>           break;
>       }
>       if (part.depth >= kDeepest || --budget_ < 0) {
>         return false;
>       }
>       const int by = patch::longer(c, du, dv);
>       Part half[2] = {part, part};
>       ++half[0].depth;
>       ++half[1].depth;
>       if (by == 0) {
>         half[0].s1 = half[1].s0 = 0.5 * (part.s0 + part.s1);
>       } else {
>         half[0].t1 = half[1].t0 = 0.5 * (part.t0 + part.t1);
>       }
>       Control* low = room(kMostParts);
>       Control* high = room(kMostParts + 1);
>       patch::halve(c, du, dv, by, low, high);
>       for (const int k : {0, 1}) {
>         const Control* kept = k == 0 ? low : high;
>         std::copy(kept, kept + size_, room(count));
>         parts[count++] = half[k];
>       }
>     }
>     return true;
>   }
>
>   // Looks at one part. Found: `at` is the place in it, from 0 to 1, and x.t and x.side are set.
>   Look look(const Control* c, double* at, PatchCrossing& x) const {
>     const int du = f_.surface_.du;
>     const int dv = f_.surface_.dv;
>     const int row = dv + 1;
>     double most_w = 0.0;
>     double lo[2] = {kInf, kInf};
>     double hi[2] = {-kInf, -kInf};
>     double ahead = -kInf;
>     for (std::size_t i = 0; i < size_; ++i) {
>       lo[0] = std::min(lo[0], c[i].x);
>       hi[0] = std::max(hi[0], c[i].x);
>       lo[1] = std::min(lo[1], c[i].y);
>       hi[1] = std::max(hi[1], c[i].y);
>       ahead = std::max(ahead, c[i].z);
>       most_w = std::max(most_w, c[i].w);
>     }
>     const double off = err_ * most_w;
>     if (lo[0] > off || hi[0] < -off || lo[1] > off || hi[1] < -off || ahead < -off) {
>       return Look::Nothing;
>     }
>     const patch::Jet mid = patch::evaluate(c, du, dv, 0.5, 0.5);
>     const double det = mid.u.x * mid.v.y - mid.u.y * mid.v.x;
>     const double full = hypot2(mid.u.x, mid.u.y) * hypot2(mid.v.x, mid.v.y);
>     if (!(std::fabs(det) > 1e-7 * full)) {
>       return Look::Cut;
>     }
>     const double m[2][2] = {{mid.v.y / det, -mid.v.x / det}, {-mid.u.y / det, mid.u.x / det}};
>     const auto f = [&m](int k, const Control& q) { return m[k][0] * q.x + m[k][1] * q.y; };
>     // How far the derivative of F is from the unit matrix, entry by entry.
>     double far[2][2] = {{0.0, 0.0}, {0.0, 0.0}};
>     for (const int k : {0, 1}) {
>       for (int i = 0; i <= du; ++i) {
>         for (int j = 0; j <= dv; ++j) {
>           const double here = f(k, c[i * row + j]);
>           if (i < du) {
>             const double d = du * (f(k, c[(i + 1) * row + j]) - here) - (k == 0 ? 1.0 : 0.0);
>             far[k][0] = std::max(far[k][0], std::fabs(d));
>           }
>           if (j < dv) {
>             const double d = dv * (f(k, c[i * row + j + 1]) - here) - (k == 1 ? 1.0 : 0.0);
>             far[k][1] = std::max(far[k][1], std::fabs(d));
>           }
>         }
>       }
>     }
>     // What rounding can do to F anywhere on the part, and to its derivative.
>     const double loose = off * std::max(std::fabs(m[0][0]) + std::fabs(m[0][1]),
>                                         std::fabs(m[1][0]) + std::fabs(m[1][1]));
>     const double rho =
>         std::max(far[0][0] + far[0][1], far[1][0] + far[1][1]) + 4.0 * (du + dv) * loose;
>     if (!(rho < 0.5)) {
>       return Look::Cut;
>     }
>     double s = 0.5;
>     double t = 0.5;
>     bool sure = false;
>     for (int round = 0; round < 80; ++round) {
>       const patch::Jet jet = patch::evaluate(c, du, dv, s, t);
>       const double step[2] = {f(0, jet.at), f(1, jet.at)};
>       const double e = std::max(std::fabs(step[0]), std::fabs(step[1])) + loose;
>       const double s1 = s - step[0];
>       const double t1 = t - step[1];
>       const double within = e * rho / (1.0 - rho) + 2.0 * loose + 4.0 * kEps;
>       if (s1 + within < 0.0 || s1 - within > 1.0 || t1 + within < 0.0 || t1 - within > 1.0) {
>         return Look::Nothing;
>       }
>       sure = sure ||
>              (s1 - within > 0.0 && s1 + within < 1.0 && t1 - within > 0.0 && t1 + within < 1.0);
>       const double moved = std::fabs(s1 - s) + std::fabs(t1 - t);
>       s = std::clamp(s1, 0.0, 1.0);
>       t = std::clamp(t1, 0.0, 1.0);
>       if (moved < 1e-13 || moved <= 4.0 * loose) {
>         break;
>       }
>     }
>     if (!sure) {
>       return Look::Unsure;  // it is on a side of the part, as far as rounding can tell
>     }
>     const patch::Jet jet = patch::evaluate(c, du, dv, s, t);
>     at[0] = s;
>     at[1] = t;
>     x.t = jet.at.z / jet.at.w;
>     x.side = det > 0.0 ? 1 : -1;
>     return Look::Found;
>   }
>
>   const PatchFace& f_;
>   Vec3 p_;
>   Vec3 way_;
>   Vec3 right_;
>   Vec3 up_;
>   std::size_t size_;
>   double err_;
>   double margin_;
>   int budget_ = 4000;
> };
>
> bool PatchFace::crossings(const Vec3& p, const Vec3& way, double margin,
>                           std::vector<PatchCrossing>& out) const {
>   return PatchRay(*this, p, way, margin).run(out);
> }
>
> }  // namespace fg::brep
> ```
<!-- context:end -->

## Connections
- [[PatchFacecrossings()]] - `contains` [EXTRACTED]
- [[PatchRay]] - `contains` [EXTRACTED]
- [[algorithm]] - `imports` [EXTRACTED]
- [[cmath]] - `imports` [EXTRACTED]
- [[limits_1]] - `imports` [EXTRACTED]
- [[patch.h]] - `imports` [EXTRACTED]
- [[patch_math.h]] - `imports` [EXTRACTED]
- [[vector_155]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_185