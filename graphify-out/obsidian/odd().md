---
source_file: "src/brep/trim.cpp"
type: "code"
community: "Community 232"
location: "L315"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_232
---

# odd()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[trim.cpp]] · [src/brep/trim.cpp:315](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/trim.cpp:315)

```cpp
// Does the path cross the face's boundary an odd number of times?
//
// On a face with many edges, whole groups of them are left out by the box around the group: when
// the box is clear of the path's plane, or no point of it can be on the path. An edge in such a
// box adds nothing to the count. Its ends are in the box too, so they are certainly on the side
// the box is on, also for the neighbouring edges that are looked at.
Tri odd(const FaceSet::Data& d, const PFace& f, const Path& path) {
  int count = 0;
  const auto clear = [&](const Box3& b) {
    if (f.nodes.empty()) {
      return false;  // with few edges the edges themselves are as quick to ask
    }
    const IVec3 box(b);
    const Interval side = dot(box - path.a, path.m);
    return side.lo() > 0.0 || side.hi() < 0.0 || on_path(path, box) == Tri::No;
  };
  const bool told = for_edges(d.edges, f, clear, [&](std::uint32_t i) {
    return cross_edge(d, d.edges[f.trim[i].edge], path, count);
  });
  return !told ? Tri::Maybe : ((count & 1) != 0 ? Tri::Yes : Tri::No);
}
```
<!-- context:end -->

## Connections
- [[dot-hi()]] - `calls` [INFERRED]
- [[dot-lo()]] - `calls` [INFERRED]
- [[Data_1]] - `references` [EXTRACTED]
- [[PFace]] - `references` [EXTRACTED]
- [[Path]] - `references` [EXTRACTED]
- [[Tri]] - `references` [EXTRACTED]
- [[cross_edge()]] - `calls` [EXTRACTED]
- [[dot()_3]] - `calls` [INFERRED]
- [[for_edges()]] - `calls` [INFERRED]
- [[in_plane()]] - `calls` [EXTRACTED]
- [[in_ruled()]] - `calls` [EXTRACTED]
- [[in_sphere()]] - `calls` [EXTRACTED]
- [[on_path()]] - `calls` [EXTRACTED]
- [[torus_along_ring()]] - `calls` [EXTRACTED]
- [[torus_to_ring()]] - `calls` [EXTRACTED]
- [[trim.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_232