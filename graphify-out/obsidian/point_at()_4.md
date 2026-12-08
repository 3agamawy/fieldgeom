---
source_file: "src/brep/tessellate.cpp"
type: "code"
community: "Community 72"
location: "L176"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_72
---

# point_at()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[tessellate.cpp]] · [src/brep/tessellate.cpp:176](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/tessellate.cpp:176)

```cpp
Vec3 point_at(const BSplineCurve& c, double t) noexcept {
  if (!usable(c)) return {};
  const std::uint32_t p = c.degree;
  t = std::clamp(t, low(c), high(c));
  // The stretch between two knots that holds t: the last k in [p, points - 1] with
  // knots[k] <= t.
  const auto from = c.knots.begin() + p;
  const auto to = c.knots.begin() + static_cast<std::ptrdiff_t>(c.points.size());
  std::size_t k = static_cast<std::size_t>(std::upper_bound(from, to, t) - c.knots.begin());
  k = std::clamp<std::size_t>(k, p + 1, c.points.size()) - 1;
  // At the curve's last parameter that stretch can be empty: the one before it ends there.
  while (k > p && !(c.knots[k + 1] > c.knots[k])) --k;
  // De Boor's scheme on the points times their weights, and on the weights.
  Vec3 d[kMaxDegree + 1];
  double w[kMaxDegree + 1];
  for (std::uint32_t j = 0; j <= p; ++j) {
    const std::size_t i = k - p + j;
    w[j] = c.weights.empty() ? 1.0 : c.weights[i];
    d[j] = w[j] * c.points[i];
  }
  for (std::uint32_t r = 1; r <= p; ++r) {
    for (std::uint32_t j = p; j >= r; --j) {
      const std::size_t i = k - p + j;
      const double span = c.knots[i + p - r + 1] - c.knots[i];
      const double a = span > 0.0 ? (t - c.knots[i]) / span : 0.0;
      d[j] = (1.0 - a) * d[j - 1] + a * d[j];
      w[j] = (1.0 - a) * w[j - 1] + a * w[j];
    }
  }
  return w[p] != 0.0 ? d[p] / w[p] : d[p];
}
```
<!-- context:end -->

## Connections
- [[BSplineCurve]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[conic_polyline()]] - `calls` [EXTRACTED]
- [[edge_polyline()]] - `calls` [EXTRACTED]
- [[high()_1]] - `calls` [EXTRACTED]
- [[is_closed()]] - `calls` [EXTRACTED]
- [[low()_1]] - `calls` [EXTRACTED]
- [[parameter_of()_1]] - `calls` [EXTRACTED]
- [[point_on()]] - `calls` [EXTRACTED]
- [[spline_polyline()]] - `calls` [EXTRACTED]
- [[stretch()]] - `calls` [EXTRACTED]
- [[tessellate.cpp]] - `contains` [EXTRACTED]
- [[usable()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_72