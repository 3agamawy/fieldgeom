---
source_file: "tests/brep_support.h"
type: "code"
community: "Exchange-File Records"
location: "L152"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Exchange-File_Records
---

# loop_points()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brep_support.h]] · [tests/brep_support.h:152](vscode://file/C:/Users/3agamawy/fieldgeom/tests/brep_support.h:152)

```cpp
// ------------------------------------------------------------------- the slow in-trim test
// One loop of a face as points in space, about `per_edge` on every edge, in the loop's direction.
inline std::vector<Vec3> loop_points(const brep::Model& m, const brep::Loop& loop, int per_edge) {
  std::vector<Vec3> out;
  for (const brep::CoEdge& ce : loop.coedges) {
    const brep::Edge& e = m.edges[ce.edge];
    const brep::Curve& c = m.curves[e.curve];
    for (int i = 0; i < per_edge; ++i) {
      const double u = (i + 0.0) / per_edge;
      const double t = ce.reversed ? e.t1 + (e.t0 - e.t1) * u : e.t0 + (e.t1 - e.t0) * u;
      out.push_back(brep::point_at(c, t));
    }
  }
  return out;
}
```
<!-- context:end -->

## Connections
- [[Loop]] - `references` [EXTRACTED]
- [[Model]] - `references` [EXTRACTED]
- [[TEST()_11]] - `calls` [INFERRED]
- [[Vec3]] - `references` [EXTRACTED]
- [[brep_support.h]] - `contains` [EXTRACTED]
- [[face_cloud()]] - `calls` [EXTRACTED]
- [[to_boundary()]] - `calls` [EXTRACTED]
- [[vector_37]] - `references` [EXTRACTED]
- [[winding()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Exchange-File_Records