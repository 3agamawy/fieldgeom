---
source_file: "apps/service/face.cpp"
type: "code"
community: "Community 290"
location: "L36"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_290
---

# .way()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face.cpp]] · [apps/service/face.cpp:36](vscode://file/C:/Users/3agamawy/fieldgeom/apps/service/face.cpp:36)

```cpp
  Vec3 way(const Vec3& v) const {  // a direction, of length 1
    if (identity) return v;
    const Vec3 w = linear(v);
    const double l = norm(w);
    return l > 0.0 ? w / l : w;
  }
```
<!-- context:end -->

## Connections
- [[dot-linear()]] - `calls` [EXTRACTED]
- [[ToModel]] - `method` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_290