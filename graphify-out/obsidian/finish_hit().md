---
source_file: "src/brep/face_set.cpp"
type: "code"
community: "Community 17"
location: "L156"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_17
---

# finish_hit()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_set.cpp]] · [src/brep/face_set.cpp:156](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set.cpp:156)

```cpp
// Collects the edges of a face that are within reach of the final `best`, says whether the
// nearest point may lie inside the face, and returns a lower bound of the distance to the face
// (which counts only as far as it is below `best`).
// `side_reach` (at least `best`): edges this near are collected too, for the side.
double finish_hit(const FaceSet::Data& d, Scratch& s, const Vec3& p, double best, double side_reach,
                  Hit& h) {
  const PFace& f = d.faces[h.face];
  const bool near_surface = h.foot.distance.lo() <= best;
  const bool freeform = f.free != nullptr;
  const double reach =
      std::max(side_reach, near_surface && !freeform ? std::max(best, h.foot.distance.hi()) : best);
  h.first = static_cast<std::uint32_t>(s.uses.size());
  for_edges(
      d.edges, f, [&](const Box3& box) { return box_distance(box, p) > reach; },
      [&](std::uint32_t i) {
        s.uses.push_back(i);
        return true;
      });
  h.count = static_cast<std::uint32_t>(s.uses.size()) - h.first;
  if (!f.nodes.empty()) {
    std::sort(s.uses.begin() + h.first, s.uses.end());
  }
  double lo = kInf;
  for (std::uint32_t i = 0; i < h.count; ++i) {
    lo = std::min(lo, near_of(d, s, f.trim[s.uses[h.first + i]].edge, p).distance.lo());
  }
  if (!near_surface) {
    return lo;
  }
  // No: the point that was tested is a nearest point of the surface only up to rounding. If the
  // true one is inside the face after all, the boundary passes between the two, no farther from
  // p than the tested point is.
  // (A freeform face keeps clear of its boundary by more than that.)
  h.interior = h.in != Tri::No || (!freeform && lo <= h.foot.distance.hi());
  return h.interior ? std::min(lo, h.foot.distance.lo()) : lo;
}
```
<!-- context:end -->

## Connections
- [[Data_1]] - `references` [EXTRACTED]
- [[FaceSeteval()]] - `calls` [EXTRACTED]
- [[Hit]] - `references` [EXTRACTED]
- [[Scratch_1]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[box_distance()]] - `calls` [EXTRACTED]
- [[face_set.cpp]] - `contains` [EXTRACTED]
- [[for_edges()]] - `calls` [INFERRED]
- [[near_of()_1]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_17