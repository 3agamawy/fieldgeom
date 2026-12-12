---
source_file: "src/brep/patch.cpp"
type: "code"
community: "Community 116"
location: "L239"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_116
---

# boundary_points()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[patch.cpp]] · [src/brep/patch.cpp:239](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/patch.cpp:239)

```cpp
// Points along the face's boundary. Empty: nothing bounds it, or an edge cannot be followed.
std::vector<Vec3> boundary_points(const Model& m, const Face& face) {
  std::vector<Vec3> out;
  for (const Loop& loop : face.loops) {
    if (loop.coedges.empty() && loop.vertex < m.vertices.size()) {
      out.push_back(m.vertices[loop.vertex].point);
    }
    for (const CoEdge& ce : loop.coedges) {
      if (ce.edge >= m.edges.size()) {
        return {};
      }
      const Edge& e = m.edges[ce.edge];
      const int steps = steps_along(m, e);
      for (int k = 0; k <= steps; ++k) {
        Vec3 p;
        if (!point_on(m, e, e.t0 + (e.t1 - e.t0) * k / std::max(steps, 1), p) || !is_finite(p)) {
          return {};
        }
        out.push_back(p);
      }
    }
  }
  return out;
}
```
<!-- context:end -->

## Connections
- [[Face_3]] - `references` [EXTRACTED]
- [[Model_3]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[boundary_corners()]] - `calls` [EXTRACTED]
- [[is_finite()]] - `calls` [INFERRED]
- [[keep_one_stretch()]] - `calls` [EXTRACTED]
- [[patch.cpp]] - `contains` [EXTRACTED]
- [[point_on()]] - `calls` [INFERRED]
- [[steps_along()]] - `calls` [INFERRED]
- [[vector_9]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_116