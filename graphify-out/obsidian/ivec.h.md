---
source_file: "include/fieldgeom/core/ivec.h"
type: "code"
community: "Community 185"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_185
---

# ivec.h

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [include/fieldgeom/core/ivec.h](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/core/ivec.h) · 161 lines

Recent commits:

- 2026-12-05 · `0ab36f315` · core: cross product of interval vectors
- 2026-12-05 · `f3657fada` · core: boxes, interval vectors and interval affine maps

Opening comment:

```cpp
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
//
// Boxes, interval vectors and interval affine maps. An IVec3 is a small box that is known to
// contain a point; an IAffine is a box of affine maps that is known to contain the one meant.
// Everything computed from them contains the exact result (see interval.h).
```

> [!abstract]- Full source (161 lines)
> ```cpp
> // Sign convention: NEGATIVE inside (union = min). Units: millimetres.
> //
> // Boxes, interval vectors and interval affine maps. An IVec3 is a small box that is known to
> // contain a point; an IAffine is a box of affine maps that is known to contain the one meant.
> // Everything computed from them contains the exact result (see interval.h).
> #pragma once
>
> #include <algorithm>
> #include <cmath>
> #include <limits>
>
> #include "fieldgeom/core/interval.h"
> #include "fieldgeom/core/vec.h"
>
> namespace fg {
>
> // An axis-aligned box. Empty when lo > hi in any coordinate.
> struct Box3 {
>   Vec3 lo{};
>   Vec3 hi{};
>   friend constexpr bool operator==(const Box3&, const Box3&) = default;
>
>   static constexpr Box3 everything() {
>     const double inf = std::numeric_limits<double>::infinity();
>     return {{-inf, -inf, -inf}, {inf, inf, inf}};
>   }
>   constexpr bool contains(Vec3 p) const {
>     return lo.x <= p.x && p.x <= hi.x && lo.y <= p.y && p.y <= hi.y && lo.z <= p.z && p.z <= hi.z;
>   }
>   constexpr bool is_finite() const {
>     const double inf = std::numeric_limits<double>::infinity();
>     return lo.x > -inf && lo.y > -inf && lo.z > -inf && hi.x < inf && hi.y < inf && hi.z < inf;
>   }
> };
> constexpr Box3 hull(const Box3& a, const Box3& b) {
>   return {{std::min(a.lo.x, b.lo.x), std::min(a.lo.y, b.lo.y), std::min(a.lo.z, b.lo.z)},
>           {std::max(a.hi.x, b.hi.x), std::max(a.hi.y, b.hi.y), std::max(a.hi.z, b.hi.z)}};
> }
>
> struct IVec3 {
>   Interval x;
>   Interval y;
>   Interval z;
>
>   constexpr IVec3() = default;
>   constexpr IVec3(Interval x_, Interval y_, Interval z_) : x(x_), y(y_), z(z_) {}
>   constexpr IVec3(Vec3 p) : x(p.x), y(p.y), z(p.z) {}  // NOLINT(google-explicit-constructor)
>   constexpr explicit IVec3(const Box3& b)
>       : x(b.lo.x, b.hi.x), y(b.lo.y, b.hi.y), z(b.lo.z, b.hi.z) {}
>
>   Vec3 mid() const { return {x.mid(), y.mid(), z.mid()}; }
>   constexpr Box3 box() const { return {{x.lo(), y.lo(), z.lo()}, {x.hi(), y.hi(), z.hi()}}; }
>   constexpr bool is_valid() const { return x.is_valid() && y.is_valid() && z.is_valid(); }
>   constexpr bool contains(Vec3 p) const {
>     return x.contains(p.x) && y.contains(p.y) && z.contains(p.z);
>   }
> };
>
> inline IVec3 operator+(const IVec3& a, const IVec3& b) { return {a.x + b.x, a.y + b.y, a.z + b.z}; }
> inline IVec3 operator-(const IVec3& a, const IVec3& b) { return {a.x - b.x, a.y - b.y, a.z - b.z}; }
> constexpr IVec3 operator-(const IVec3& a) { return {-a.x, -a.y, -a.z}; }
> inline IVec3 operator*(const Interval& s, const IVec3& a) { return {s * a.x, s * a.y, s * a.z}; }
> inline IVec3 operator*(const IVec3& a, const Interval& s) { return s * a; }
> inline Interval dot(const IVec3& a, const IVec3& b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
> inline IVec3 cross(const IVec3& a, const IVec3& b) {
>   return {a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x};
> }
> inline Interval sqr_norm(const IVec3& a) { return sqr(a.x) + sqr(a.y) + sqr(a.z); }
> inline Interval norm(const IVec3& a) { return sqrt(sqr_norm(a)); }
> constexpr IVec3 hull(const IVec3& a, const IVec3& b) {
>   return {hull(a.x, b.x), hull(a.y, b.y), hull(a.z, b.z)};
> }
> // Every coordinate widened by r >= 0 on both sides.
> inline IVec3 inflate(const IVec3& a, double r) {
>   const Interval e(-r, r);
>   return {a.x + e, a.y + e, a.z + e};
> }
> // A radius r such that every point of the box is within r of its mid().
> inline double rad(const IVec3& a) {
>   const Interval r =
>       sqrt(sqr(Interval(a.x.rad())) + sqr(Interval(a.y.rad())) + sqr(Interval(a.z.rad())));
>   return r.hi();
> }
> // The interval with both ends moved into [lo, hi]. Exact.
> constexpr Interval clamp(const Interval& a, double lo, double hi) {
>   return max(min(a, Interval(hi)), Interval(lo));
> }
> // The unit vector along v, for every v in the box: v / |v|. Returns false, leaving `out` alone,
> // when the box may contain the zero vector or is not finite, because then there is no direction.
> // The box is scaled by a power of two first, so tiny and huge vectors lose nothing.
> inline bool direction(const IVec3& v, IVec3& out) {
>   const double big = std::max({std::fabs(v.x.lo()), std::fabs(v.x.hi()), std::fabs(v.y.lo()),
>                                std::fabs(v.y.hi()), std::fabs(v.z.lo()), std::fabs(v.z.hi())});
>   if (!(big > 0.0) || !std::isfinite(big)) {
>     return false;
>   }
>   const IVec3 w = Interval(std::ldexp(1.0, -std::ilogb(big))) * v;
>   const Interval len = norm(w);
>   if (!(len.lo() > 0.0)) {
>     return false;
>   }
>   out = {w.x / len, w.y / len, w.z / len};
>   return true;
> }
>
> // The affine map p -> m p + c, known up to the widths of its entries.
> struct IAffine {
>   Interval m[3][3] = {{1.0, 0.0, 0.0}, {0.0, 1.0, 0.0}, {0.0, 0.0, 1.0}};
>   IVec3 c{};
>
>   IVec3 linear(const IVec3& v) const {
>     return {m[0][0] * v.x + m[0][1] * v.y + m[0][2] * v.z,
>             m[1][0] * v.x + m[1][1] * v.y + m[1][2] * v.z,
>             m[2][0] * v.x + m[2][1] * v.y + m[2][2] * v.z};
>   }
>   IVec3 transposed(const IVec3& v) const {
>     return {m[0][0] * v.x + m[1][0] * v.y + m[2][0] * v.z,
>             m[0][1] * v.x + m[1][1] * v.y + m[2][1] * v.z,
>             m[0][2] * v.x + m[1][2] * v.y + m[2][2] * v.z};
>   }
>   IVec3 apply(const IVec3& p) const { return linear(p) + c; }
> };
>
> // The map "world to the frame's own coordinates", exactly as the frame's numbers state it:
> // p -> (dot(p - origin, x), dot(p - origin, y), dot(p - origin, z)). The same as to_local().
> inline IAffine world_to_frame(const Frame3& f) {
>   IAffine a;
>   const Vec3 axes[3] = {f.x, f.y, f.z};
>   for (int i = 0; i < 3; ++i) {
>     a.m[i][0] = axes[i].x;
>     a.m[i][1] = axes[i].y;
>     a.m[i][2] = axes[i].z;
>   }
>   a.c = -a.linear(IVec3(f.origin));
>   return a;
> }
> // The map "first a, then b".
> inline IAffine then(const IAffine& a, const IAffine& b) {
>   IAffine r;
>   for (int i = 0; i < 3; ++i) {
>     for (int j = 0; j < 3; ++j) {
>       r.m[i][j] = b.m[i][0] * a.m[0][j] + b.m[i][1] * a.m[1][j] + b.m[i][2] * a.m[2][j];
>     }
>   }
>   r.c = b.linear(a.c) + b.c;
>   return r;
> }
> // The map "first a, then divide by s" (s > 0).
> inline IAffine then_divide(const IAffine& a, double s) {
>   IAffine r;
>   const Interval d(s);
>   for (int i = 0; i < 3; ++i) {
>     for (int j = 0; j < 3; ++j) {
>       r.m[i][j] = a.m[i][j] / d;
>     }
>   }
>   r.c = {a.c.x / d, a.c.y / d, a.c.z / d};
>   return r;
> }
>
> }  // namespace fg
> ```
<!-- context:end -->

