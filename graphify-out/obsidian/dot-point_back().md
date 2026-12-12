---
source_file: "src/query/curvature.cpp"
type: "code"
community: "Community 28"
location: "L58"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_28
---

# .point_back()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[querycurvature.cpp]] · [src/query/curvature.cpp:58](vscode://file/C:/Users/3agamawy/fieldgeom/src/query/curvature.cpp:58)

```cpp
  Vec3 point_back(const Vec3& own) const { return transposed(own - c) / g; }
```
<!-- context:end -->

## Connections
- [[dot-transposed()]] - `calls` [EXTRACTED]
- [[Own]] - `method` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_28