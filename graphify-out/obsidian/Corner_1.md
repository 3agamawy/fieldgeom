---
source_file: "src/brep/bricks_build.cpp"
type: "code"
community: "Community 189"
location: "L52"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_189
---

# Corner

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bricks_build.cpp]] · [src/brep/bricks_build.cpp:52](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/bricks_build.cpp:52)

```cpp
// The boundary of a face as its votes need it, one entry per use in PFace::trim.
struct Corner {
  Vec3 left[2];  // at the start and the end of the stretch: the way into the face, or zero when
                 // the corner cannot tell
};
```
<!-- context:end -->

## Connections
- [[Vec3]] - `references` [EXTRACTED]
- [[bricks_build.cpp]] - `contains` [EXTRACTED]
- [[corners_of()]] - `references` [EXTRACTED]
- [[left_1]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_189