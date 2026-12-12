---
source_file: "tests/seam_free_test.cpp"
type: "code"
community: "Community 301"
location: "L304"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_301
---

# refit()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[seam_free_test.cpp]] · [tests/seam_free_test.cpp:304](vscode://file/C:/Users/3agamawy/fieldgeom/tests/seam_free_test.cpp:304)

```cpp
// ------------------------------------------------------------------------------- STEP seams
// Sets the parameters of an edge on a circle or an ellipse again from its vertices, as the reader
// does after reading.
void refit(const brep::Model& m, brep::Edge& e) {
  const brep::Curve& c = m.curves[e.curve];
  e.t0 = brep::parameter_of(c, m.vertices[e.v0].point);
  e.t1 = brep::parameter_of(c, m.vertices[e.v1].point);
  if (e.v0 == e.v1) {
    e.t1 = e.t0 + (e.same_sense ? 2 * kTurnPi : -2 * kTurnPi);
  } else if (e.same_sense && e.t1 <= e.t0) {
    e.t1 += 2 * kTurnPi;
  } else if (!e.same_sense && e.t1 >= e.t0) {
    e.t1 -= 2 * kTurnPi;
  }
}
```
<!-- context:end -->

## Connections
- [[Edge_16]] - `references` [EXTRACTED]
- [[Model_26]] - `references` [EXTRACTED]
- [[seam_free_test.cpp]] - `contains` [EXTRACTED]
- [[seams_elsewhere()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_301