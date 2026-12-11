---
source_file: "apps/service/face.cpp"
type: "code"
community: "Community 290"
location: "L35"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_290
---

# .point()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face.cpp]] · [apps/service/face.cpp:35](vscode://file/C:/Users/3agamawy/fieldgeom/apps/service/face.cpp:35)

```cpp
  Vec3 point(const Vec3& p) const { return identity ? p : linear(p) + t; }
```
<!-- context:end -->

## Connections
- [[dot-linear()]] - `calls` [EXTRACTED]
- [[ToModel]] - `method` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_290