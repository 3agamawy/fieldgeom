---
source_file: "src/sweep/profile.cpp"
type: "code"
community: "Community 40"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_40
---

# profile.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [src/sweep/profile.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/src/sweep/profile.cpp) · 130 lines

Recent commits:

- 2026-12-11 · `203cdb1b1` · Phase 2, first milestone: the first cut, stock states, frames, and limits of memory and time

Opening comment:

```cpp
// Sign convention: NEGATIVE inside.
```

> [!abstract]- Full source (130 lines)
> ```cpp
> // Sign convention: NEGATIVE inside.
> #include "fieldgeom/sweep/profile.h"
>
> #include <algorithm>
> #include <cmath>
>
> namespace fg::sweep {
>
> namespace {
>
> bool finite(const Interval& a) { return std::isfinite(a.lo()) && std::isfinite(a.hi()); }
>
> Stage cutting_stage(double radius, double corner, double length) {
>   Stage s;
>   s.radius = Interval(radius);
>   s.corner = Interval(corner);
>   s.bottom = Interval(0.0);
>   s.top = Interval(length);
>   s.role = SurfaceRole::CuttingFlute;
>   return s;
> }
>
> }  // namespace
>
> Profile ball_end(double radius, double length) { return {{cutting_stage(radius, radius, length)}}; }
> Profile flat_end(double radius, double length) { return {{cutting_stage(radius, 0.0, length)}}; }
> Profile bull_nose(double radius, double corner, double length) {
>   return {{cutting_stage(radius, corner, length)}};
> }
>
> Profile with_stage(Profile tool, double radius, double length, SurfaceRole role) {
>   Stage s;
>   s.radius = Interval(radius);
>   s.bottom = tool.stages.empty() ? Interval(0.0) : tool.stages.back().top;
>   s.top = s.bottom + Interval(length);
>   s.role = role;
>   tool.stages.push_back(s);
>   return tool;
> }
>
> std::string problem_of(const Profile& tool) {
>   if (tool.stages.empty()) {
>     return "the tool has no stage";
>   }
>   for (std::size_t i = 0; i < tool.stages.size(); ++i) {
>     const Stage& s = tool.stages[i];
>     const std::string who = "stage " + std::to_string(i) + " of the tool";
>     if (!finite(s.radius) || !finite(s.corner) || !finite(s.bottom) || !finite(s.top) ||
>         !s.radius.is_valid() || !s.corner.is_valid() || !s.bottom.is_valid() || !s.top.is_valid()) {
>       return who + ": one of its numbers is not a finite range";
>     }
>     if (!(s.radius.lo() > 0.0)) {
>       return who + ": the radius must be greater than 0";
>     }
>     if (s.corner.lo() < 0.0 || s.corner.hi() > s.radius.lo()) {
>       return who + ": the corner radius must be between 0 and the radius";
>     }
>     // The straight flank must reach the top, or the rim of the top is not where the distance
>     // above the stage takes it to be.
>     if (!(s.top.lo() >= (s.bottom + s.corner).hi())) {
>       return who + ": the top must be at or above the bottom plus the corner radius";
>     }
>   }
>   return {};
> }
>
> Interval stage_distance(const Stage& s, const Interval& r, const Interval& z) {
>   const Interval zero(0.0);
>   // At or below the top: the stage is a strip without end upward, rounded at its lower corners,
>   // cut off by the plane of the top. Every term grows with qx and qy, so the enclosure of the
>   // strip is the exact range of it.
>   const auto below = [&](const Interval& at) {
>     const Interval qx = r - (s.radius - s.corner);
>     const Interval qy = (s.bottom + s.corner) - at;
>     const Interval strip =
>         sqrt(sqr(max(qx, zero)) + sqr(max(qy, zero))) + min(max(qx, qy), zero) - s.corner;
>     return max(strip, at - s.top);
>   };
>   // Above the top: the nearest point is on the top face or on its rim.
>   const auto above = [&](const Interval& at) {
>     return sqrt(sqr(max(r - s.radius, zero)) + sqr(max(at - s.top, zero)));
>   };
>   if (z.hi() <= s.top.lo()) {
>     return below(z);
>   }
>   if (z.lo() >= s.top.hi()) {
>     return above(z);
>   }
>   const Interval lower(z.lo(), std::min(z.hi(), s.top.hi()));
>   const Interval upper(std::max(z.lo(), s.top.lo()), z.hi());
>   return hull(below(lower), above(upper));
> }
>
> Slope stage_slope(const Stage& s, double r, double z) {
>   const double radius = s.radius.mid();
>   const double corner = s.corner.mid();
>   const double top = s.top.mid();
>   if (z > top) {
>     const double dr = std::max(r - radius, 0.0);
>     const double dz = z - top;
>     const double len = hypot2(dr, dz);
>     return len > 0.0 ? Slope{dr / len, dz / len} : Slope{0.0, 1.0};
>   }
>   const double qx = r - (radius - corner);
>   const double qy = (s.bottom.mid() + corner) - z;
>   const double ox = std::max(qx, 0.0);
>   const double oy = std::max(qy, 0.0);
>   const double out = hypot2(ox, oy);
>   const double strip = out + std::min(std::max(qx, qy), 0.0) - corner;
>   if (z - top > strip) {
>     return {0.0, 1.0};
>   }
>   if (out > 0.0) {
>     return {ox / out, -oy / out};
>   }
>   return qx > qy ? Slope{1.0, 0.0} : Slope{0.0, -1.0};
> }
>
> Extent extent_of(const Profile& tool) {
>   Extent e;
>   for (std::size_t i = 0; i < tool.stages.size(); ++i) {
>     const Stage& s = tool.stages[i];
>     e.radius = i == 0 ? s.radius.hi() : std::max(e.radius, s.radius.hi());
>     e.bottom = i == 0 ? s.bottom.lo() : std::min(e.bottom, s.bottom.lo());
>     e.top = i == 0 ? s.top.hi() : std::max(e.top, s.top.hi());
>   }
>   return e;
> }
>
> }  // namespace fg::sweep
> ```
<!-- context:end -->

## Connections
- [[algorithm]] - `imports` [EXTRACTED]
- [[ball_end()]] - `contains` [EXTRACTED]
- [[bull_nose()]] - `contains` [EXTRACTED]
- [[cmath]] - `imports` [EXTRACTED]
- [[cutting_stage()]] - `contains` [EXTRACTED]
- [[extent_of()]] - `contains` [EXTRACTED]
- [[finite()_2]] - `contains` [EXTRACTED]
- [[flat_end()]] - `contains` [EXTRACTED]
- [[problem_of()]] - `contains` [EXTRACTED]
- [[profile.h]] - `imports` [EXTRACTED]
- [[stage_distance()]] - `contains` [EXTRACTED]
- [[stage_slope()]] - `contains` [EXTRACTED]
- [[with_stage()]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_40