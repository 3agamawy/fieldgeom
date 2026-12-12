---
source_file: "src/sweep/sweep.cpp"
type: "code"
community: "Community 79"
location: "L101"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_79
---

# .distance_class()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[sweep.cpp]] · [src/sweep/sweep.cpp:101](vscode://file/C:/Users/3agamawy/fieldgeom/src/sweep/sweep.cpp:101)

```cpp
  DistanceClass distance_class() const override {
    return {DistanceKind::Exact, DistanceKind::LowerBound, 1.0, true};
  }
```
<!-- context:end -->

## Connections
- [[DistanceClass]] - `references` [EXTRACTED]
- [[LinearMoveSweep]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_79