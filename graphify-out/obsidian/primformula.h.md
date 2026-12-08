---
source_file: "include/fieldgeom/prim/formula.h"
type: "code"
community: "Community 163"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_163
---

# prim/formula.h

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [include/fieldgeom/prim/formula.h](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/prim/formula.h) · 690 lines

Recent commits:

- 2026-12-07 · `6a9ea8b64` · The formula of a design runs on the GPU, many designs at once

Opening comment:

```cpp
// Sign convention: NEGATIVE inside (union = min). Units: millimetres.
//
// The formula of a design, in float32, for the processor and for the GPU. Only add, subtract,
// multiply, divide and square root are used, so both give the same bits.
//
// A design is a short list of steps over simple shapes (compile/formula.h makes it). Nothing is
// prepared beyond that. Every value is kept as two ends that the exact value lies between, with the
// facts about the true distance that eval/reference.cpp keeps:
//
//   kLower   the true distance is at least lo        kUpper   it is at most hi
//
// The formula alone is often exact on one end only: inside a pocket the missing top of the block
// still counts. So there is a test for the other end: a place a hair behind the nearest place on
// the shape that decides. If that is certainly on the other side, metal for air or air for metal,
// then the surface is passed on the way there and is no farther than that.
//
// Above a hole that place is in the hole. The formula then gives the distance to the part of the
// face that was cut away, which is too little. So there is one more look, for the rim: hint().
```

