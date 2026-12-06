---
source_file: "src/brep/face_set.cpp"
type: "code"
community: "Product Readiness and Identity"
location: "L69"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Product_Readiness_and_Identity
---

# near_of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_set.cpp]] · [src/brep/face_set.cpp:69](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set.cpp:69)

```cpp
const Nearest& near_of(const FaceSet::Data& d, Scratch& s, std::uint32_t edge, const Vec3& p) {
  if (s.near_stamp[edge] != s.stamp) {
    s.near[edge] = nearest_on(d.edges[edge].st, p);
    s.near_stamp[edge] = s.stamp;
  }
  return s.near[edge];
}
```
<!-- context:end -->

## Connections
- [[FaceSeteval()]] - `calls` [EXTRACTED]
- [[Nearest_2]] - `references` [EXTRACTED]
- [[face_set.cpp]] - `contains` [EXTRACTED]
- [[hit_face()]] - `calls` [EXTRACTED]
- [[nearest_on()]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Product_Readiness_and_Identity