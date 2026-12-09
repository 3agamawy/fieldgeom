---
source_file: "src/brep/face_set_build.cpp"
type: "code"
community: "Community 240"
location: "L1453"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_240
---

# face_gap()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_set_build.cpp]] · [src/brep/face_set_build.cpp:1453](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set_build.cpp:1453)

```cpp
// The largest gap of a face's edges and vertices, as brep::check measured them. Infinite where
// one of them is not known.
double face_gap(const Model& m, const ModelCheck& c, std::uint32_t face) {
  constexpr double kUnknown = std::numeric_limits<double>::infinity();
  if (face >= m.faces.size()) {
    return kUnknown;
  }
  double gap = 0.0;
  const auto vertex = [&](std::uint32_t v) {
    gap = std::max(gap, v < c.vertex_gap.size() ? c.vertex_gap[v] : kUnknown);
  };
  for (const Loop& loop : m.faces[face].loops) {
    if (loop.coedges.empty()) {
      vertex(loop.vertex);
    }
    for (const CoEdge& ce : loop.coedges) {
      if (ce.edge >= m.edges.size() || ce.edge >= c.edge_gap.size()) {
        return kUnknown;
      }
      gap = std::max(gap, c.edge_gap[ce.edge]);
      vertex(m.edges[ce.edge].v0);
      vertex(m.edges[ce.edge].v1);
    }
  }
  return gap;
}
```
<!-- context:end -->

## Connections
- [[FaceSetbuild_with()]] - `calls` [EXTRACTED]
- [[Model_18]] - `references` [EXTRACTED]
- [[ModelCheck]] - `references` [EXTRACTED]
- [[face_set_build.cpp]] - `contains` [EXTRACTED]
- [[uint32_t_32]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_240