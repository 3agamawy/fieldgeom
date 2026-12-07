---
source_file: "src/brep/face_set.cpp"
type: "code"
community: "Community 17"
location: "L120"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_17
---

# hit_face()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_set.cpp]] · [src/brep/face_set.cpp:120](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set.cpp:120)

```cpp
// Looks at one face and brings `best` down to its distance, if that is smaller. A surface that is
// farther away as a whole than something already found cannot be nearest inside its face, so then
// the trim test is not made. Neither that nor the order the faces are looked at in can change the
// final `best`: the feature it comes from is never out of reach.
Hit hit_face(const FaceSet::Data& d, Scratch& s, std::uint32_t index, const Vec3& p, double& best) {
  const PFace& f = d.faces[index];
  Hit h;
  h.face = index;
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
- [[Data_1]] - `references` [EXTRACTED]
- [[FaceSeteval()]] - `calls` [EXTRACTED]
- [[Hit]] - `references` [EXTRACTED]
- [[Scratch_1]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[face_set.cpp]] - `contains` [EXTRACTED]
- [[foot_3]] - `calls` [EXTRACTED]
- [[try_edges()]] - `calls` [EXTRACTED]
- [[uint32_t_19]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_17