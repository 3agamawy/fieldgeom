---
source_file: "src/brep/face_set_build.cpp"
type: "code"
community: "Community 151"
location: "L1329"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_151
---

# corner_middle()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_set_build.cpp]] · [src/brep/face_set_build.cpp:1329](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set_build.cpp:1329)

```cpp
// The middle of the corners of a face, or false when it has none. Near the face, and on it when
// the face is flat and its corners go round a convex outline.
bool corner_middle(const Model& m, std::uint32_t face, Vec3& out) {
  if (face >= m.faces.size()) {
    return false;
  }
  Vec3 sum;
  std::size_t n = 0;
  const auto add = [&](std::uint32_t v) {
    if (v < m.vertices.size()) {
      sum = sum + m.vertices[v].point;
      ++n;
    }
  };
  for (const Loop& loop : m.faces[face].loops) {
    if (loop.coedges.empty()) {
      add(loop.vertex);
    }
    for (const CoEdge& ce : loop.coedges) {
      if (ce.edge < m.edges.size()) {
        add(ce.reversed ? m.edges[ce.edge].v1 : m.edges[ce.edge].v0);
      }
    }
  }
  if (n == 0) {
    return false;
  }
  out = sum / static_cast<double>(n);
  return true;
}
```
<!-- context:end -->

## Connections
- [[dot-found()]] - `calls` [EXTRACTED]
- [[Model_6]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[face_set_build.cpp]] - `contains` [EXTRACTED]
- [[uint32_t_16]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_151