## Connections
- [[Box3]] - `contains` [EXTRACTED]
- [[IAffine]] - `contains` [EXTRACTED]
- [[IVec3]] - `contains` [EXTRACTED]
- [[algorithm]] - `imports` [EXTRACTED]
- [[bezier.h]] - `imports` [EXTRACTED]
- [[brepmodel.h]] - `imports` [EXTRACTED]
- [[brick_engine.h]] - `imports` [EXTRACTED]
- [[brick_scene.h]] - `imports` [EXTRACTED]
- [[cells.h]] - `imports` [EXTRACTED]
- [[clamp()]] - `contains` [EXTRACTED]
- [[cmath]] - `imports` [EXTRACTED]
- [[core_test.cpp]] - `imports` [EXTRACTED]
- [[cross()_1]] - `contains` [EXTRACTED]
- [[curves.h]] - `imports` [EXTRACTED]
- [[direct.h]] - `imports` [EXTRACTED]
- [[direction()]] - `contains` [EXTRACTED]
- [[dot()_1]] - `contains` [EXTRACTED]
- [[evaluator.h]] - `imports` [EXTRACTED]
- [[face_set.h]] - `imports` [EXTRACTED]
- [[face_set_data.h]] - `imports` [EXTRACTED]
- [[frames.h]] - `imports` [EXTRACTED]
- [[hull()]] - `contains` [EXTRACTED]
- [[inflate()]] - `contains` [EXTRACTED]
- [[interval.h]] - `imports` [EXTRACTED]
- [[kernel.h]] - `imports` [EXTRACTED]
- [[limits_2]] - `imports` [EXTRACTED]
- [[norm()_1]] - `contains` [EXTRACTED]
- [[operator+()_1]] - `contains` [EXTRACTED]
- [[patch.h]] - `imports` [EXTRACTED]
- [[patch_pieces.h]] - `imports` [EXTRACTED]
- [[primitive.h]] - `imports` [EXTRACTED]
- [[profile.h]] - `imports` [EXTRACTED]
- [[program.h]] - `imports` [EXTRACTED]
- [[query.cpp]] - `imports` [EXTRACTED]
- [[rad()]] - `contains` [EXTRACTED]
- [[sqr_norm()]] - `contains` [EXTRACTED]
- [[sweep.h]] - `imports` [EXTRACTED]
- [[then()]] - `contains` [EXTRACTED]
- [[then_divide()]] - `contains` [EXTRACTED]
- [[vec.h]] - `imports` [EXTRACTED]
- [[witness.h]] - `imports` [EXTRACTED]
- [[world_to_frame()]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_185