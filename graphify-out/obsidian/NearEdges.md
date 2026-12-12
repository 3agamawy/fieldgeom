---
source_file: "src/brep/face_set_build.cpp"
type: "code"
community: "Community 347"
location: "L451"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_347
---

# NearEdges

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_set_build.cpp]] · [src/brep/face_set_build.cpp:451](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set_build.cpp:451)

```cpp
// Working memory for side_by_nearest().
struct NearEdges {
  std::vector<Nearest> near;
  std::vector<PieceTangent> ways;
};
```
<!-- context:end -->

## Connections
- [[Nearest_6]] - `references` [EXTRACTED]
- [[PieceTangent]] - `references` [EXTRACTED]
- [[face_set_build.cpp]] - `contains` [EXTRACTED]
- [[near_7]] - `defines` [EXTRACTED]
- [[side_by_nearest()]] - `references` [EXTRACTED]
- [[vector_28]] - `references` [EXTRACTED]
- [[ways_1]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_347