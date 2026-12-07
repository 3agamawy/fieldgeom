---
source_file: "src/brep/bricks_build.cpp"
type: "code"
community: "Community 217"
location: "L124"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_217
---

# .measure()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bricks_build.cpp]] · [src/brep/bricks_build.cpp:124](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/bricks_build.cpp:124)

```cpp
  void measure(const Anchors& from, double pad_) {
    pad = pad_;
    anchors = from.count;
    for (int i = 0; i < anchors; ++i) {
      for (int k = 0; k < 8; ++k) {
        upper[i][k] = norm(at[k] - from.x[i]);
      }
    }
  }
```
<!-- context:end -->

## Connections
- [[Anchors]] - `references` [EXTRACTED]
- [[Corners]] - `method` [EXTRACTED]
- [[norm()_3]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_217