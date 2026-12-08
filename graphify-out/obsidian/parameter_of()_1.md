---
source_file: "src/brep/tessellate.cpp"
type: "code"
community: "Community 72"
location: "L208"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_72
---

# parameter_of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[tessellate.cpp]] · [src/brep/tessellate.cpp:208](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/tessellate.cpp:208)

```cpp
double parameter_of(const BSplineCurve& c, Vec3 p) noexcept {
  if (!usable(c)) return 0.0;
  const double lo = low(c);
  const double hi = high(c);
  const auto far = [&](double t) {
    const Vec3 q = point_at(c, t) - p;
    return dot(q, q);
  };
  // Evenly spread samples, eight or more to each stretch between knots.
  const std::size_t spans = c.points.size() - c.degree;
  const std::size_t n = std::min<std::size_t>(65536, 8 * spans + 16);
  const double step = (hi - lo) / static_cast<double>(n);
  std::vector<double> sampled(n + 1);
  for (std::size_t i = 0; i <= n; ++i) {
    sampled[i] = far(lo + step * static_cast<double>(i));
  }
  // Every sample that is no farther than its neighbours is narrowed between them, and the
  // nearest of the results is taken, the first one when two are as near. One sample is not
  // enough: where a closed curve starts and ends, the first and the last sample are the same
  // point, and a point just before that place is near both and nearest only before the end.
  std::vector<std::size_t> low_points;
  for (std::size_t i = 0; i <= n; ++i) {
    if (!(i > 0 && sampled[i - 1] < sampled[i]) && !(i < n && sampled[i + 1] < sampled[i])) {
      low_points.push_back(i);
    }
  }
  // Seen from the centre of an arc every sample is as near as the next: the eight nearest do.
  if (low_points.size() > 8) {
    std::stable_sort(low_points.begin(), low_points.end(),
                     [&](std::size_t i, std::size_t j) { return sampled[i] < sampled[j]; });
    low_points.resize(8);
    std::sort(low_points.begin(), low_points.end());
  }
  double t = lo;
  double d = INFINITY;
  for (const std::size_t i : low_points) {
    double a = std::max(lo, lo + step * (static_cast<double>(i) - 1.0));
    double b = std::min(hi, lo + step * (static_cast<double>(i) + 1.0));
    for (int k = 0; k < 64; ++k) {
      const double m1 = a + (b - a) / 3;
      const double m2 = b - (b - a) / 3;
      if (far(m1) <= far(m2)) {
        b = m2;
      } else {
        a = m1;
      }
    }
    const double here = far(0.5 * (a + b));
    if (here < d) {
      d = here;
      t = 0.5 * (a + b);
    }
  }
  // An end of the curve wins when it is as near: a vertex at an end gets the end exactly.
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
- [[high()_1]] - `calls` [EXTRACTED]
- [[low()_1]] - `calls` [EXTRACTED]
- [[point_at()_4]] - `calls` [EXTRACTED]
- [[tessellate.cpp]] - `contains` [EXTRACTED]
- [[usable()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_72