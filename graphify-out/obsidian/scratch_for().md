---
source_file: "src/brep/face_set.cpp"
type: "code"
community: "Community 17"
location: "L60"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_17
---

# scratch_for()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_set.cpp]] · [src/brep/face_set.cpp:60](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set.cpp:60)

```cpp
Scratch& scratch_for(const FaceSet::Data& d) {
  thread_local Scratch s;
  if (s.near.size() < d.edges.size()) {
    s.near.resize(d.edges.size());
    s.near_stamp.resize(d.edges.size(), 0);
    s.sign_stamp.resize(d.edges.size(), 0);
  }
  if (++s.stamp == 0) {
    std::fill(s.near_stamp.begin(), s.near_stamp.end(), 0U);
    std::fill(s.sign_stamp.begin(), s.sign_stamp.end(), 0U);
    s.stamp = 1;
  }
  s.hits.clear();
  s.uses.clear();
  return s;
}
```
<!-- context:end -->

## Connections
- [[FaceSeteval()]] - `calls` [EXTRACTED]
- [[FaceSetinside_by_rays()]] - `calls` [EXTRACTED]
- [[FaceSeton_crossing_surface()]] - `calls` [EXTRACTED]
- [[Scratch_1]] - `references` [EXTRACTED]
- [[face_set.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_17