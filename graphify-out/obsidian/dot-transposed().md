---
source_file: "src/query/curvature.cpp"
type: "code"
community: "Community 28"
location: "L52"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_28
---

# .transposed()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[querycurvature.cpp]] · [src/query/curvature.cpp:52](vscode://file/C:/Users/3agamawy/fieldgeom/src/query/curvature.cpp:52)

```cpp
  Vec3 transposed(const Vec3& v) const {
    return {m[0][0] * v.x + m[1][0] * v.y + m[2][0] * v.z,
            m[0][1] * v.x + m[1][1] * v.y + m[2][1] * v.z,
            m[0][2] * v.x + m[1][2] * v.y + m[2][2] * v.z};
  }
```
<!-- context:end -->

## Connections
- [[dot-point_back()]] - `calls` [EXTRACTED]
- [[dot-way_back()]] - `calls` [EXTRACTED]
- [[Own]] - `method` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_28