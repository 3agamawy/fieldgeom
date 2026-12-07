---
source_file: "src/mesh/surface.cpp"
type: "code"
community: "Community 67"
location: "L272"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_67
---

# .place()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[surface.cpp]] · [src/mesh/surface.cpp:272](vscode://file/C:/Users/3agamawy/fieldgeom/src/mesh/surface.cpp:272)

```cpp
  Vec3 place(double x, double y, double z) const { return origin_ + unit_ * Vec3{x, y, z}; }
```
<!-- context:end -->

## Connections
- [[dot-centre()]] - `calls` [EXTRACTED]
- [[dot-find_crossings()]] - `calls` [EXTRACTED]
- [[Builder]] - `method` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_67