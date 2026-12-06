---
source_file: "src/brep/face_set.cpp"
type: "code"
community: "Product Readiness and Identity"
location: "L124"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Product_Readiness_and_Identity
---

# vertex_sign()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_set.cpp]] · [src/brep/face_set.cpp:124](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set.cpp:124)

```cpp
int vertex_sign(const FaceSet::Data& d, std::uint32_t vertex, const Vec3& p) {
  const PVertex& v = d.vertices[vertex];
  return v.decided ? sign_of(dot(IVec3(p - v.point), v.normal)) : 0;
}
```
<!-- context:end -->

## Connections
- [[Data_1]] - `references` [EXTRACTED]
- [[FaceSeteval()]] - `calls` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[face_set.cpp]] - `contains` [EXTRACTED]
- [[sign_of()]] - `calls` [EXTRACTED]
- [[uint32_t_14]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Product_Readiness_and_Identity