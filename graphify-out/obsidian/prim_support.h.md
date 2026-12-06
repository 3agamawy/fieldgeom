---
source_file: "tests/prim_support.h"
type: "code"
community: "Expected Face Loops"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Expected_Face_Loops
---

# prim_support.h

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [tests/prim_support.h](vscode://file/C:/Users/3agamawy/fieldgeom/tests/prim_support.h) · 200 lines

Recent commits:

- 2026-12-05 · `4d5efea3` · tests: the primitive test helpers move into a shared header

Opening comment:

```cpp
// Test helpers for the primitives: a set of sizes for every shape, seeded random points, each
// shape's own definition of "inside", and each surface as patches for brute-force searches.
// None of this uses the kernels' formulas, so it can check them.
```

> [!abstract]- Full source (200 lines)
> ```cpp
> // Test helpers for the primitives: a set of sizes for every shape, seeded random points, each
> // shape's own definition of "inside", and each surface as patches for brute-force searches.
> // None of this uses the kernels' formulas, so it can check them.
> #pragma once
>
> #include <algorithm>
> #include <cmath>
> #include <cstdint>
> #include <functional>
> #include <limits>
> #include <random>
> #include <string>
> #include <vector>
>
> #include "fieldgeom/prim/primitive.h"
>
> namespace fg::test {
>
> using fg::Box3;
> using fg::Interval;
> using fg::IVec3;
> using fg::Vec3;
> using fg::prim::Params;
> using fg::prim::Sample;
> using fg::prim::Shape;
>
> inline constexpr double kPi = 3.141592653589793;
>
> struct Case {
>   Shape shape;
>   Params k;
>   double size;  // roughly how far the surface reaches from the origin
> };
>
> inline std::vector<Case> cases() {
>   return {
>       {Shape::Plane, {0, 0, 1, 0}, 5}, {Shape::Plane, {1, 2, -2, 6}, 5},
>       {Shape::Sphere, {2.5}, 2.5},     {Shape::Box, {2, 3, 0.5}, 3},
>       {Shape::Cylinder, {1.5, 4}, 4},  {Shape::Cylinder, {10, 0.25}, 10},
>       {Shape::Capsule, {1, 3}, 4},     {Shape::Capsule, {2, 0}, 2},
>       {Shape::Cone, {3, 1, 2}, 3},     {Shape::Cone, {2, 0, 3}, 3},
>       {Shape::Cone, {0, 2.5, 1}, 2.5}, {Shape::Cone, {1.5, 1.5, 2}, 2},
>       {Shape::Torus, {5, 1.5}, 6.5},
>   };
> }
>
> inline std::string label(const Case& c) {
>   std::string s(fg::prim::name(c.shape));
>   for (int i = 0; i < fg::prim::param_count(c.shape); ++i) {
>     s += ' ' + std::to_string(c.k[static_cast<std::size_t>(i)]);
>   }
>   return s;
> }
>
> // 53 random bits: the same sequence on every compiler, unlike the standard distributions.
> inline double unit(std::mt19937_64& rng) {
>   return static_cast<double>(rng() >> 11) * (1.0 / 9007199254740992.0);
> }
> inline double between(std::mt19937_64& rng, double lo, double hi) {
>   return lo + (hi - lo) * unit(rng);
> }
> inline Vec3 random_point(std::mt19937_64& rng, double reach) {
>   return {between(rng, -reach, reach), between(rng, -reach, reach), between(rng, -reach, reach)};
> }
>
> inline Sample at(const Case& c, Vec3 p) { return fg::prim::eval(c.shape, c.k, IVec3(p)); }
> inline double width(const Interval& a) { return a.hi() - a.lo(); }
>
> // Query points all around a shape, and others a hair's breadth from its surface.
> inline std::vector<Vec3> query_points(const Case& c, std::mt19937_64& rng, int count) {
>   std::vector<Vec3> points;
>   for (int i = 0; i < count; ++i) {
>     const Vec3 p = random_point(rng, 1.5 * c.size);
>     points.push_back(p);
>     if (i % 4 == 0) {
>       points.push_back(at(c, p).closest.mid() + random_point(rng, 1e-6));
>     }
>   }
>   return points;
> }
>
> // Is p strictly inside, by the definition of the shape? Written without the kernels.
> inline bool inside(const Case& c, Vec3 p) {
>   const Params& k = c.k;
>   const double rho = std::hypot(p.x, p.y);
>   switch (c.shape) {
>     case Shape::Plane:
>       return k[0] * p.x + k[1] * p.y + k[2] * p.z < k[3];
>     case Shape::Sphere:
>       return fg::norm(p) < k[0];
>     case Shape::Box:
>       return std::fabs(p.x) < k[0] && std::fabs(p.y) < k[1] && std::fabs(p.z) < k[2];
>     case Shape::Cylinder:
>       return rho < k[0] && std::fabs(p.z) < k[1];
>     case Shape::Capsule:
>       return std::hypot(rho, p.z - std::clamp(p.z, -k[1], k[1])) < k[0];
>     case Shape::Cone:
>       return std::fabs(p.z) < k[2] && rho < k[0] + (p.z + k[2]) * (k[1] - k[0]) / (2.0 * k[2]);
>     case Shape::Torus:
>       return std::hypot(rho - k[0], p.z) < k[1];
>   }
>   return false;
> }
>
> // The surface as patches (u, v) in [0, 1]^2 -> point, for the brute-force search. lu and lv bound
> // the length of a patch along u and along v.
> struct Patch {
>   std::function<Vec3(double, double)> at;
>   double lu;
>   double lv;
> };
> inline Patch rect(Vec3 corner, Vec3 a, Vec3 b) {
>   return {[=](double u, double v) { return corner + u * a + v * b; }, fg::norm(a), fg::norm(b)};
> }
> // The segment from (r0, z0) to (r1, z1) in the half-plane (rho, z), turned around the z axis.
> inline Patch turned(double r0, double z0, double r1, double z1) {
>   return {[=](double u, double v) {
>             const double r = r0 + u * (r1 - r0);
>             return Vec3{r * std::cos(2 * kPi * v), r * std::sin(2 * kPi * v), z0 + u * (z1 - z0)};
>           },
>           std::hypot(r1 - r0, z1 - z0), 2 * kPi * std::max(r0, r1)};
> }
> // The part of a sphere around (0, 0, zc) between two angles measured from +z.
> inline Patch ball(double r, double zc, double from, double to) {
>   return {[=](double u, double v) {
>             const double t = from + u * (to - from);
>             return Vec3{r * std::sin(t) * std::cos(2 * kPi * v),
>                         r * std::sin(t) * std::sin(2 * kPi * v), zc + r * std::cos(t)};
>           },
>           r * std::fabs(to - from), 2 * kPi * r};
> }
> inline std::vector<Patch> patches(const Case& c) {
>   const Params& k = c.k;
>   switch (c.shape) {
>     case Shape::Plane:
>       return {};
>     case Shape::Sphere:
>       return {ball(k[0], 0, 0, kPi)};
>     case Shape::Box: {
>       std::vector<Patch> out;
>       const double h[3] = {k[0], k[1], k[2]};
>       for (int axis = 0; axis < 3; ++axis) {
>         for (double side : {-1.0, 1.0}) {
>           double o[3] = {-h[0], -h[1], -h[2]};
>           double a[3] = {0, 0, 0};
>           double b[3] = {0, 0, 0};
>           o[axis] = side * h[axis];
>           a[(axis + 1) % 3] = 2 * h[(axis + 1) % 3];
>           b[(axis + 2) % 3] = 2 * h[(axis + 2) % 3];
>           out.push_back(rect({o[0], o[1], o[2]}, {a[0], a[1], a[2]}, {b[0], b[1], b[2]}));
>         }
>       }
>       return out;
>     }
>     case Shape::Cylinder:
>       return {turned(k[0], -k[1], k[0], k[1]), turned(0, -k[1], k[0], -k[1]),
>               turned(0, k[1], k[0], k[1])};
>     case Shape::Capsule:
>       return {turned(k[0], -k[1], k[0], k[1]), ball(k[0], k[1], 0, kPi / 2),
>               ball(k[0], -k[1], kPi / 2, kPi)};
>     case Shape::Cone:
>       return {turned(k[0], -k[2], k[1], k[2]), turned(0, -k[2], k[0], -k[2]),
>               turned(0, k[2], k[1], k[2])};
>     case Shape::Torus:
>       return {{[=](double u, double v) {
>                  const double r = k[0] + k[1] * std::cos(2 * kPi * u);
>                  return Vec3{r * std::cos(2 * kPi * v), r * std::sin(2 * kPi * v),
>                              k[1] * std::sin(2 * kPi * u)};
>                },
>                2 * kPi * k[1], 2 * kPi * (k[0] + k[1])}};
>   }
>   return {};
> }
>
> // Points on the surface, and a distance within which every surface point has one of them.
> struct Cloud {
>   std::vector<Vec3> points;
>   double cover = 0.0;
> };
> inline Cloud sample_surface(const Case& c, int n) {
>   Cloud cloud;
>   for (const Patch& patch : patches(c)) {
>     for (int i = 0; i <= n; ++i) {
>       for (int j = 0; j <= n; ++j) {
>         cloud.points.push_back(patch.at(i / static_cast<double>(n), j / static_cast<double>(n)));
>       }
>     }
>     cloud.cover = std::max(cloud.cover, 0.5 * std::hypot(patch.lu / n, patch.lv / n));
>   }
>   return cloud;
> }
> inline double nearest(const Cloud& cloud, Vec3 p) {
>   double best = std::numeric_limits<double>::infinity();
>   for (const Vec3& q : cloud.points) {
>     best = std::min(best, fg::dot(p - q, p - q));
>   }
>   return std::sqrt(best);
> }
>
> }  // namespace fg::test
> ```
<!-- context:end -->

## Connections
- [[Case]] - `contains` [EXTRACTED]
- [[Cloud]] - `contains` [EXTRACTED]
- [[Patch]] - `contains` [EXTRACTED]
- [[algorithm]] - `imports` [EXTRACTED]
- [[at()_1]] - `contains` [EXTRACTED]
- [[ball()]] - `contains` [EXTRACTED]
- [[between()]] - `contains` [EXTRACTED]
- [[cases()]] - `contains` [EXTRACTED]
- [[cmath]] - `imports` [EXTRACTED]
- [[cstdint]] - `imports` [EXTRACTED]
- [[functional]] - `imports` [EXTRACTED]
- [[inside()]] - `contains` [EXTRACTED]
- [[kernel_test.cpp]] - `imports` [EXTRACTED]
- [[label()]] - `contains` [EXTRACTED]
- [[limits]] - `imports` [EXTRACTED]
- [[nearest()]] - `contains` [EXTRACTED]
- [[patches()]] - `contains` [EXTRACTED]
- [[prim_test.cpp]] - `imports` [EXTRACTED]
- [[primitive.h]] - `imports` [EXTRACTED]
- [[query_points()]] - `contains` [EXTRACTED]
- [[random]] - `imports` [EXTRACTED]
- [[random_point()]] - `contains` [EXTRACTED]
- [[rect()]] - `contains` [EXTRACTED]
- [[sample_surface()]] - `contains` [EXTRACTED]
- [[scene_support.h]] - `imports` [EXTRACTED]
- [[string_64]] - `imports` [EXTRACTED]
- [[turned()]] - `contains` [EXTRACTED]
- [[unit()]] - `contains` [EXTRACTED]
- [[vector_66]] - `imports` [EXTRACTED]
- [[width()]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Expected_Face_Loops