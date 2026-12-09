---
source_file: "src/brep/face_set_build.cpp"
type: "code"
community: "Community 151"
location: "L1210"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_151
---

# .known()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_set_build.cpp]] · [src/brep/face_set_build.cpp:1210](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set_build.cpp:1210)

```cpp
  // Writes whether the thing is there at all, and says so.
  bool known(bool there) {
    flag(there);
    return there;
  }
```
<!-- context:end -->

## Connections
- [[dot-curve()_1]] - `calls` [EXTRACTED]
- [[dot-edge()_1]] - `calls` [EXTRACTED]
- [[dot-flag()_2]] - `calls` [EXTRACTED]
- [[dot-solid()_1]] - `calls` [EXTRACTED]
- [[dot-surface()_3]] - `calls` [EXTRACTED]
- [[dot-vertex()_1]] - `calls` [EXTRACTED]
- [[Dump]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_151