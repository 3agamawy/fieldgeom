---
source_file: "tests/cut_support.h"
type: "code"
community: "Community 367"
location: "L95"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_367
---

# plain_swept()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[cut_support.h]] · [tests/cut_support.h:95](vscode://file/C:/Users/3agamawy/fieldgeom/tests/cut_support.h:95)

```cpp
// The least of that distance over a straight move of the tip, at point p: places along the
// move, then a search around the best of them. The distance along a straight move is convex, so
// the least lies next to the best place, and the search closes in on it.
inline double plain_swept(double radius, double corner, double length, const sweep::Move& mv,
                          const Vec3& p) {
  const auto at = [&](double t) {
    const Vec3 q = p - (mv.from + t * (mv.to - mv.from));
    return plain_tool(radius, corner, length, std::hypot(q.x, q.y), q.z);
  };
  constexpr int kPlaces = 24;
  int best = 0;
  double least = at(0.0);
  for (int i = 1; i <= kPlaces; ++i) {
    const double v = at(static_cast<double>(i) / kPlaces);
    if (v < least) {
      least = v;
      best = i;
    }
  }
  double a = std::max(0.0, static_cast<double>(best - 1) / kPlaces);
  double b = std::min(1.0, static_cast<double>(best + 1) / kPlaces);
  for (int round = 0; round < 70; ++round) {
    const double x1 = a + (b - a) / 3.0;
    const double x2 = b - (b - a) / 3.0;
    const bool left = at(x1) < at(x2);
    (left ? b : a) = left ? x2 : x1;
  }
  return std::min({least, at(a), at(b), at(0.5 * (a + b))});
}
```
<!-- context:end -->

## Connections
- [[Move_8]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[cut_support.h]] - `contains` [EXTRACTED]
- [[plain_tool()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_367