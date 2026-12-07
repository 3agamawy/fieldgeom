---
source_file: "src/brep/bricks_build.cpp"
type: "code"
community: "Community 217"
location: "L86"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_217
---

# .offer()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bricks_build.cpp]] · [src/brep/bricks_build.cpp:86](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/bricks_build.cpp:86)

```cpp
  void offer(double distance, const Vec3& point) {
    for (int i = 0; i < count; ++i) {
      if (norm(x[i] - point) < kSame) {
        return;
      }
    }
    if (count == kMost) {
      if (!(distance < far[kMost - 1])) {
        return;
      }
      --count;
    }
    int i = count++;
    for (; i > 0 && far[i - 1] > distance; --i) {
      x[i] = x[i - 1];
      far[i] = far[i - 1];
    }
    x[i] = point;
    far[i] = distance;
  }
```
<!-- context:end -->

## Connections
- [[Anchors]] - `method` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[norm()_3]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_217