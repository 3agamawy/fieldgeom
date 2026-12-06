---
source_file: "tests/spline_test.cpp"
type: "code"
community: "Spline and Edge Tests"
location: "L129"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Spline_and_Edge_Tests
---

# one_edge()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[spline_test.cpp]] · [tests/spline_test.cpp:129](vscode://file/C:/Users/3agamawy/fieldgeom/tests/spline_test.cpp:129)

```cpp
// A model that holds one curve and one edge on it.
fg::brep::Model one_edge(const fg::brep::Curve& c, double t0, double t1) {
  fg::brep::Model m;
  m.curves.push_back(c);
  fg::brep::Edge e;
  e.curve = 0;
  e.t0 = t0;
  e.t1 = t1;
  e.same_sense = t1 >= t0;
  m.edges.push_back(e);
  return m;
}
```
<!-- context:end -->

## Connections
- [[Curve]] - `references` [EXTRACTED]
- [[Model]] - `references` [EXTRACTED]
- [[TEST()_10]] - `calls` [EXTRACTED]
- [[one_spline_edge()]] - `calls` [EXTRACTED]
- [[spline_test.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Spline_and_Edge_Tests