---
source_file: "src/brep/bricks_build.cpp"
type: "code"
community: "Community 154"
location: "L134"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_154
---

# .beats()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bricks_build.cpp]] · [src/brep/bricks_build.cpp:134](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/bricks_build.cpp:134)

```cpp
  // Is something with these distances at the corners never the nearest in the cell?
  bool beats(const double (&lower)[8]) const {
    for (int i = 0; i < anchors; ++i) {
      bool all = true;
      for (int k = 0; k < 8 && all; ++k) {
        all = lower[k] > upper[i][k] + pad;
      }
      if (all) {
        return true;
      }
    }
    return false;
  }
```
<!-- context:end -->

## Connections
- [[dot-beats()]] - `calls` [EXTRACTED]
- [[dot-beats_ring()]] - `calls` [EXTRACTED]
- [[Box3]] - `references` [EXTRACTED]
- [[Corners]] - `method` [EXTRACTED]
- [[PEdge]] - `references` [EXTRACTED]
- [[SurfaceGeom]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[dot()_3]] - `calls` [INFERRED]
- [[norm()_3]] - `calls` [INFERRED]
- [[rotate()]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_154