---
source_file: "src/query/curvature.cpp"
type: "code"
community: "Community 22"
location: "L38"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_22
---

# .Own()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[querycurvature.cpp]] · [src/query/curvature.cpp:38](vscode://file/C:/Users/3agamawy/fieldgeom/src/query/curvature.cpp:38)

```cpp
  explicit Own(const compile::Placement& place) {
    if (place.identity) return;
    for (int i = 0; i < 3; ++i) {
      for (int j = 0; j < 3; ++j) m[i][j] = place.to_local.m[i][j].mid();
    }
    c = place.to_local.c.mid();
    stretch = place.stretch.mid();
    g = place.g;
  }
```
<!-- context:end -->

## Connections
- [[dot-mid()]] - `calls` [INFERRED]
- [[dot-mid()_1]] - `calls` [INFERRED]
- [[Own]] - `method` [EXTRACTED]
- [[Placement_2]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_22