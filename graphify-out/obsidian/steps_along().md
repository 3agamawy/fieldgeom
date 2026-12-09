---
source_file: "src/brep/tessellate.cpp"
type: "code"
community: "Community 173"
location: "L166"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Community_173
---

# steps_along()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[tessellate.cpp]] · [src/brep/tessellate.cpp:166](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/tessellate.cpp:166)

```cpp
int steps_along(const Model& m, const Edge& e) noexcept {
  if (e.curve >= m.curves.size()) return 0;
  const Curve& c = m.curves[e.curve];
  if (is_conic(c.kind)) return 16;
  if (c.kind != CurveKind::BSpline || c.spline >= m.splines.size()) return 0;
  const BSplineCurve& s = m.splines[c.spline];
  if (!usable(s)) return 0;
  return static_cast<int>(std::min<std::size_t>(16 * (s.points.size() - s.degree), 4096));
}
```
<!-- context:end -->

## Connections
- [[dot-freeform()_1]] - `calls` [INFERRED]
- [[Edge_7]] - `references` [EXTRACTED]
- [[Model_27]] - `references` [EXTRACTED]
- [[boundary_points()]] - `calls` [INFERRED]
- [[check()]] - `calls` [INFERRED]
- [[is_conic()]] - `calls` [INFERRED]
- [[planar_area()]] - `calls` [INFERRED]
- [[tessellate.cpp]] - `contains` [EXTRACTED]
- [[usable()]] - `calls` [EXTRACTED]

#graphify/code #graphify/INFERRED #community/Community_173