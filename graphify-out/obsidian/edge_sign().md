---
source_file: "src/brep/face_set.cpp"
type: "code"
community: "Product Readiness and Identity"
location: "L110"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Product_Readiness_and_Identity
---

# edge_sign()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_set.cpp]] · [src/brep/face_set.cpp:110](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set.cpp:110)

```cpp
// The side of the solid p is on when its nearest surface point lies inside this edge: the sum of
// the outward normals of the two faces that meet there points away from the material. 0: cannot
// tell, as where the two faces fold back onto each other.
int edge_sign(const FaceSet::Data& d, const PEdge& e, const IVec3& x, const Vec3& p) {
  if (e.uses != 2 || e.seam) {
    return 0;
  }
  const PFace& a = d.faces[e.face[0]];
  const PFace& b = d.faces[e.face[1]];
  IVec3 na;
  IVec3 nb;
  if (!a.exact || !b.exact || !normal_at(a.g, x, na) || !normal_at(b.g, x, nb)) {
    return 0;
  }
  return sign_of(dot(IVec3(p) - x, Interval(a.sense) * na + Interval(b.sense) * nb));
}
```
<!-- context:end -->

## Connections
- [[Data_1]] - `references` [EXTRACTED]
- [[FaceSeteval()]] - `calls` [EXTRACTED]
- [[IVec3]] - `references` [EXTRACTED]
- [[PEdge]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[face_set.cpp]] - `contains` [EXTRACTED]
- [[normal_at()]] - `calls` [INFERRED]
- [[sign_of()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Product_Readiness_and_Identity