> [!abstract]- Full source (690 lines)
> ```cpp
> // Sign convention: NEGATIVE inside (union = min). Units: millimetres.
> //
> // The formula of a design, in float32, for the processor and for the GPU. Only add, subtract,
> // multiply, divide and square root are used, so both give the same bits.
> //
> // A design is a short list of steps over simple shapes (compile/formula.h makes it). Nothing is
> // prepared beyond that. Every value is kept as two ends that the exact value lies between, with the
> // facts about the true distance that eval/reference.cpp keeps:
> //
> //   kLower   the true distance is at least lo        kUpper   it is at most hi
> //
> // The formula alone is often exact on one end only: inside a pocket the missing top of the block
> // still counts. So there is a test for the other end: a place a hair behind the nearest place on
> // the shape that decides. If that is certainly on the other side, metal for air or air for metal,
> // then the surface is passed on the way there and is no farther than that.
> //
> // Above a hole that place is in the hole. The formula then gives the distance to the part of the
> // face that was cut away, which is too little. So there is one more look, for the rim: hint().
> #pragma once
>
> #include <cmath>
> #include <cstdint>
>
> #ifndef FG_HD
> #ifdef __CUDACC__
> #define FG_HD __host__ __device__ inline
> #else
> #define FG_HD inline
> #endif
> #endif
>
> namespace fg::prim::formula {
>
> inline constexpr int kDepth = 12;  // how many values can wait at once
>
> enum Op : std::uint16_t {
>   kLoad,     // a new value: the shape. The one before waits
>   kMinLeaf,  // with the shape
>   kMaxLeaf,
>   kMinTop,  // with the value that waited last
>   kMaxTop,
>   kOffset  // by k[0], which can be k[1] off
> };
>
> // The shapes are those of prim/primitive.h, and one more: a plate with rounded corners, and maybe a
> // rounded edge all around its low end, as a pocket has that a bull-nosed tool made. Parts are often
> // drawn as boxes, cylinders and rings that make one together, with faces between them that are not
> // there. As one shape its distance is exact.
> inline constexpr std::uint32_t kTorus = 6;
> // k: to the centre of a corner in x and y, half the height, the radius of the corners. `round`: the
> // radius of the edge, at most that of the corners.
> inline constexpr std::uint32_t kPlate = 7;
>
> // One step, with its simple shape in its place. Sizes are in world millimetres.
> struct alignas(16) Step {
>   float at[3];            // the origin of the shape, from the design's centre
>   float off;              // its value is off by at most off * (|q| + size)
>   float rest[3];          // what float32 leaves of `at`
>   float size;             // about how large it is
>   float k[4];             // the sizes
>   std::uint16_t shape;    // prim::Shape or kPlate
>   std::uint16_t upright;  // own axes and world axes are the same
>   std::uint16_t op;
>   std::uint16_t flip;  // the metal is outside of it
>   float round;
>   // Faces of a cut that are beyond the whole part, a bit for each: there the cut goes on without
>   // end.
>   std::uint32_t open;
>   float turn[12];  // world to own axes, by rows of four. Only where it is not upright
> };
>
> struct View {
>   const Step* steps = nullptr;
>   std::uint32_t count = 0;
>   double centre[3] = {0.0, 0.0, 0.0};
> };
>
> // The GPU keeps what it reads this way at hand.
> FG_HD Step step_at(const View& v, std::uint32_t i) {
> #ifdef __CUDA_ARCH__
>   Step s;
>   const float4* from = reinterpret_cast<const float4*>(v.steps + i);
>   float4* to = reinterpret_cast<float4*>(&s);
>   for (int k = 0; k < 4; ++k) {
>     to[k] = __ldg(from + k);
>   }
>   if (s.upright == 0U) {
>     for (int k = 4; k < 7; ++k) {
>       to[k] = __ldg(from + k);
>     }
>   }
>   return s;
> #else
>   return v.steps[i];
> #endif
> }
>
> inline constexpr float kFar = 1.0e30F;
>
> enum State : std::uint32_t {
>   kNothing,  // not even the side is certain
>   kSide,     // the side is, and one end of the distance
>   kExact     // both ends are, and they are close together
> };
> // The true distance is between lo and hi, always. An end that is not known is -kFar or kFar.
> struct Answer {
>   float lo, hi;
>   float gx, gy, gz;    // the way in which the distance grows
>   std::uint32_t step;  // whose shape is nearest
>   std::uint32_t face;  // as prim/primitive.h numbers them. kPlate: see foot()
>   std::uint32_t state;
> };
>
> struct V {
>   float x, y, z;
> };
> struct Point {  // the sum of the two, from the centre
>   V hi, lo;
> };
>
> FG_HD float abs_of(float a) { return a < 0.0F ? -a : a; }
> FG_HD float min_of(float a, float b) { return a < b ? a : b; }
> FG_HD float max_of(float a, float b) { return a < b ? b : a; }
> FG_HD float length(float a, float b) { return sqrtf(a * a + b * b); }
> FG_HD float length(V a) { return sqrtf(a.x * a.x + a.y * a.y + a.z * a.z); }
>
> FG_HD Point point(const View& v, double x, double y, double z) {
>   const double d[3] = {x - v.centre[0], y - v.centre[1], z - v.centre[2]};
>   Point p;
>   p.hi = {static_cast<float>(d[0]), static_cast<float>(d[1]), static_cast<float>(d[2])};
>   p.lo = {static_cast<float>(d[0] - static_cast<double>(p.hi.x)),
>           static_cast<float>(d[1] - static_cast<double>(p.hi.y)),
>           static_cast<float>(d[2] - static_cast<double>(p.hi.z))};
>   return p;
> }
> // a + b without rounding: the sum and what it leaves.
> FG_HD float exact_sum(float a, float b, float& rest) {
>   const float s = a + b;
>   const float bb = s - a;
>   rest = (a - (s - bb)) + (b - bb);
>   return s;
> }
> FG_HD Point moved(const Point& p, V d) {
>   Point q;
>   float rest = 0.0F;
>   q.hi.x = exact_sum(p.hi.x, d.x, rest);
>   q.lo.x = p.lo.x + rest;
>   q.hi.y = exact_sum(p.hi.y, d.y, rest);
>   q.lo.y = p.lo.y + rest;
>   q.hi.z = exact_sum(p.hi.z, d.z, rest);
>   q.lo.z = p.lo.z + rest;
>   return q;
> }
>
> // The point in the leaf's own frame. Near numbers are subtracted, so nothing is lost there.
> FG_HD V into(const Step& l, const Point& p) {
>   const V d{(p.hi.x - l.at[0]) + (p.lo.x - l.rest[0]), (p.hi.y - l.at[1]) + (p.lo.y - l.rest[1]),
>             (p.hi.z - l.at[2]) + (p.lo.z - l.rest[2])};
>   if (l.upright != 0U) {
>     return d;
>   }
>   return {l.turn[0] * d.x + l.turn[1] * d.y + l.turn[2] * d.z,
>           l.turn[4] * d.x + l.turn[5] * d.y + l.turn[6] * d.z,
>           l.turn[8] * d.x + l.turn[9] * d.y + l.turn[10] * d.z};
> }
> FG_HD V out_of(const Step& l, V d) {
>   if (l.upright != 0U) {
>     return d;
>   }
>   return {l.turn[0] * d.x + l.turn[4] * d.y + l.turn[8] * d.z,
>           l.turn[1] * d.x + l.turn[5] * d.y + l.turn[9] * d.z,
>           l.turn[2] * d.x + l.turn[6] * d.y + l.turn[10] * d.z};
> }
> FG_HD float off_at(const Step& l, V q) {
>   return l.off * (abs_of(q.x) + abs_of(q.y) + abs_of(q.z) + l.size);
> }
>
> // How far x is beyond one end of -k to k, unless that end is open. `face`: the number of the end.
> FG_HD float beyond(const Step& l, float x, float k, std::uint32_t face) {
>   return ((l.open >> face) & 1U) != 0U ? -kFar : x - k;
> }
> // And x where it is between them, or else the end that it is beyond.
> FG_HD float within(const Step& l, float x, float k, std::uint32_t low, std::uint32_t high) {
>   return beyond(l, x, k, high) > 0.0F ? k : (beyond(l, -x, k, low) > 0.0F ? -k : x);
> }
>
> // How far q is outside the outline of a plate, seen from above.
> FG_HD float outline(const float* k, V q) {
>   const float a = abs_of(q.x) - k[0];
>   const float b = abs_of(q.y) - k[1];
>   return (a > 0.0F && b > 0.0F ? length(a, b) : max_of(a, b)) - k[3];
> }
>
> // How far q is outside of the sides and the low end. `o`: outline().
> FG_HD float around_low_end(const Step& l, float o, V q) {
>   const float u = o + l.round;
>   const float below = beyond(l, -q.z, l.k[2], 0U);
>   const float w = below + l.round;
>   return u > 0.0F && w > 0.0F ? length(u, w) - l.round : max_of(o, below);
> }
>
> // The formulas of prim/kernels.h. The numbers are those of prim::Shape.
> FG_HD float distance(const Step& l, V q) {
>   const float* k = l.k;
>   switch (l.shape) {
>     case 0:  // plane
>       return k[0] * q.x + k[1] * q.y + k[2] * q.z - k[3];
>     case 1:  // sphere
>       return length(q) - k[0];
>     case 2: {  // box
>       const V d{max_of(beyond(l, -q.x, k[0], 0U), beyond(l, q.x, k[0], 1U)),
>                 max_of(beyond(l, -q.y, k[1], 2U), beyond(l, q.y, k[1], 3U)),
>                 max_of(beyond(l, -q.z, k[2], 4U), beyond(l, q.z, k[2], 5U))};
>       const float in = max_of(d.x, max_of(d.y, d.z));
>       return in <= 0.0F ? in : length({max_of(d.x, 0.0F), max_of(d.y, 0.0F), max_of(d.z, 0.0F)});
>     }
>     case 3: {  // cylinder
>       const float dr = length(q.x, q.y) - k[0];
>       const float dz = max_of(beyond(l, -q.z, k[1], 1U), beyond(l, q.z, k[1], 2U));
>       const float in = max_of(dr, dz);
>       return in <= 0.0F ? in : length(max_of(dr, 0.0F), max_of(dz, 0.0F));
>     }
>     case 4:  // capsule
>       return length({q.x, q.y, max_of(abs_of(q.z) - k[1], 0.0F)}) - k[0];
>     case 5: {  // cone
>       const float rho = length(q.x, q.y);
>       const float run = k[1] - k[0];
>       const float rise = 2.0F * k[2];
>       const float a = rho - k[0];
>       const float b = q.z + k[2];
>       const float t = min_of(max_of((a * run + b * rise) / (run * run + rise * rise), 0.0F), 1.0F);
>       const float side = length(a - t * run, b - t * rise);
>       const float bottom = length(max_of(a, 0.0F), b);
>       const float top = length(max_of(rho - k[1], 0.0F), q.z - k[2]);
>       const float d = min_of(side, min_of(bottom, top));
>       return max_of(abs_of(q.z) - k[2], a * rise - b * run) < 0.0F ? -d : d;
>     }
>     case kTorus:
>       return length(length(q.x, q.y) - k[0], q.z) - k[1];
>     default: {
>       const float o = outline(k, q);
>       const float up = beyond(l, q.z, k[2], 1U);
>       if (up > 0.0F) {
>         return length(max_of(o, 0.0F), up);
>       }
>       const float low = around_low_end(l, o, q);
>       return low <= 0.0F ? max_of(low, up) : low;
>     }
>   }
> }
>
> // A nearest place on the leaf's surface, its face, and the direction out of the leaf there. At an
> // edge that is between the directions of its faces, so that a hair along it is clear of both.
> struct Foot {
>   V at;
>   V out;
>   std::uint32_t face;
> };
> FG_HD Foot foot(const Step& l, V q) {
>   const float* k = l.k;
>   const float rho = length(q.x, q.y);
>   const float ux = rho > 0.0F ? q.x / rho : 1.0F;
>   const float uy = rho > 0.0F ? q.y / rho : 0.0F;
>   // In the half-plane through the axis: (r, z) of the foot and of its normal.
>   const auto around = [&](float r, float z, float nr, float nz, std::uint32_t face) {
>     return Foot{{r * ux, r * uy, z}, {nr * ux, nr * uy, nz}, face};
>   };
>   switch (l.shape) {
>     case 0: {
>       const float d = k[0] * q.x + k[1] * q.y + k[2] * q.z - k[3];
>       return {{q.x - d * k[0], q.y - d * k[1], q.z - d * k[2]}, {k[0], k[1], k[2]}, 0U};
>     }
>     case 1:
>     case 4: {
>       const float h = l.shape == 1U ? 0.0F : k[1];
>       const float zc = min_of(max_of(q.z, -h), h);
>       const float n = length({q.x, q.y, q.z - zc});
>       const V u = n > 0.0F ? V{q.x / n, q.y / n, (q.z - zc) / n} : V{1.0F, 0.0F, 0.0F};
>       const std::uint32_t face = l.shape == 1U ? 0U : (q.z < -h ? 1U : (q.z > h ? 2U : 0U));
>       return {{k[0] * u.x, k[0] * u.y, zc + k[0] * u.z}, u, face};
>     }
>     case 2: {
>       const float c[3] = {q.x, q.y, q.z};
>       float g[3];
>       float ex[3];
>       int axis = 0;
>       bool outside = false;
>       for (int i = 0; i < 3; ++i) {
>         const auto low = static_cast<std::uint32_t>(2 * i);
>         ex[i] = max_of(beyond(l, -c[i], k[i], low), beyond(l, c[i], k[i], low + 1U));
>         g[i] = within(l, c[i], k[i], low, low + 1U);
>         axis = !outside && ex[i] > (i == 0 ? -kFar : (ex[i] > 0.0F ? 0.0F : ex[axis])) ? i : axis;
>         outside = outside || ex[i] > 0.0F;
>       }
>       if (!outside) {
>         const auto low = static_cast<std::uint32_t>(2 * axis);
>         g[axis] = beyond(l, c[axis], k[axis], low + 1U) > beyond(l, -c[axis], k[axis], low)
>                       ? k[axis]
>                       : -k[axis];
>       }
>       float out[3];
>       for (int i = 0; i < 3; ++i) {
>         out[i] = i == axis || ex[i] > 0.0F ? (g[i] < 0.0F ? -1.0F : 1.0F) : 0.0F;
>       }
>       return {{g[0], g[1], g[2]},
>               {out[0], out[1], out[2]},
>               static_cast<std::uint32_t>(2 * axis) + (out[axis] > 0.0F ? 1U : 0U)};
>     }
>     case 3: {
>       const float dr = rho - k[0];
>       const float high = beyond(l, q.z, k[1], 2U);
>       const float dz = max_of(beyond(l, -q.z, k[1], 1U), high);
>       if (dr >= 0.0F || dr >= dz) {
>         const float z = within(l, q.z, k[1], 1U, 2U);
>         return around(k[0], z, 1.0F, dz > 0.0F ? (z < 0.0F ? -1.0F : 1.0F) : 0.0F, 0U);
>       }
>       const bool top = high == dz;
>       return around(rho, top ? k[1] : -k[1], 0.0F, top ? 1.0F : -1.0F, top ? 2U : 1U);
>     }
>     case 5: {
>       const float run = k[1] - k[0];
>       const float rise = 2.0F * k[2];
>       const float a = rho - k[0];
>       const float b = q.z + k[2];
>       const float slope = length(run, rise);
>       const float t = min_of(max_of((a * run + b * rise) / (run * run + rise * rise), 0.0F), 1.0F);
>       const float side = length(a - t * run, b - t * rise);
>       const float bottom = length(max_of(a, 0.0F), b);
>       const float top = length(max_of(rho - k[1], 0.0F), q.z - k[2]);
>       if (side <= bottom && side <= top) {
>         const float end = t <= 0.0F ? -1.0F : (t >= 1.0F ? 1.0F : 0.0F);
>         return around(k[0] + t * run, t * rise - k[2], rise / slope, end - run / slope, 0U);
>       }
>       return bottom <= top ? around(min_of(rho, k[0]), -k[2], 0.0F, -1.0F, 1U)
>                            : around(min_of(rho, k[1]), k[2], 0.0F, 1.0F, 2U);
>     }
>     case kTorus: {
>       const float w = rho - k[0];
>       const float n = length(w, q.z);
>       const float wr = n > 0.0F ? w / n : 1.0F;
>       const float wz = n > 0.0F ? q.z / n : 0.0F;
>       return around(k[0] + k[1] * wr, k[1] * wz, wr, wz, 0U);
>     }
>     default: {
>       // Faces: 0 and 1 the ends, 2 to 5 the sides at -x +x -y +y, 6 to 9 the corners, and 10 to 17
>       // the round edge below the sides and the corners.
>       const float o = outline(k, q);
>       const float up = beyond(l, q.z, k[2], 1U);
>       const float below = beyond(l, -q.z, k[2], 0U);
>       if (up > 0.0F ? o < 0.0F : (o < 0.0F && up > around_low_end(l, o, q))) {
>         return {{q.x, q.y, k[2]}, {0.0F, 0.0F, 1.0F}, 1U};
>       }
>       const float u = o + l.round;
>       const float w = below + l.round;
>       const bool edge = u > 0.0F && w > 0.0F;
>       if (!edge && below > o) {
>         return {{q.x, q.y, -k[2]}, {0.0F, 0.0F, -1.0F}, 0U};
>       }
>       const float a = abs_of(q.x) - k[0];
>       const float b = abs_of(q.y) - k[1];
>       const bool corner = a > 0.0F && b > 0.0F;
>       const float n = corner ? length(a, b) : 1.0F;
>       const float nx = corner ? a / n : (a >= b ? 1.0F : 0.0F);
>       const float ny = corner ? b / n : (a >= b ? 0.0F : 1.0F);
>       const std::uint32_t right = q.x > 0.0F ? 1U : 0U;
>       const std::uint32_t back = q.y > 0.0F ? 1U : 0U;
>       std::uint32_t face = corner ? 6U + right + 2U * back : (a >= b ? 2U + right : 4U + back);
>       float r = k[3];
>       float z = up > 0.0F ? k[2] : q.z;
>       float out = 1.0F;
>       float out_z = up > 0.0F ? 1.0F : 0.0F;
>       if (edge) {
>         z = -k[2];
>         out_z = -1.0F;
>         if (l.round > 0.0F) {
>           const float one = length(u, w);
>           out = u / one;
>           out_z = -w / one;
>           r = (k[3] - l.round) + l.round * out;
>           z = (l.round - k[2]) + l.round * out_z;
>           face += 8U;
>         }
>       }
>       const float x = corner || a >= b ? k[0] + r * nx : abs_of(q.x);
>       const float y = corner || a < b ? k[1] + r * ny : abs_of(q.y);
>       const float sx = right != 0U ? 1.0F : -1.0F;
>       const float sy = back != 0U ? 1.0F : -1.0F;
>       return {{sx * x, sy * y, z}, {sx * out * nx, sy * out * ny, out_z}, face};
>     }
>   }
> }
>
> enum Fact : std::uint32_t { kLower = 1, kUpper = 2 };
> struct Slot {
>   float lo, hi;
>   std::uint32_t facts;
>   std::uint32_t step;  // the one that decides
> };
> FG_HD Slot negated(const Slot& a) {
>   return {-a.hi, -a.lo, ((a.facts & kLower) << 1) | ((a.facts & kUpper) >> 1), a.step};
> }
> FG_HD float at_least(const Slot& a) { return (a.facts & kLower) != 0U ? a.lo : -kFar; }
> // As min_of in eval/reference.cpp. A tie keeps the earlier shape.
> FG_HD Slot least(const Slot& a, const Slot& b) {
>   const std::uint32_t upper = a.hi < b.hi ? a.facts : (b.hi < a.hi ? b.facts : (a.facts | b.facts));
>   Slot s;
>   s.lo = min_of(a.lo, b.lo);
>   s.hi = min_of(a.hi, b.hi);
>   s.facts = (upper & kUpper) | (s.lo > 0.0F ? a.facts & b.facts & kLower : 0U);
>   s.step = b.lo + b.hi < a.lo + a.hi ? b.step : a.step;
>   return s;
> }
> FG_HD Slot greatest(const Slot& a, const Slot& b) { return negated(least(negated(a), negated(b))); }
> FG_HD Slot grown(Slot a, float r, float off) {
>   a.lo = a.lo - r;
>   a.hi = a.hi - r;
>   const float e = off + 1.8e-7F * (abs_of(a.lo) + abs_of(a.hi));
>   a.lo -= e;
>   a.hi += e;
>   if (r > 0.0F) {
>     a.facts &= kUpper | (a.lo > 0.0F ? kLower : 0U);
>   } else {
>     a.facts &= kLower | (a.hi < 0.0F ? kUpper : 0U);
>   }
>   return a;
> }
> FG_HD void read(Slot& out, const Step& l, std::uint32_t step, const Point& p) {
>   const V q = into(l, p);
>   const float d = l.flip != 0U ? -distance(l, q) : distance(l, q);
>   const float e = off_at(l, q);
>   out = {d - e, d + e, kLower | kUpper, step};
> }
>
> FG_HD V sum(V a, V b) { return {a.x + b.x, a.y + b.y, a.z + b.z}; }
> FG_HD V times(float s, V a) { return {s * a.x, s * a.y, s * a.z}; }
>
> // The nearest place on a shape, as ways from the point.
> struct Near {
>   V to;    // there
>   V hair;  // and from there a hair out of the shape: enough to be certain of the side
>   float e;
>   std::uint32_t face;
> };
> FG_HD Near near_of(const Step& l, const Point& p) {
>   const V q = into(l, p);
>   const Foot f = foot(l, q);
>   const float e = off_at(l, q);
>   const float clear = 2.0F * off_at(l, f.at) + 0.5F * e;
>   return {out_of(l, {f.at.x - q.x, f.at.y - q.y, f.at.z - q.z}), out_of(l, times(clear, f.out)), e,
>           f.face};
> }
>
> // What is known of the metal when the point is in the air. It is at least lo away. With `has` there
> // is also a plane at c, the point moved by `to`, and the plane is square to that way: metal that is
> // not beyond the plane is at least `other` away. Metal beyond it is seen from c at a right angle or
> // more, so it is at least the root of |to|^2 + (d(c) - slack)^2 away.
> struct Hint {
>   float lo;
>   float other;
>   V to;
>   V main;  // off an edge of a shape: the way to the one of its faces that is farther off
>   V line;  // where two planes meet that give lo: the way there, or nothing
>   float slack;
>   float e;
>   bool has;
> };
> // Inside a hole, with the nearest place on a flat end or side: how near the rest of its wall is.
> FG_HD float beside(const Step& l, V q, std::uint32_t face) {
>   const float* k = l.k;
>   switch (l.shape) {
>     case 0:
>       return kFar;
>     case 2: {
>       float second = kFar;
>       const float c[3] = {q.x, q.y, q.z};
>       for (std::uint32_t i = 0; i < 6; ++i) {
>         const float d = -beyond(l, (i & 1U) != 0U ? c[i / 2] : -c[i / 2], k[i / 2], i);
>         second = i == face ? second : min_of(second, d);
>       }
>       return second;
>     }
>     case 3:
>       return face == 0U ? -kFar : k[0] - length(q.x, q.y);
>     case 5: {
>       const float run = k[1] - k[0];
>       const float rise = 2.0F * k[2];
>       const float out = (length(q.x, q.y) - k[0]) * rise - (q.z + k[2]) * run;
>       return face == 0U ? -kFar : -out / length(run, rise);
>     }
>     case kPlate:
>       return face == 1U   ? -around_low_end(l, outline(k, q), q)
>              : face == 0U ? -outline(k, q) - l.round
>                           : -kFar;
>     default:
>       return -kFar;
>   }
> }
> FG_HD V longest(V to, V from, bool box) {
>   const V d{to.x - from.x, to.y - from.y, to.z - from.z};
>   if (abs_of(d.z) >= (box ? max_of(abs_of(d.x), abs_of(d.y)) : length(d.x, d.y))) {
>     return {0.0F, 0.0F, d.z};
>   }
>   if (!box) {
>     return {d.x, d.y, 0.0F};
>   }
>   return abs_of(d.x) >= abs_of(d.y) ? V{d.x, 0.0F, 0.0F} : V{0.0F, d.y, 0.0F};
> }
> FG_HD void read(Hint& out, const Step& l, std::uint32_t, const Point& p) {
>   const V q = into(l, p);
>   const Near n = near_of(l, p);
>   const float d = l.flip != 0U ? -distance(l, q) : distance(l, q);
>   out = {d - n.e,
>          kFar,
>          n.to,
>          n.to,
>          {0.0F, 0.0F, 0.0F},
>          0.0F,
>          n.e,
>          d > 4.0F * n.e && (l.flip != 0U || l.shape != kTorus)};
>   if (l.flip == 0U && (l.shape == 2U || l.shape == 3U || l.shape == kPlate)) {
>     out.main = out_of(l, longest(foot(l, q).at, q, l.shape == 2U));
>   }
>   if (l.flip != 0U && out.has) {
>     out.other = beside(l, q, n.face) - n.e;
>     out.has = out.other > out.lo;
>   }
> }
> // Metal beyond two planes is at least as far as the line where they meet. `e`: how far off they
> // are. Puts it into `lo`, with the way to the line, if it is more and no more than `most`.
> FG_HD void wedge(V a, V b, float e, float most, float& lo, V& line) {
>   const float aa = a.x * a.x + a.y * a.y + a.z * a.z;
>   const float bb = b.x * b.x + b.y * b.y + b.z * b.z;
>   const float ab = a.x * b.x + a.y * b.y + a.z * b.z;
>   const float det = aa * bb - ab * ab;
>   if (!(det > 0.02F * aa * bb) || aa <= ab || bb <= ab) {
>     return;
>   }
>   const V way = sum(times(bb * (aa - ab) / det, a), times(aa * (bb - ab) / det, b));
>   const float d = length(way);
>   const float off = 4.0F * e * (1.0F + d / sqrtf(aa) + d / sqrtf(bb)) * (aa * bb / det);
>   if (min_of(d - off, most) > lo) {
>     lo = min_of(d - off, most);
>     line = way;
>   }
> }
> FG_HD Hint least(const Hint& a, const Hint& b) {
>   const Hint& near = b.lo < a.lo ? b : a;
>   const Hint& far = b.lo < a.lo ? a : b;
>   Hint h = near;
>   if (near.has && far.has) {
>     // Faces in one plane give the same place.
>     const float apart = length(V{near.to.x - far.to.x, near.to.y - far.to.y, near.to.z - far.to.z});
>     if (apart <= 4.0F * (near.e + far.e) + 1.0e-4F * near.lo) {
>       h.other = min_of(near.other, far.other);
>       h.slack = max_of(near.slack, far.slack + apart);
>       h.e = max_of(near.e, far.e);
>       return h;
>     }
>   }
>   h.other = min_of(near.other, far.lo);
>   return h;
> }
> FG_HD Hint greatest(const Hint& a, const Hint& b) {
>   const bool second = b.has && (!a.has || b.other > a.other || (b.other == a.other && b.lo > a.lo));
>   const Hint& use = second ? b : a;
>   const Hint& rest = second ? a : b;
>   Hint h = use;
>   h.lo = max_of(a.lo, b.lo);
>   h.line = b.lo > a.lo ? b.line : a.line;
>   h.other = max_of(use.other, rest.lo);
>   if (a.has && b.has) {
>     const float e = max_of(a.e, b.e) + max_of(a.slack, b.slack);
>     const float most = min_of(a.other, b.other);
>     wedge(a.to, b.to, e, most, h.lo, h.line);
>     wedge(a.main, b.main, e, most, h.lo, h.line);
>     wedge(a.main, b.to, e, most, h.lo, h.line);
>     wedge(a.to, b.main, e, most, h.lo, h.line);
>   }
>   return h;
> }
> FG_HD Hint grown(Hint a, float r, float off) {
>   a.lo = (a.lo - r) - (off + 1.8e-7F * (abs_of(a.lo) + abs_of(r)));
>   a.has = false;
>   return a;
> }
>
> // Runs the steps at one point, for a Slot or a Hint.
> template <class T>
> FG_HD void run(const View& v, const Point& p, T& now) {
>   T waiting[kDepth];
>   int depth = 0;
>   for (std::uint32_t i = 0; i < v.count; ++i) {
>     const Step s = step_at(v, i);
>     T b;
>     if (s.op <= kMaxLeaf) {
>       read(b, s, i, p);
>       if (s.op == kLoad) {
>         if (i != 0U) {
>           waiting[depth++] = now;
>         }
>         now = b;
>         continue;
>       }
>     } else if (s.op == kOffset) {
>       now = grown(now, s.k[0], s.k[1]);
>       continue;
>     } else {
>       b = now;
>       now = waiting[--depth];
>     }
>     now = s.op == kMinLeaf || s.op == kMinTop ? least(now, b) : greatest(now, b);
>   }
> }
> FG_HD Slot run(const View& v, const Point& p) {
>   Slot s;
>   run(v, p, s);
>   return s;
> }
>
> FG_HD bool outside(const Slot& s) { return (s.facts & kLower) != 0U && s.lo > 0.0F; }
> FG_HD bool inside(const Slot& s) { return (s.facts & kUpper) != 0U && s.hi < 0.0F; }
> FG_HD float most_of(V way) { return 1.000001F * length(way); }
>
> // What run() said about the point, with the looks for the end that is missing.
> FG_HD Answer finish(const View& v, const Point& p, const Slot& s) {
>   const Step l = step_at(v, s.step);
>   const Near n = near_of(l, p);
>   const V deeper = times(l.flip != 0U ? 1.0F : -1.0F, n.hair);  // a hair into the metal
>   Answer a{};
>   a.step = s.step;
>   a.face = n.face;
>   a.lo = at_least(s);
>   a.hi = (s.facts & kUpper) != 0U ? s.hi : kFar;
>   V to = n.to;
>   if (a.hi == kFar) {
>     const V metal = sum(n.to, deeper);
>     if (inside(run(v, moved(p, metal)))) {
>       a.hi = most_of(metal);
>     } else if (a.lo > 0.0F) {
>       Hint h;
>       run(v, p, h);
>       a.lo = max_of(a.lo, h.lo);
>       const float far = length(h.line);
>       if (far > 0.0F) {
>         const V edge = times(1.0F + 8.0F * h.e / far, h.line);
>         if (inside(run(v, moved(p, edge)))) {
>           a.hi = most_of(edge);
>           to = h.line;
>         }
>       }
>       if (h.has && a.hi - a.lo > 12.0F * n.e) {
>         // The rim is on from c to the next shape.
>         const Point c = moved(p, h.to);
>         const Slot t = run(v, c);
>         const Step next = step_at(v, t.step);
>         const Near m = near_of(next, c);
>         const float way = length(h.to);
>         const float down = max_of(way - 2.0F * h.e - h.slack, 0.0F);
>         const float aside = max_of(at_least(t) - 2.0F * h.e - h.slack, 0.0F);
>         a.lo = max_of(a.lo, min_of((1.0F - 1.0e-6F) * length(down, aside), h.other));
>         const V rim = sum(h.to, m.to);
>         const V behind = sum(sum(rim, times(next.flip != 0U ? 1.0F : -1.0F, m.hair)),
>                              times(2.5F * h.e / way, h.to));
>         if (most_of(behind) < a.hi && inside(run(v, moved(p, behind)))) {
>           a.hi = most_of(behind);
>           to = rim;
>           a.step = t.step;
>           a.face = m.face;
>         }
>       }
>     }
>   } else if (a.lo == -kFar) {
>     const V air = sum(n.to, times(-1.0F, deeper));
>     if (outside(run(v, moved(p, air)))) {
>       a.lo = -most_of(air);
>     }
>   }
>   a.state = a.hi - a.lo <= 16.0F * n.e ? kExact : (a.lo > 0.0F || a.hi < 0.0F ? kSide : kNothing);
>   const bool touching = length(to) <= 16.0F * n.e;
>   const bool in_air = a.lo > 0.0F || (a.hi >= 0.0F && s.lo + s.hi > 0.0F);
>   to = touching ? deeper : to;
>   const float one = (touching || in_air ? -1.0F : 1.0F) / length(to);
>   a.gx = one * to.x;
>   a.gy = one * to.y;
>   a.gz = one * to.z;
>   return a;
> }
> FG_HD Answer evaluate(const View& v, const Point& p) { return finish(v, p, run(v, p)); }
>
> }  // namespace fg::prim::formula
> ```
<!-- context:end -->

