---
source_file: "src/core/vec.cpp"
type: "code"
community: "Community 225"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_225
---

# vec.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [src/core/vec.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/src/core/vec.cpp) · 51 lines

Recent commits:

- 2026-12-11 · `0749edafe` · Linux: the build runs on GitHub and passes, with the engine's own length of (x, y)
- 2026-12-03 · `d081c52d2` · P1.1: core types, B-rep data model, byte sources

> [!abstract]- Full source (51 lines)
> ```cpp
> #include "fieldgeom/core/vec.h"
>
> #include <algorithm>
> #include <cmath>
> #include <iterator>
>
> namespace fg {
>
> Vec3 any_perpendicular(Vec3 d) {
>   const double ax = std::fabs(d.x);
>   const double ay = std::fabs(d.y);
>   const double az = std::fabs(d.z);
>   // Cross with the coordinate axis that d is least aligned with.
>   Vec3 e{1.0, 0.0, 0.0};
>   if (ay < ax && ay <= az) {
>     e = {0.0, 1.0, 0.0};
>   } else if (az < ax && az < ay) {
>     e = {0.0, 0.0, 1.0};
>   }
>   const Vec3 c = cross(d, e);
>   const double n = norm(c);
>   if (!(n > 0.0) || !std::isfinite(n)) return {1.0, 0.0, 0.0};
>   return c / n;
> }
>
> bool make_frame(Vec3 origin, Vec3 axis, Vec3 ref, Frame3& out, double& skew) {
>   if (!is_finite(origin) || !is_finite(axis) || !is_finite(ref)) return false;
>   const double na = norm(axis);
>   const double nr = norm(ref);
>   if (!(na > 0.0) || !(nr > 0.0) || !std::isfinite(na) || !std::isfinite(nr)) return false;
>   const Vec3 z = axis / na;
>   const Vec3 r = ref / nr;
>   const double c = dot(z, r);
>   const Vec3 xr = r - c * z;
>   const double nx = norm(xr);
>   // Parallel within rounding: there is no x direction to keep.
>   if (!(nx > 1e-12)) return false;
>   const Vec3 x = xr / nx;
>   out = {origin, x, cross(z, x), z};
>   skew = std::fabs(c);
>   return true;
> }
>
> double orthonormality_error(const Frame3& f) {
>   const double e[] = {std::fabs(norm(f.x) - 1.0), std::fabs(norm(f.y) - 1.0),
>                       std::fabs(norm(f.z) - 1.0), std::fabs(dot(f.x, f.y)),
>                       std::fabs(dot(f.y, f.z)),   std::fabs(dot(f.z, f.x))};
>   return *std::max_element(std::begin(e), std::end(e));
> }
>
> }  // namespace fg
> ```
<!-- context:end -->

## Connections
- [[One static library, fieldgeom, with sources grouped by module; the layering test, not separate targets, checks which module may include which]] - `references` [EXTRACTED]
- [[algorithm]] - `imports` [EXTRACTED]
- [[any_perpendicular()]] - `contains` [EXTRACTED]
- [[cmath]] - `imports` [EXTRACTED]
- [[iterator]] - `imports` [EXTRACTED]
- [[make_frame()]] - `contains` [EXTRACTED]
- [[orthonormality_error()]] - `contains` [EXTRACTED]
- [[vec.h]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_225