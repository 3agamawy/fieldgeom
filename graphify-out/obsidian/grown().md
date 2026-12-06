---
source_file: "src/brep/face_set_build.cpp"
type: "code"
community: "Community 134"
location: "L94"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_134
---

# grown()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_set_build.cpp]] · [src/brep/face_set_build.cpp:94](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set_build.cpp:94)

```cpp
Box3 grown(const Box3& b, double by) { return inflate(IVec3(b), by).box(); }
```
<!-- context:end -->

## Connections
- [[dot-run()_2]] - `calls` [EXTRACTED]
- [[Box3]] - `references` [EXTRACTED]
- [[face_set_build.cpp]] - `contains` [EXTRACTED]
- [[inflate()]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_134