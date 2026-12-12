---
source_file: "tests/cut_support.h"
type: "code"
community: "Community 367"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_367
---

# cut_support.h

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [tests/cut_support.h](vscode://file/C:/Users/3agamawy/fieldgeom/tests/cut_support.h) · 122 lines

Recent commits:

- 2026-12-11 · `203cdb1b1` · Phase 2, first milestone: the first cut, stock states, frames, and limits of memory and time

Opening comment:

```cpp
// Test helpers for cuts: numbers that are the same on every compiler, a stock with the cusp case
// of C1, and a reference for the distance to a tool that shares no code with the engine.
```

> [!abstract]- Full source (122 lines)
> ```cpp
> // Test helpers for cuts: numbers that are the same on every compiler, a stock with the cusp case
> // of C1, and a reference for the distance to a tool that shares no code with the engine.
> #pragma once
>
> #include <algorithm>
> #include <cmath>
> #include <cstdint>
> #include <vector>
>
> #include "fieldgeom/core/vec.h"
> #include "fieldgeom/graph/graph.h"
> #include "fieldgeom/process/stock.h"
> #include "fieldgeom/sweep/sweep.h"
>
> namespace fg::test {
>
> // SplitMix64: the same numbers from every standard library.
> struct Numbers {
>   std::uint64_t state;
>   explicit Numbers(std::uint64_t seed) : state(seed) {}
>   std::uint64_t next() {
>     std::uint64_t z = (state += 0x9E3779B97F4A7C15ULL);
>     z = (z ^ (z >> 30)) * 0xBF58476D1CE4E5B9ULL;
>     z = (z ^ (z >> 27)) * 0x94D049BB133111EBULL;
>     return z ^ (z >> 31);
>   }
>   double between(double lo, double hi) {
>     return lo + (hi - lo) * (static_cast<double>(next() >> 11) * 0x1.0p-53);
>   }
>   Vec3 in(const Vec3& lo, const Vec3& hi) {
>     const double x = between(lo.x, hi.x);
>     const double y = between(lo.y, hi.y);
>     return {x, y, between(lo.z, hi.z)};
>   }
> };
>
> // A cube with one corner at the origin.
> inline graph::NodeId cube(graph::Graph& g, double size) {
>   const graph::NodeId box = g.add(graph::Kind::Box, {}, {size, size, size});
>   return g.add(graph::Kind::Transform, {box}, {size / 2, size / 2, size / 2});
> }
>
> // The case of docs/specs/C1.md: a cube of 20 mm, a ball end of radius 2 mm, 41 moves along +x
> // from x = -4 to 24 at y = 8.0, 8.1, ..., 12.0, the tip at z = 19.
> inline std::vector<sweep::Move> cusp_moves() {
>   std::vector<sweep::Move> moves;
>   for (int j = 0; j <= 40; ++j) {
>     const double y = 8.0 + 0.1 * j;
>     moves.push_back({{-4.0, y, 19.0}, {24.0, y, 19.0}});
>   }
>   return moves;
> }
> inline process::Stock cusp_stock() {
>   graph::Graph g;
>   const graph::NodeId root = cube(g, 20.0);
>   process::Stock stock(g, root);
>   stock.cut(sweep::ball_end(2.0, 10.0), cusp_moves());
>   return stock;
> }
>
> // The distance from (r, z) to a tool of one stage with its tip at z = 0, from the outline of the
> // tool taken piece by piece: the flat of the end, the arc of the corner, the flank and the top.
> // Negative inside. Plain numbers, and none of the engine's formulas.
> inline double plain_tool(double radius, double corner, double length, double r, double z) {
>   const auto to_segment = [](double px, double py, double ax, double ay, double bx, double by) {
>     const double dx = bx - ax;
>     const double dy = by - ay;
>     const double len2 = dx * dx + dy * dy;
>     const double t =
>         len2 > 0.0 ? std::clamp(((px - ax) * dx + (py - ay) * dy) / len2, 0.0, 1.0) : 0.0;
>     return std::hypot(px - ax - t * dx, py - ay - t * dy);
>   };
>   r = std::fabs(r);
>   const double w = radius - corner;
>   double d = std::min({to_segment(r, z, 0.0, 0.0, w, 0.0),                // the flat of the end
>                        to_segment(r, z, radius, corner, radius, length),  // the flank
>                        to_segment(r, z, 0.0, length, radius, length)});   // the top
>   if (corner > 0.0) {
>     // The arc from (w, 0) to (radius, corner) about (w, corner).
>     const double ux = r - w;
>     const double uy = z - corner;
>     if (ux >= 0.0 && uy <= 0.0) {
>       d = std::min(d, std::fabs(std::hypot(ux, uy) - corner));
>     }
>   }
>   const bool in_corner = r > w && z < corner;
>   const bool inside = z >= 0.0 && z <= length && r <= radius &&
>                       (!in_corner || std::hypot(r - w, z - corner) <= corner);
>   return inside ? -d : d;
> }
>
> // The least of that distance over a straight move of the tip, at point p: places along the
> // move, then a search around the best of them. The distance along a straight move is convex, so
> // the least lies next to the best place, and the search closes in on it.
> inline double plain_swept(double radius, double corner, double length, const sweep::Move& mv,
>                           const Vec3& p) {
>   const auto at = [&](double t) {
>     const Vec3 q = p - (mv.from + t * (mv.to - mv.from));
>     return plain_tool(radius, corner, length, std::hypot(q.x, q.y), q.z);
>   };
>   constexpr int kPlaces = 24;
>   int best = 0;
>   double least = at(0.0);
>   for (int i = 1; i <= kPlaces; ++i) {
>     const double v = at(static_cast<double>(i) / kPlaces);
>     if (v < least) {
>       least = v;
>       best = i;
>     }
>   }
>   double a = std::max(0.0, static_cast<double>(best - 1) / kPlaces);
>   double b = std::min(1.0, static_cast<double>(best + 1) / kPlaces);
>   for (int round = 0; round < 70; ++round) {
>     const double x1 = a + (b - a) / 3.0;
>     const double x2 = b - (b - a) / 3.0;
>     const bool left = at(x1) < at(x2);
>     (left ? b : a) = left ? x2 : x1;
>   }
>   return std::min({least, at(a), at(b), at(0.5 * (a + b))});
> }
>
> }  // namespace fg::test
> ```
<!-- context:end -->

## Connections
- [[Numbers]] - `contains` [EXTRACTED]
- [[algorithm]] - `imports` [EXTRACTED]
- [[budget_test.cpp]] - `imports` [EXTRACTED]
- [[cmath]] - `imports` [EXTRACTED]
- [[cstdint]] - `imports` [EXTRACTED]
- [[cube()]] - `contains` [EXTRACTED]
- [[cusp_moves()]] - `contains` [EXTRACTED]
- [[cusp_stock()]] - `contains` [EXTRACTED]
- [[frames_test.cpp]] - `imports` [EXTRACTED]
- [[graph.h]] - `imports` [EXTRACTED]
- [[plain_swept()_1]] - `contains` [EXTRACTED]
- [[plain_tool()]] - `contains` [EXTRACTED]
- [[stock.h]] - `imports` [EXTRACTED]
- [[stock_test.cpp]] - `imports` [EXTRACTED]
- [[sweep.h]] - `imports` [EXTRACTED]
- [[sweep_test.cpp]] - `imports` [EXTRACTED]
- [[vec.h]] - `imports` [EXTRACTED]
- [[vector_167]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_367