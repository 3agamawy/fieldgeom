---
source_file: "src/brep/tessellate.cpp"
type: "code"
community: "Community 173"
location: "L125"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_173
---

# conic_polyline()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[tessellate.cpp]] · [src/brep/tessellate.cpp:125](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/tessellate.cpp:125)

```cpp
// A hyperbola or a parabola edge: one smooth stretch.
bool conic_polyline(const Curve& c, const Edge& e, double tol, std::vector<Vec3>& out) {
  const auto at = [&c](double t) { return point_at(c, t); };
  const double lo = std::min(e.t0, e.t1);
  const double hi = std::max(e.t0, e.t1);
  const std::size_t first = out.size();
  std::vector<double> ts;
  bool good = !(hi > lo) || cut(at, false, lo, hi, tol, ts);
  out.push_back(at(e.t0));
  if (e.t1 >= e.t0) {
    for (double t : ts) out.push_back(at(t));
  } else {
    for (std::size_t i = ts.size(); i-- > 1;) out.push_back(at(ts[i - 1]));
    out.push_back(at(lo));
  }
  if (out.size() == first + 1) out.push_back(out.back());  // an edge of no length
  for (std::size_t i = first; good && i < out.size(); ++i) good = is_finite(out[i]);
  if (!good) out.resize(first);
  return good;
}
```
<!-- context:end -->

## Connections
- [[Curve_7]] - `references` [EXTRACTED]
- [[Edge_9]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[cut()]] - `calls` [EXTRACTED]
- [[edge_polyline()]] - `calls` [EXTRACTED]
- [[point_at()_1]] - `calls` [EXTRACTED]
- [[tessellate.cpp]] - `contains` [EXTRACTED]
- [[vector_35]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_173