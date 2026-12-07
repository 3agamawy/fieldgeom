---
source_file: "src/brep/bricks_build.cpp"
type: "code"
community: "Community 89"
location: "L75"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_89
---

# FaceRef

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bricks_build.cpp]] · [src/brep/bricks_build.cpp:75](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/bricks_build.cpp:75)

```cpp
struct FaceRef {
  std::uint32_t face = 0;
  bool in = false;  // every foot point of the cell lies inside the face
};
```
<!-- context:end -->

## Connections
- [[dot-face()_2]] - `references` [EXTRACTED]
- [[Lists]] - `references` [EXTRACTED]
- [[Ordered]] - `references` [EXTRACTED]
- [[Seen_2]] - `references` [EXTRACTED]
- [[bricks_build.cpp]] - `contains` [EXTRACTED]
- [[face_23]] - `defines` [EXTRACTED]
- [[in_2]] - `defines` [EXTRACTED]
- [[uint32_t_48]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_89