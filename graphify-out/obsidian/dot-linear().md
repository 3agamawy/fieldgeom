---
source_file: "apps/service/face.cpp"
type: "code"
community: "Community 290"
location: "L38"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_290
---

# .linear()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face.cpp]] · [apps/service/face.cpp:38](vscode://file/C:/Users/3agamawy/fieldgeom/apps/service/face.cpp:38)

```cpp
  Vec3 linear(const Vec3& v) const {
    return {a[0][0] * v.x + a[0][1] * v.y + a[0][2] * v.z,
            a[1][0] * v.x + a[1][1] * v.y + a[1][2] * v.z,
            a[2][0] * v.x + a[2][1] * v.y + a[2][2] * v.z};
  }
```
<!-- context:end -->

## Connections
- [[dot-point()_1]] - `calls` [EXTRACTED]
- [[dot-way()]] - `calls` [EXTRACTED]
- [[ToModel]] - `method` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_290