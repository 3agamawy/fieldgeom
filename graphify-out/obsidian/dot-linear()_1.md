---
source_file: "src/query/curvature.cpp"
type: "code"
community: "Community 56"
location: "L47"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_56
---

# .linear()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[querycurvature.cpp]] · [src/query/curvature.cpp:47](vscode://file/C:/Users/3agamawy/fieldgeom/src/query/curvature.cpp:47)

```cpp
  Vec3 linear(const Vec3& v) const {
    return {m[0][0] * v.x + m[0][1] * v.y + m[0][2] * v.z,
            m[1][0] * v.x + m[1][1] * v.y + m[1][2] * v.z,
            m[2][0] * v.x + m[2][1] * v.y + m[2][2] * v.z};
  }
```
<!-- context:end -->

## Connections
- [[dot-point()_2]] - `calls` [EXTRACTED]
- [[dot-way()_1]] - `calls` [EXTRACTED]
- [[Own]] - `method` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_56