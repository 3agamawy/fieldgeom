---
source_file: "src/brep/face_set.cpp"
type: "code"
community: "Product Readiness and Identity"
location: "L77"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Product_Readiness_and_Identity
---

# hit_face()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_set.cpp]] · [src/brep/face_set.cpp:77](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set.cpp:77)

```cpp
Hit hit_face(const FaceSet::Data& d, Scratch& s, std::uint32_t index, const Vec3& p) {
  const PFace& f = d.faces[index];
  Hit h;
  h.face = index;
  h.foot = foot(f.g, p);
  for (const TrimUse& use : f.trim) {
    const Nearest& n = near_of(d, s, use.edge, p);
    h.lo = std::min(h.lo, n.distance.lo());
    h.hi = std::min(h.hi, n.distance.hi());
  }
  h.in = in_trim(d, f, h.foot.point);
  if (h.in == Tri::Yes) {
    h.interior = true;
    h.hi = std::min(h.hi, h.foot.distance.hi());
  } else if (h.in == Tri::Maybe) {
    h.interior = true;
  } else {
    // The point that was tested is a nearest point of the surface only up to rounding. If the
    // true one is inside the face after all, the boundary passes between the two, no farther
    // from p than the tested point is.
    h.interior = h.lo <= h.foot.distance.hi();
  }
  if (h.interior) {
    h.lo = std::min(h.lo, h.foot.distance.lo());
  }
  return h;
}
```
<!-- context:end -->

## Connections
- [[dot-hi()]] - `calls` [INFERRED]
- [[dot-lo()]] - `calls` [INFERRED]
- [[Data_1]] - `references` [EXTRACTED]
- [[FaceSeteval()]] - `calls` [EXTRACTED]
- [[Hit]] - `references` [EXTRACTED]
- [[Scratch_2]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[face_set.cpp]] - `contains` [EXTRACTED]
- [[foot_3]] - `calls` [EXTRACTED]
- [[near_of()]] - `calls` [EXTRACTED]
- [[uint32_t_14]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Product_Readiness_and_Identity