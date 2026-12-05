---
source_file: "src/brep/tessellate.cpp"
type: "code"
community: "Edge Tessellation"
location: "L156"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Edge_Tessellation
---

# parameter_of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[tessellate.cpp]] · [src/brep/tessellate.cpp:156](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/tessellate.cpp:156)

```cpp
double parameter_of(const BSplineCurve& c, Vec3 p) noexcept {
  if (!usable(c)) return 0.0;
  const double lo = low(c);
  const double hi = high(c);
  const auto far = [&](double t) {
    const Vec3 q = point_at(c, t) - p;
    return dot(q, q);
  };
  // The nearest of evenly spread samples, eight or more to each stretch between knots.
  const std::size_t spans = c.points.size() - c.degree;
  const std::size_t n = std::min<std::size_t>(65536, 8 * spans + 16);
  const double step = (hi - lo) / static_cast<double>(n);
  std::size_t best = 0;
  double best_d = INFINITY;
  for (std::size_t i = 0; i <= n; ++i) {
    const double d = far(lo + step * static_cast<double>(i));
    if (d < best_d) {
      best_d = d;
      best = i;
    }
  }
  // Narrowed between its two neighbours.
  double a = std::max(lo, lo + step * (static_cast<double>(best) - 1.0));
  double b = std::min(hi, lo + step * (static_cast<double>(best) + 1.0));
  for (int i = 0; i < 64; ++i) {
    const double m1 = a + (b - a) / 3;
    const double m2 = b - (b - a) / 3;
    if (far(m1) <= far(m2)) {
      b = m2;
    } else {
      a = m1;
    }
  }
  // An end of the curve wins when it is as near: a vertex at an end gets the end exactly.
  double t = 0.5 * (a + b);
  double d = far(t);
  if (far(lo) <= d) {
    t = lo;
    d = far(lo);
  }
  if (far(hi) < d) t = hi;
  return t;
}
```
<!-- context:end -->

## Connections
- [[BSplineCurve]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[dot()_2]] - `calls` [INFERRED]
- [[high()_1]] - `calls` [EXTRACTED]
- [[low()_1]] - `calls` [EXTRACTED]
- [[point_at()]] - `calls` [EXTRACTED]
- [[tessellate.cpp]] - `contains` [EXTRACTED]
- [[usable()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Edge_Tessellation