## Connections
- [[Answer_1]] - `contains` [EXTRACTED]
- [[Fact]] - `contains` [EXTRACTED]
- [[Foot_1]] - `contains` [EXTRACTED]
- [[Hint]] - `contains` [EXTRACTED]
- [[Near_1]] - `contains` [EXTRACTED]
- [[Op_2]] - `contains` [EXTRACTED]
- [[Point]] - `contains` [EXTRACTED]
- [[Slot]] - `contains` [EXTRACTED]
- [[State_2]] - `contains` [EXTRACTED]
- [[Step]] - `contains` [EXTRACTED]
- [[V]] - `contains` [EXTRACTED]
- [[View_1]] - `contains` [EXTRACTED]
- [[abs_of()]] - `contains` [EXTRACTED]
- [[around_low_end()]] - `contains` [EXTRACTED]
- [[at_least()]] - `contains` [EXTRACTED]
- [[beside()]] - `contains` [EXTRACTED]
- [[beyond()]] - `contains` [EXTRACTED]
- [[brick_engine.h]] - `imports` [EXTRACTED]
- [[brick_score.h]] - `imports` [EXTRACTED]
- [[cmath]] - `imports` [EXTRACTED]
- [[compileformula.h]] - `imports` [EXTRACTED]
- [[cstdint]] - `imports` [EXTRACTED]
- [[distance()]] - `contains` [EXTRACTED]
- [[evaluate()_1]] - `contains` [EXTRACTED]
- [[exact_sum()]] - `contains` [EXTRACTED]
- [[finish()]] - `contains` [EXTRACTED]
- [[foot()_2]] - `contains` [EXTRACTED]
- [[greatest()]] - `contains` [EXTRACTED]
- [[grown()_1]] - `contains` [EXTRACTED]
- [[inside()_2]] - `contains` [EXTRACTED]
- [[into()]] - `contains` [EXTRACTED]
- [[least()_2]] - `contains` [EXTRACTED]
- [[length()_1]] - `contains` [EXTRACTED]
- [[longest()]] - `contains` [EXTRACTED]
- [[max_of()]] - `contains` [EXTRACTED]
- [[min_of()]] - `contains` [EXTRACTED]
- [[most_of()]] - `contains` [EXTRACTED]
- [[moved()]] - `contains` [EXTRACTED]
- [[near_of()_1]] - `contains` [EXTRACTED]
- [[negated()]] - `contains` [EXTRACTED]
- [[off_at()]] - `contains` [EXTRACTED]
- [[out_of()]] - `contains` [EXTRACTED]
- [[outline()]] - `contains` [EXTRACTED]
- [[outside()]] - `contains` [EXTRACTED]
- [[point()]] - `contains` [EXTRACTED]
- [[read()_1]] - `contains` [EXTRACTED]
- [[run()_2]] - `contains` [EXTRACTED]
- [[step_at()]] - `contains` [EXTRACTED]
- [[sum()]] - `contains` [EXTRACTED]
- [[times()_1]] - `contains` [EXTRACTED]
- [[wedge()]] - `contains` [EXTRACTED]
- [[within()]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_163