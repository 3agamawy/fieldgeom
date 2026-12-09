---
source_file: "src/brep/face_set.cpp"
type: "code"
community: "Community 151"
location: "L122"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_151
---

# hit_face()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_set.cpp]] · [src/brep/face_set.cpp:122](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set.cpp:122)

```cpp
// Looks at one face and brings `best` down to its distance, if that is smaller. A surface that is
// farther away as a whole than something already found cannot be nearest inside its face, so then
// the trim test is not made. Neither that nor the order the faces are looked at in can change the
// final `best`: the feature it comes from is never out of reach.
Hit hit_face(const FaceSet::Data& d, Scratch& s, std::uint32_t index, const Vec3& p, double& best) {
  const PFace& f = d.faces[index];
  Hit h;
  h.face = index;
  if (f.free != nullptr) {
    // The face is asked with the distance to its own edges and nothing else, so that its answer
    // does not depend on what was looked at before.
    double edge = kInf;
    try_edges(d, s, f, p, edge);
    const PatchFoot at = f.free->nearest(p, edge);
    best = std::min({best, edge, at.hi});
    h.in = !(at.lo < kInf) ? Tri::No : (at.hi < kInf ? Tri::Yes : Tri::Maybe);
    h.foot.distance = Interval(at.lo, at.hi);
    h.foot.point = inflate(IVec3(at.at), f.free->surface().error + 1e-13 * (1.0 + d.reach));
    h.foot.side = at.side != 0 ? Interval(at.side) : Interval(-1.0, 1.0);
    h.foot.normal = IVec3(at.normal);
    return h;
  }
  h.foot = foot(f.g, p);
  try_edges(d, s, f, p, best);
  if (h.foot.distance.lo() <= best) {
    h.in = in_trim(d, f, h.foot.point);
    if (h.in == Tri::Yes) {
      best = std::min(best, h.foot.distance.hi());
    }
  }
  return h;
}
```
<!-- context:end -->

## Connections
- [[dot-in_trim()]] - `calls` [INFERRED]
- [[dot-surface()_5]] - `calls` [INFERRED]
- [[Data_1]] - `references` [EXTRACTED]
- [[FaceSeteval()]] - `calls` [EXTRACTED]
- [[Hit]] - `references` [EXTRACTED]
- [[PatchFace]] - `references` [INFERRED]
- [[Scratch_1]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[face_set.cpp]] - `contains` [EXTRACTED]
- [[foot_6]] - `calls` [EXTRACTED]
- [[inflate()]] - `calls` [INFERRED]
- [[try_edges()]] - `calls` [EXTRACTED]
- [[uint32_t_25]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_151