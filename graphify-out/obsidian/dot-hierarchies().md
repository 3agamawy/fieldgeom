---
source_file: "src/brep/face_set_build.cpp"
type: "code"
community: "Community 151"
location: "L916"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_151
---

# .hierarchies()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_set_build.cpp]] · [src/brep/face_set_build.cpp:916](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set_build.cpp:916)

```cpp
  // The boxes of the edges, and the hierarchies over the faces and over each large face's edges.
  void hierarchies() {
    for (std::size_t i = 0; i < d.edges.size(); ++i) {
      PEdge& e = d.edges[i];
      e.box = Box3::everything();
      if (edge_why[i] != nullptr) {
        continue;
      }
      const Vec3 a = d.vertices[e.v0].point;
      const Vec3 b = d.vertices[e.v1].point;
      const Box3 curve = e.pieces == kNoIndex ? stretch_box(e.st) : d.curves[e.pieces].box;
      e.box = hull(curve, hull(Box3{a, a}, Box3{b, b}));
    }
    for (PFace& f : d.faces) {
      if (f.trim.size() > kFlatTrim) {
        f.order.resize(f.trim.size());
        for (std::uint32_t i = 0; i < f.order.size(); ++i) {
          f.order[i] = i;
        }
        grow(f.nodes, f.order, 0, static_cast<std::uint32_t>(f.order.size()),
             [&](std::uint32_t i) -> const Box3& { return d.edges[f.trim[i].edge].box; });
      }
    }
    if (!d.exact.empty()) {
      d.order = d.exact;
      grow(d.nodes, d.order, 0, static_cast<std::uint32_t>(d.order.size()),
           [&](std::uint32_t i) -> const Box3& { return d.faces[i].box; });
    }
  }
```
<!-- context:end -->

## Connections
- [[dot-everything()]] - `calls` [EXTRACTED]
- [[dot-run()_4]] - `calls` [EXTRACTED]
- [[Builder_2]] - `method` [EXTRACTED]
- [[grow()]] - `calls` [EXTRACTED]
- [[hull()]] - `calls` [INFERRED]
- [[stretch_box()]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_151