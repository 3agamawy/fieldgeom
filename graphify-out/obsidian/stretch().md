---
source_file: "src/brep/tessellate.cpp"
type: "code"
community: "Community 55"
location: "L83"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_55
---

# stretch()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[tessellate.cpp]] · [src/brep/tessellate.cpp:83](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/tessellate.cpp:83)

```cpp
// Appends the curve from parameter a to b (either order), without the point at a.
bool stretch(const BSplineCurve& c, double a, double b, double tol, std::vector<Vec3>& out) {
  const double lo = std::max(std::min(a, b), low(c));
  const double hi = std::min(std::max(a, b), high(c));
  if (!(hi > lo)) return true;
  std::vector<double> ts;
  const auto at = [&c](double t) { return point_at(c, t); };
  // A curve of degree 1 is straight between its knots, with weights or without.
  const bool straight = c.degree == 1;
  for (std::size_t k = c.degree; k < c.points.size(); ++k) {
    const double s0 = std::max(c.knots[k], lo);
    const double s1 = std::min(c.knots[k + 1], hi);
    if (s1 > s0 && !cut(at, straight, s0, s1, tol, ts)) return false;
  }
  if (b >= a) {
    for (double t : ts) out.push_back(point_at(c, t));
  } else {
    for (std::size_t i = ts.size(); i-- > 1;) out.push_back(point_at(c, ts[i - 1]));
    out.push_back(point_at(c, lo));
  }
  return true;
}
```
<!-- context:end -->

## Connections
- [[BSplineCurve]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[cut()]] - `calls` [EXTRACTED]
- [[high()_1]] - `calls` [EXTRACTED]
- [[low()_1]] - `calls` [EXTRACTED]
- [[point_at()_3]] - `calls` [EXTRACTED]
- [[spline_polyline()]] - `calls` [EXTRACTED]
- [[tessellate.cpp]] - `contains` [EXTRACTED]
- [[vector_103]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_55