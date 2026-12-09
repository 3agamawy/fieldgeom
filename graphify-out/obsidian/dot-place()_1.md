---
source_file: "src/mesh/surface.cpp"
type: "code"
community: "Community 124"
location: "L342"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_124
---

# .place()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[surface.cpp]] · [src/mesh/surface.cpp:342](vscode://file/C:/Users/3agamawy/fieldgeom/src/mesh/surface.cpp:342)

```cpp
  Vec3 place(double x, double y, double z) const { return origin_ + unit_ * Vec3{x, y, z}; }
```
<!-- context:end -->

## Connections
- [[dot-centre()]] - `calls` [EXTRACTED]
- [[dot-find_crossings()]] - `calls` [EXTRACTED]
- [[Builder]] - `method` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_124