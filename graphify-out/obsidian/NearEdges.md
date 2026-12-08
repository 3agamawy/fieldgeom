---
source_file: "src/brep/face_set_build.cpp"
type: "code"
community: "Community 91"
location: "L301"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_91
---

# NearEdges

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_set_build.cpp]] · [src/brep/face_set_build.cpp:301](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set_build.cpp:301)

```cpp
// Working memory for side_by_nearest().
struct NearEdges {
  std::vector<Nearest> near;
  std::vector<PieceTangent> ways;
};
```
<!-- context:end -->

## Connections
- [[Nearest_9]] - `references` [EXTRACTED]
- [[PieceTangent]] - `references` [EXTRACTED]
- [[face_set_build.cpp]] - `contains` [EXTRACTED]
- [[near_6]] - `defines` [EXTRACTED]
- [[side_by_nearest()]] - `references` [EXTRACTED]
- [[vector_108]] - `references` [EXTRACTED]
- [[ways_1]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_91