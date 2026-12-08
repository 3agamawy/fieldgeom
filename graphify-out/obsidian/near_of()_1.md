---
source_file: "src/brep/face_set.cpp"
type: "code"
community: "Community 17"
location: "L76"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_17
---

# near_of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_set.cpp]] · [src/brep/face_set.cpp:76](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set.cpp:76)

```cpp
const Nearest& near_of(const FaceSet::Data& d, Scratch& s, std::uint32_t edge, const Vec3& p) {
  if (s.near_stamp[edge] != s.stamp) {
    s.near[edge] = nearest_on(d, d.edges[edge], p);
    s.near_stamp[edge] = s.stamp;
  }
  return s.near[edge];
}
```
<!-- context:end -->

## Connections
- [[FaceSeteval()]] - `calls` [EXTRACTED]
- [[Nearest_4]] - `references` [EXTRACTED]
- [[face_set.cpp]] - `contains` [EXTRACTED]
- [[finish_hit()]] - `calls` [EXTRACTED]
- [[nearest_on()_2]] - `calls` [INFERRED]
- [[try_edges()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_17