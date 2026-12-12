---
source_file: "include/fieldgeom/brep/brick_scene.h"
type: "code"
community: "Community 185"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_185
---

# brick_scene.h

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [include/fieldgeom/brep/brick_scene.h](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_scene.h) · 175 lines

Recent commits:

- 2026-12-10 · `83dcecce9` · bricks: solids without freeform faces do not pay for them on the GPU
- 2026-12-10 · `885821cf0` · bricks: a point the placed solids do not settle together is not called outside
- 2026-12-07 · `7bd63ef99` · bricks: several solids answered as one, and a second look in float64

Opening comment:

```cpp
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
//
// Several solids, each in its place, answered as one (docs/reports/STEP5.md, stage 3). Like
// brick_kernel.h this is compiled for the processor and for the graphics card and gives the same
// bits on both.
//
// Outside all solids the distance is the least of theirs. Inside one it is that one's, when no
// other is as near: where solids touch or overlap, the nearest face may lie inside the other one.
// Those points are left to the reference.
```

> [!abstract]- Full source (175 lines)
> ```cpp
> // Sign convention: NEGATIVE inside (union = min). Units: millimetres.
> //
> // Several solids, each in its place, answered as one (docs/reports/STEP5.md, stage 3). Like
> // brick_kernel.h this is compiled for the processor and for the graphics card and gives the same
> // bits on both.
> //
> // Outside all solids the distance is the least of theirs. Inside one it is that one's, when no
> // other is as near: where solids touch or overlap, the nearest face may lie inside the other one.
> // Those points are left to the reference.
> #pragma once
>
> #include <algorithm>
> #include <cmath>
> #include <cstdint>
>
> #include "fieldgeom/brep/brick_fine.h"
> #include "fieldgeom/brep/brick_kernel.h"
> #include "fieldgeom/core/ivec.h"
> #include "fieldgeom/core/vec.h"
>
> namespace fg::brep::brick {
>
> struct Placed {
>   View view;
>   double turn[9];  // from the world to the solid's own frame: turn * p + move
>   double move[3];
>   double lo[3], hi[3];  // the solid's box, in its own frame
>   float more;           // what the place itself may add to an error, in mm
>   std::uint32_t still;  // 1: it is where it was read. Float64 is slow on many cards
> };
>
> // `at` is the solid's own frame in the world, `box` the solid's box in that frame.
> inline Placed placed(const View& view, const Frame3& at, const Box3& box) {
>   Placed o{};
>   o.view = view;
>   const Vec3 axes[3] = {at.x, at.y, at.z};
>   const double lo[3] = {box.lo.x, box.lo.y, box.lo.z};
>   const double hi[3] = {box.hi.x, box.hi.y, box.hi.z};
>   double far = norm(at.origin);
>   for (int i = 0; i < 3; ++i) {
>     o.turn[3 * i] = axes[i].x;
>     o.turn[3 * i + 1] = axes[i].y;
>     o.turn[3 * i + 2] = axes[i].z;
>     o.move[i] = 0.0 - dot(axes[i], at.origin);
>     o.lo[i] = lo[i];
>     o.hi[i] = hi[i];
>     far += std::max(std::fabs(lo[i]), std::fabs(hi[i]));
>   }
>   o.still = at == Frame3{} ? 1 : 0;
>   // Rounding, and axes that are not quite at right angles, at ten times the size of it all.
>   o.more =
>       o.still != 0 ? 0.0F : static_cast<float>(10.0 * far * (orthonormality_error(at) + 4e-16));
>   return o;
> }
> // A solid that is where it was read.
> inline Placed placed(const View& view) {
>   constexpr double kAll = 1e300;
>   return placed(view, Frame3{}, Box3{{-kAll, -kAll, -kAll}, {kAll, kAll, kAll}});
> }
>
> FG_HD void into(const Placed& s, double px, double py, double pz, double* q) {
>   if (s.still != 0) {
>     q[0] = px;
>     q[1] = py;
>     q[2] = pz;
>     return;
>   }
>   for (int i = 0; i < 3; ++i) {
>     q[i] = (s.turn[3 * i] * px + s.turn[3 * i + 1] * py + s.turn[3 * i + 2] * pz) + s.move[i];
>   }
> }
> FG_HD void turn_out(const Placed& s, float& x, float& y, float& z) {
>   if (s.still != 0) {
>     return;
>   }
>   const float g[3] = {x, y, z};
>   float* const out[3] = {&x, &y, &z};
>   for (int i = 0; i < 3; ++i) {
>     *out[i] = static_cast<float>(s.turn[i]) * g[0] + static_cast<float>(s.turn[3 + i]) * g[1] +
>               static_cast<float>(s.turn[6 + i]) * g[2];
>   }
> }
> // No surface of the solid is nearer to q than this. Above 0, q is outside the solid.
> FG_HD float from_box(const Placed& s, const double* q) {
>   double sum = 0.0;
>   for (int i = 0; i < 3; ++i) {
>     const double d = q[i] < s.lo[i] ? s.lo[i] - q[i] : (q[i] > s.hi[i] ? q[i] - s.hi[i] : 0.0);
>     sum += d * d;
>   }
>   return (1.0F - 4.8e-7F) * root(static_cast<float>(sum)) - s.more;
> }
>
> // The answer at a point of the world. Answer::solid says whose face it is. kFine: with the second
> // look of brick_fine.h.
> template <bool kFine, bool kPatches = true>
> FG_HD Answer lookup(const Placed* solids, std::uint32_t count, double px, double py, double pz) {
>   Answer best;
>   best.value = kFar;
>   float slack = 0.0F;
>   float known = kFar;  // of the other solids that gave an answer: none is nearer than this
>   float other = kFar;  // and of those that gave none. Below 0: it may be anywhere
>   // Why it is left, when it is: the reason of the first solid that left it in its own cube, else
>   // kTogether once any solid had it in its cube.
>   std::uint32_t why = kOutsideCube;
>   for (std::uint32_t i = 0; i < count; ++i) {
>     const Placed s = solids[i];  // a copy: the card keeps it at hand
>     double q[3];
>     into(s, px, py, pz, q);
>     slack = larger(slack, s.view.slack);
>     const float away = from_box(s, q);
>     if (best.state == kCertified && away > size(best.value) + best.bound + 2.0F * slack) {
>       other = smaller(other, away);
>       continue;
>     }
>     Answer a = lookup<kPatches>(s.view, q[0], q[1], q[2]);
>     if constexpr (kFine) {
>       if (may_look_again(s.view, a)) {
>         a = second_look<kPatches>(s.view, q[0], q[1], q[2]);
>       }
>     }
>     a.solid = i;
>     if (count == 1) {
>       a.bound += a.state == kCertified ? s.more : 0.0F;
>       turn_out(s, a.gx, a.gy, a.gz);
>       return a;
>     }
>     if (a.state != kCertified) {
>       if (why == kOutsideCube || why == kTogether) {
>         why = a.state != kAskReference ? kTogether : (a.face != kOutsideCube ? a.face : why);
>       }
>       const bool outside =
>           away > 0.0F || (a.value > 0.0F && cell_at(s.view, q[0], q[1], q[2]) != kNoCell &&
>                           side_of<kPatches>(s.view, q[0], q[1], q[2], a) > 0.0F);
>       other = smaller(other, outside ? larger(away, a.value - s.more) : -kFar);
>       continue;
>     }
>     a.bound += s.more;
>     turn_out(s, a.gx, a.gy, a.gz);
>     why = why == kOutsideCube ? kTogether : why;
>     if (best.state == kCertified) {
>       const Answer& more = a.value < best.value ? best : a;
>       known = smaller(known, more.value - more.bound);
>     }
>     if (best.state != kCertified || a.value < best.value) {
>       best = a;
>     }
>   }
>   if (best.state == kCertified) {
>     const float least = best.value - best.bound;
>     // Certainly outside. Where two solids touch, a point between them is nearly 0 from both and
>     // deep inside the two together.
>     const bool outside = least > slack && known > slack;
>     if (outside && other >= least) {
>       // Another solid is as near, and its answer has a larger bound.
>       best.bound = known < least ? (best.value - known) * 1.000001F : best.bound;
>       return best;
>     }
>     const float reach = size(best.value) + best.bound + 2.0F * slack;
>     if (!outside && known > reach && other > reach) {
>       return best;
>     }
>   }
>   Answer left;
>   left.face = why;
>   return left;
> }
>
> // First without the second look, and then with it where that gave no answer.
> inline Answer answer_at(const Placed* solids, std::uint32_t count, double px, double py,
>                         double pz) {
>   const Answer a = lookup<false>(solids, count, px, py, pz);
>   return a.state == kAskReference ? lookup<true>(solids, count, px, py, pz) : a;
> }
>
> }  // namespace fg::brep::brick
> ```
<!-- context:end -->

## Connections
- [[Placed_2]] - `contains` [EXTRACTED]
- [[algorithm]] - `imports` [EXTRACTED]
- [[answer_at()]] - `contains` [EXTRACTED]
- [[brick_fine.h]] - `imports` [EXTRACTED]
- [[brick_kernel.h]] - `imports` [EXTRACTED]
- [[brick_score.h]] - `imports` [EXTRACTED]
- [[bricks.h]] - `imports` [EXTRACTED]
- [[cmath]] - `imports` [EXTRACTED]
- [[cstdint]] - `imports` [EXTRACTED]
- [[from_box()]] - `contains` [EXTRACTED]
- [[into()_1]] - `contains` [EXTRACTED]
- [[ivec.h]] - `imports` [EXTRACTED]
- [[lookup()]] - `contains` [EXTRACTED]
- [[placed()_1]] - `contains` [EXTRACTED]
- [[turn_out()]] - `contains` [EXTRACTED]
- [[vec.h]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_185