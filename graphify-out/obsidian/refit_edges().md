---
source_file: "tests/face_set_test.cpp"
type: "code"
community: "Exchange-File Records"
location: "L488"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Exchange-File_Records
---

# refit_edges()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_set_test.cpp]] · [tests/face_set_test.cpp:488](vscode://file/C:/Users/3agamawy/fieldgeom/tests/face_set_test.cpp:488)

```cpp
// ----------------------------------------------------------------------------- criterion 15
// Sets every edge's parameters again from its vertices, as the reader does after reading.
void refit_edges(fg::brep::Model& m) {
  for (fg::brep::Edge& e : m.edges) {
    const fg::brep::Curve& c = m.curves[e.curve];
    e.t0 = fg::brep::parameter_of(c, m.vertices[e.v0].point);
    e.t1 = fg::brep::parameter_of(c, m.vertices[e.v1].point);
    if (c.kind == fg::brep::CurveKind::Line) {
      continue;
    }
    if (e.v0 == e.v1) {
      e.t1 = e.t0 + (e.same_sense ? 2 * kPi : -2 * kPi);
    } else if (e.same_sense && e.t1 <= e.t0) {
      e.t1 += 2 * kPi;
    } else if (!e.same_sense && e.t1 >= e.t0) {
      e.t1 -= 2 * kPi;
    }
  }
}
```
<!-- context:end -->

## Connections
- [[Model]] - `references` [EXTRACTED]
- [[TEST()_12]] - `calls` [EXTRACTED]
- [[face_set_test.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Exchange-File_Records