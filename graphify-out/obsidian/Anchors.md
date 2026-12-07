---
source_file: "src/brep/bricks_build.cpp"
type: "code"
community: "Community 217"
location: "L80"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_217
---

# Anchors

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bricks_build.cpp]] · [src/brep/bricks_build.cpp:80](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/bricks_build.cpp:80)

```cpp
// The few different points nearest to a place, out of many that are offered.
struct Anchors {
  static constexpr int kMost = 4;
  Vec3 x[kMost];
  double far[kMost] = {};
  int count = 0;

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
};
```
<!-- context:end -->

## Connections
- [[dot-feet_of()]] - `references` [EXTRACTED]
- [[dot-measure()]] - `references` [EXTRACTED]
- [[dot-offer()_1]] - `method` [EXTRACTED]
- [[Task]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[bricks_build.cpp]] - `contains` [EXTRACTED]
- [[count_4]] - `defines` [EXTRACTED]
- [[far]] - `defines` [EXTRACTED]
- [[kMost]] - `defines` [EXTRACTED]
- [[x_8]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_217