---
source_file: "src/brep/tessellate.cpp"
type: "code"
community: "Community 55"
location: "L147"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_55
---

# point_on()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[tessellate.cpp]] · [src/brep/tessellate.cpp:147](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/tessellate.cpp:147)

```cpp
bool point_on(const Model& m, const Edge& e, double t, Vec3& out) noexcept {
  if (e.curve >= m.curves.size()) return false;
  const Curve& c = m.curves[e.curve];
  if (is_conic(c.kind)) {
    out = point_at(c, t);
    return true;
  }
  if (c.kind != CurveKind::BSpline || c.spline >= m.splines.size()) return false;
  const BSplineCurve& s = m.splines[c.spline];
  if (!usable(s)) return false;
  if (t > high(s)) {
    t -= high(s) - low(s);
  } else if (t < low(s)) {
    t += high(s) - low(s);
  }
  out = point_at(s, t);
  return true;
}
```
<!-- context:end -->

## Connections
- [[dot-freeform()_1]] - `calls` [INFERRED]
- [[Edge_19]] - `references` [EXTRACTED]
- [[Model_36]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[boundary_points()]] - `calls` [INFERRED]
- [[check()]] - `calls` [INFERRED]
- [[high()]] - `calls` [EXTRACTED]
- [[is_conic()]] - `calls` [INFERRED]
- [[low()_1]] - `calls` [EXTRACTED]
- [[planar_area()]] - `calls` [INFERRED]
- [[point_at()_3]] - `calls` [EXTRACTED]
- [[rewrite()]] - `calls` [INFERRED]
- [[tessellate.cpp]] - `contains` [EXTRACTED]
- [[usable()_1]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_55