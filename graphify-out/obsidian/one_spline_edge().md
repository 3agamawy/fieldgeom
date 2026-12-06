---
source_file: "tests/spline_test.cpp"
type: "code"
community: "Spline and Edge Tests"
location: "L141"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Spline_and_Edge_Tests
---

# one_spline_edge()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[spline_test.cpp]] · [tests/spline_test.cpp:141](vscode://file/C:/Users/3agamawy/fieldgeom/tests/spline_test.cpp:141)

```cpp
fg::brep::Model one_spline_edge(const BSplineCurve& s, double t0, double t1) {
  fg::brep::Curve c;
  c.kind = fg::brep::CurveKind::BSpline;
  c.spline = 0;
  fg::brep::Model m = one_edge(c, t0, t1);
  m.splines.push_back(s);
  return m;
}
```
<!-- context:end -->

## Connections
- [[BSplineCurve]] - `references` [EXTRACTED]
- [[Model]] - `references` [EXTRACTED]
- [[TEST()_10]] - `calls` [EXTRACTED]
- [[one_edge()]] - `calls` [EXTRACTED]
- [[spline_test.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Spline_and_Edge_Tests