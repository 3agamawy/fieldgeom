---
source_file: "src/brep/face_set.cpp"
type: "code"
community: "Community 17"
location: "L481"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_17
---

# FaceSet::eval()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::FaceSet::eval` · in [[face_set.cpp]] · [src/brep/face_set.cpp:481](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set.cpp:481)

```cpp
FaceSetSample FaceSet::eval(const Vec3& p, const FaceSetQuery& query) const {
  const Data& d = *data_;
  FaceSetSample out;
  out.value = Interval::entire();
  out.gradient = Vec3{0.0, 0.0, 1.0};
  if (!is_finite(p) || d.info.unbounded != 0 || d.exact.empty()) {
    return out;
  }
  Scratch& s = scratch_for(d);

  // Every face that may hold the nearest point. The file's gaps can hide which of two features is
  // the nearer by up to twice what they add to each distance: every face and edge within that of
  // the nearest is asked for the side, so that two that disagree leave it to the rays.
  const double band = 2.0 * (d.slack + 64.0 * 2.3e-16 * norm(p));
  double best = kInf;
  const auto visit = [&](std::uint32_t index, bool prune) {
    const double reach = box_distance(d.faces[index].box, p);
    if (prune && reach > best + band) {
      return;
    }
    Hit h = hit_face(d, s, index, p, best);
    h.reach = reach;
    s.hits.push_back(h);
  };
  if (query.hierarchy) {
    s.stack.assign(1, 0U);
    while (!s.stack.empty()) {
      const Node& node = d.nodes[s.stack.back()];
      s.stack.pop_back();
      if (box_distance(node.box, p) > best + band) {
        continue;
      }
      if (node.child[0] == kNoIndex) {
        for (std::uint32_t i = 0; i < node.count; ++i) {
          visit(d.order[node.first + i], true);
        }
        continue;
      }
      const double left = box_distance(d.nodes[node.child[0]].box, p);
      const double right = box_distance(d.nodes[node.child[1]].box, p);
      // The nearer child is looked at first, which shrinks `best` soonest.
      s.stack.push_back(node.child[left <= right ? 1 : 0]);
      s.stack.push_back(node.child[left <= right ? 0 : 1]);
    }
  } else {
    for (const std::uint32_t index : d.exact) {
      visit(index, false);
    }
  }
  if (!(best < kInf)) {
    return out;
  }
  // The result is made from the faces whose box is within reach of the nearest point, taken in
  // the order of the faces. Which faces were looked at beyond those does not matter, so the
  // hierarchy cannot change a single bit of the answer.
  s.hits.erase(std::remove_if(s.hits.begin(), s.hits.end(),
                              [&](const Hit& h) { return h.reach > best + band; }),
               s.hits.end());
  std::sort(s.hits.begin(), s.hits.end(),
            [](const Hit& a, const Hit& b) { return a.face < b.face; });

  double lo = kInf;
  double won = kInf;
  const Hit* winner = nullptr;
  std::uint32_t winning_edge = kNoIndex;
  for (Hit& h : s.hits) {
    lo = std::min(lo, finish_hit(d, s, p, best, best + band, h));
    if (h.in == Tri::Yes && h.foot.distance.hi() < won) {
      won = h.foot.distance.hi();
      winner = &h;
      winning_edge = kNoIndex;
    }
    for (std::uint32_t i = 0; i < h.count; ++i) {
      const std::uint32_t edge = d.faces[h.face].trim[s.uses[h.first + i]].edge;
      const Nearest& n = near_of(d, s, edge, p);
      if (n.distance.hi() < won) {
        won = n.distance.hi();
        winner = &h;
        winning_edge = edge;
      }
```
*… 162 more lines: [src/brep/face_set.cpp:481-722](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set.cpp:481)*
<!-- context:end -->

## Connections
- [[dot-entire()]] - `calls` [EXTRACTED]
- [[dot-eval()_2]] - `calls` [EXTRACTED]
- [[dot-gaps_near()]] - `calls` [EXTRACTED]
- [[dot-hi()]] - `calls` [INFERRED]
- [[dot-lo()]] - `calls` [INFERRED]
- [[dot-mid()]] - `calls` [INFERRED]
- [[dot-on_crossing_surface()]] - `calls` [EXTRACTED]
- [[dot-unevaluated()]] - `calls` [EXTRACTED]
- [[FaceSet_1]] - `method` [EXTRACTED]
- [[FaceSetQuery]] - `references` [EXTRACTED]
- [[FaceSetSample]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[boundary_at()]] - `calls` [EXTRACTED]
- [[box_distance()]] - `calls` [EXTRACTED]
- [[by_rays()]] - `calls` [EXTRACTED]
- [[edge_sign()]] - `calls` [EXTRACTED]
- [[face_normal()]] - `calls` [INFERRED]
- [[face_set.cpp]] - `contains` [EXTRACTED]
- [[finish_hit()]] - `calls` [EXTRACTED]
- [[follow_ray()]] - `calls` [EXTRACTED]
- [[hit_face()]] - `calls` [EXTRACTED]
- [[inflate()]] - `calls` [INFERRED]
- [[near_of()]] - `calls` [EXTRACTED]
- [[scratch_for()]] - `calls` [EXTRACTED]
- [[sign_of()_1]] - `calls` [EXTRACTED]
- [[vertex_sign()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_17