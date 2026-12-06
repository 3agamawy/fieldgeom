---
source_file: "include/fieldgeom/prim/kernels.h"
type: "code"
community: "Fixture Generator Geometry"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Generator_Geometry
---

# kernels.h

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [include/fieldgeom/prim/kernels.h](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/prim/kernels.h) · 96 lines

Recent commits:

- 2026-12-05 · `1a50aae` · prim: the seven primitives (P2 criterion 2)

Opening comment:

```cpp
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
//
// The signed distance of each primitive, in the primitive's own frame. Each kernel is written once
// as a template over the scalar type S:
//   S = Interval  the reference: a point gives an interval that contains the exact distance, and a
//                 box of points gives one that contains the distance of every point in it;
//   S = double    plain values without a bound, for the later fast path.
// The formulas are exact distances on both sides, so the field changes by at most 1 per mm. They
// use only +, -, *, /, sqrt, abs, min and max, all of which are correctly rounded.
//
// Own frames and sizes:
//   plane     points with dot(n, p) <= d are inside; n need not be a unit vector
//   sphere    radius r, centre at the origin
//   box       half sizes hx, hy, hz, centre at the origin
//   cylinder  radius r, axis z, from z = -h to z = +h
//   capsule   radius r around the segment from (0, 0, -h) to (0, 0, +h)
//   cone      axis z, radius r1 at z = -h and r2 at z = +h; a radius of 0 gives a tip
//   torus     circle of radius R in the plane z = 0, tube radius r < R
```

> [!abstract]- Full source (96 lines)
> ```cpp
> // Sign convention: NEGATIVE inside (union = min). Units: millimetres.
> //
> // The signed distance of each primitive, in the primitive's own frame. Each kernel is written once
> // as a template over the scalar type S:
> //   S = Interval  the reference: a point gives an interval that contains the exact distance, and a
> //                 box of points gives one that contains the distance of every point in it;
> //   S = double    plain values without a bound, for the later fast path.
> // The formulas are exact distances on both sides, so the field changes by at most 1 per mm. They
> // use only +, -, *, /, sqrt, abs, min and max, all of which are correctly rounded.
> //
> // Own frames and sizes:
> //   plane     points with dot(n, p) <= d are inside; n need not be a unit vector
> //   sphere    radius r, centre at the origin
> //   box       half sizes hx, hy, hz, centre at the origin
> //   cylinder  radius r, axis z, from z = -h to z = +h
> //   capsule   radius r around the segment from (0, 0, -h) to (0, 0, +h)
> //   cone      axis z, radius r1 at z = -h and r2 at z = +h; a radius of 0 gives a tip
> //   torus     circle of radius R in the plane z = 0, tube radius r < R
> #pragma once
>
> #include "fieldgeom/core/interval.h"
>
> namespace fg::prim {
>
> // u with the sign of m: negative where m < 0, positive where m > 0. Where the sign of m is not
> // known the interval version returns both possibilities.
> inline double with_sign_of(double u, double m) { return m < 0.0 ? -u : u; }
> inline Interval with_sign_of(const Interval& u, const Interval& m) {
>   if (m.hi() < 0.0) {
>     return -u;
>   }
>   if (m.lo() > 0.0) {
>     return u;
>   }
>   return hull(-u, u);
> }
>
> template <class S>
> S plane_value(double nx, double ny, double nz, double d, const S& x, const S& y, const S& z) {
>   const S len = sqrt(sqr(S(nx)) + sqr(S(ny)) + sqr(S(nz)));
>   return (S(nx) * x + S(ny) * y + S(nz) * z - S(d)) / len;
> }
>
> template <class S>
> S sphere_value(double r, const S& x, const S& y, const S& z) {
>   return sqrt(sqr(x) + sqr(y) + sqr(z)) - S(r);
> }
>
> template <class S>
> S box_value(double hx, double hy, double hz, const S& x, const S& y, const S& z) {
>   const S zero(0.0);
>   const S qx = abs(x) - S(hx);
>   const S qy = abs(y) - S(hy);
>   const S qz = abs(z) - S(hz);
>   return sqrt(sqr(max(qx, zero)) + sqr(max(qy, zero)) + sqr(max(qz, zero))) +
>          min(max(qx, max(qy, qz)), zero);
> }
>
> template <class S>
> S cylinder_value(double r, double h, const S& x, const S& y, const S& z) {
>   const S zero(0.0);
>   const S dr = sqrt(sqr(x) + sqr(y)) - S(r);
>   const S dz = abs(z) - S(h);
>   return sqrt(sqr(max(dr, zero)) + sqr(max(dz, zero))) + min(max(dr, dz), zero);
> }
>
> template <class S>
> S capsule_value(double r, double h, const S& x, const S& y, const S& z) {
>   return sqrt(sqr(x) + sqr(y) + sqr(max(abs(z) - S(h), S(0.0)))) - S(r);
> }
>
> // In the half-plane (rho, z) the solid is the region between the axis, the two caps and the
> // slanted side from A = (r1, -h) to B = (r2, +h). The distance to the surface is the distance to
> // the nearest of those three segments; the sign comes from which side of them the point is on.
> template <class S>
> S cone_value(double r1, double r2, double h, const S& x, const S& y, const S& z) {
>   const S zero(0.0);
>   const S rho = sqrt(sqr(x) + sqr(y));
>   const S run = S(r2) - S(r1);   // B - A, radial part
>   const S rise = S(2.0) * S(h);  // B - A, axial part
>   const S a = rho - S(r1);       // P - A
>   const S b = z + S(h);
>   const S t = min(max((a * run + b * rise) / (sqr(run) + sqr(rise)), zero), S(1.0));
>   const S side = sqr(a - t * run) + sqr(b - t * rise);
>   const S bottom = sqr(max(a, zero)) + sqr(b);
>   const S top = sqr(max(rho - S(r2), zero)) + sqr(z - S(h));
>   const S inside = max(abs(z) - S(h), a * rise - b * run);  // negative inside
>   return with_sign_of(sqrt(min(side, min(bottom, top))), inside);
> }
>
> template <class S>
> S torus_value(double ring, double tube, const S& x, const S& y, const S& z) {
>   return sqrt(sqr(sqrt(sqr(x) + sqr(y)) - S(ring)) + sqr(z)) - S(tube);
> }
>
> }  // namespace fg::prim
> ```
<!-- context:end -->

## Connections
- [[box_value()]] - `contains` [EXTRACTED]
- [[capsule_value()]] - `contains` [EXTRACTED]
- [[cone_value()]] - `contains` [EXTRACTED]
- [[cylinder_value()]] - `contains` [EXTRACTED]
- [[interval.h]] - `imports` [EXTRACTED]
- [[plane_value()]] - `contains` [EXTRACTED]
- [[prim_test.cpp]] - `imports` [EXTRACTED]
- [[primitive.cpp]] - `imports` [EXTRACTED]
- [[scene_support.h]] - `imports` [EXTRACTED]
- [[sphere_value()]] - `contains` [EXTRACTED]
- [[torus_value()]] - `contains` [EXTRACTED]
- [[with_sign_of()]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Generator_Geometry