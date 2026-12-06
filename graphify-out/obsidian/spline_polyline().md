---
source_file: "src/brep/tessellate.cpp"
type: "code"
community: "Edge Tessellation"
location: "L103"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Edge_Tessellation
---

# spline_polyline()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[tessellate.cpp]] · [src/brep/tessellate.cpp:103](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/tessellate.cpp:103)

```cpp
bool spline_polyline(const BSplineCurve& s, const Edge& e, double tol, std::vector<Vec3>& out) {
  const double lo = low(s);
  const double hi = high(s);
  const std::size_t first = out.size();
  out.push_back(point_at(s, std::clamp(e.t0, lo, hi)));
  bool good = true;
  if (e.t1 > hi) {  // upwards over the place where a closed curve starts
    good = stretch(s, e.t0, hi, tol, out) && stretch(s, lo, e.t1 - (hi - lo), tol, out);
  } else if (e.t1 < lo) {  // downwards over it
    good = stretch(s, e.t0, lo, tol, out) && stretch(s, hi, e.t1 + (hi - lo), tol, out);
  } else {
    good = stretch(s, e.t0, e.t1, tol, out);
  }
  if (good && out.size() == first + 1) out.push_back(out.back());  // an edge of no length
  for (std::size_t i = first; good && i < out.size(); ++i) good = is_finite(out[i]);
  if (!good) out.resize(first);
  return good;
}
```
<!-- context:end -->

## Connections
- [[BSplineCurve]] - `references` [EXTRACTED]
- [[Edge]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[edge_polyline()]] - `calls` [EXTRACTED]
- [[high()_1]] - `calls` [EXTRACTED]
- [[is_finite()]] - `calls` [INFERRED]
- [[low()_1]] - `calls` [EXTRACTED]
- [[point_at()]] - `calls` [EXTRACTED]
- [[stretch()]] - `calls` [EXTRACTED]
- [[tessellate.cpp]] - `contains` [EXTRACTED]
- [[vector_27]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Edge_Tessellation