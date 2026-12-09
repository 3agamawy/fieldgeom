---
source_file: "src/brep/face_set.cpp"
type: "code"
community: "Community 17"
location: "L224"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_17
---

# follow_ray()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_set.cpp]] · [src/brep/face_set.cpp:224](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set.cpp:224)

```cpp
// Follows a ray from p and counts how often it passes through the surface. With `turns`, a passage
// out of the material counts 1 and one into it -1: their sum is how many times the surface goes
// around p. A ray that touches a surface, or passes too close to the boundary of a face to tell
// which face it went through, is given up and the next direction is tried. False: no direction has
// an answer.
bool follow_ray(const FaceSet::Data& d, Scratch& s, const Vec3& p, bool turns, int& count) {
  if (d.info.unbounded != 0 || !d.info.closed) {
    return false;
  }
  const double pad = 1e-9 * (1.0 + d.reach);
  const double margin = 4.0 * d.info.tolerance;
  // Two faces of a file with gaps may disagree about where their common edge runs: a ray that
  // passes that close to it may go through both of them or through neither. So a ray is given up
  // beside a face as well as on it.
  const auto clear_of_edges = [&](const PFace& f, const Vec3& at) {
    return !(margin > 0.0) ||
           for_edges(
               d.edges, f, [&](const Box3& box) { return box_distance(box, at) > margin; },
               [&](std::uint32_t i) {
                 return nearest_on(d, d.edges[f.trim[i].edge], at).distance.lo() > margin;
               });
  };
  for (const Vec3& way : kRays) {
    count = 0;
    bool ok = true;
    for (const std::uint32_t index : d.boxes) {
      ok = ok && !ray_may_meet(d.faces[index].box, p, way, pad + margin);
    }
    if (!ok) {
      continue;
    }
    // The faces whose box the ray may meet, in their own order.
    s.met.clear();
    s.stack.assign(d.nodes.empty() ? 0 : 1, 0U);
    while (!s.stack.empty()) {
      const Node& node = d.nodes[s.stack.back()];
      s.stack.pop_back();
      if (!ray_may_meet(node.box, p, way, pad + margin)) {
        continue;
      }
      if (node.child[0] != kNoIndex) {
        s.stack.push_back(node.child[0]);
        s.stack.push_back(node.child[1]);
        continue;
      }
      for (std::uint32_t i = 0; i < node.count; ++i) {
        if (ray_may_meet(d.faces[d.order[node.first + i]].box, p, way, pad + margin)) {
          s.met.push_back(d.order[node.first + i]);
        }
      }
    }
    std::sort(s.met.begin(), s.met.end());
    for (std::size_t k = 0; k < s.met.size() && ok; ++k) {
      const PFace& f = d.faces[s.met[k]];
      if (f.free != nullptr) {
        if (!turns) {
          // No crossings are counted on a freeform face.
          for (const Box3& part : f.parts) {
            ok = ok && !ray_may_meet(part, p, way, pad + margin);
          }
          continue;
        }
        ok = f.free->crossings(p, way, pad + margin, s.through);
        for (std::size_t i = 0; i < s.through.size() && ok; ++i) {
          const PatchCrossing& x = s.through[i];
          ok = x.in != Tri::Maybe && clear_of_edges(f, x.at);
          count += x.in == Tri::Yes ? (f.sense > 0.0 ? x.side : -x.side) : 0;
        }
        continue;
      }
      bool starts_on = false;
      if (!ray_hits(f.g, p, way, s.ray, &starts_on)) {
        ok = false;
        break;
      }
      if (starts_on) {
        // p lies on this face's surface. Beside the face that is no crossing. On the face, p
        // is on the solid's own surface and has no side to find.
        const Foot here = foot(f.g, p);
        if (!(here.distance.lo() > 0.0) && in_trim(d, f, here.point) != Tri::No) {
```
*… 28 more lines: [src/brep/face_set.cpp:219-326](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set.cpp:219)*
<!-- context:end -->

## Connections
- [[dot-in_trim()]] - `calls` [INFERRED]
- [[dot-lo()]] - `calls` [INFERRED]
- [[dot-mid()]] - `calls` [INFERRED]
- [[Data_2]] - `references` [EXTRACTED]
- [[FaceSeteval()]] - `calls` [EXTRACTED]
- [[FaceSeton_crossing_surface()]] - `calls` [EXTRACTED]
- [[PatchFace]] - `references` [INFERRED]
- [[Scratch_1]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[boundary_at()]] - `calls` [EXTRACTED]
- [[box_distance()]] - `calls` [EXTRACTED]
- [[by_rays()]] - `calls` [EXTRACTED]
- [[face_normal()]] - `calls` [INFERRED]
- [[face_set.cpp]] - `contains` [EXTRACTED]
- [[foot_6]] - `calls` [EXTRACTED]
- [[for_edges()]] - `calls` [INFERRED]
- [[nearest_on()_1]] - `calls` [INFERRED]
- [[ray_hits()]] - `calls` [INFERRED]
- [[ray_may_meet()]] - `calls` [INFERRED]
- [[sign_of()_1]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_17