---
source_file: "src/brep/face_set.cpp"
type: "code"
community: "Community 17"
location: "L185"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_17
---

# sign_of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_set.cpp]] · [src/brep/face_set.cpp:185](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set.cpp:185)

```cpp
int sign_of(const Interval& v) { return v.lo() > 0.0 ? 1 : (v.hi() < 0.0 ? -1 : 0); }
```
<!-- context:end -->

## Connections
- [[dot-hi()]] - `calls` [INFERRED]
- [[dot-lo()]] - `calls` [INFERRED]
- [[FaceSeteval()]] - `calls` [EXTRACTED]
- [[Interval]] - `references` [EXTRACTED]
- [[edge_sign()]] - `calls` [EXTRACTED]
- [[face_set.cpp]] - `contains` [EXTRACTED]
- [[follow_ray()]] - `calls` [EXTRACTED]
- [[vertex_sign()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_17