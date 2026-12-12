---
source_file: "src/brep/patch.cpp"
type: "code"
community: "Community 116"
location: "L50"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_116
---

# weighted()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[patch.cpp]] · [src/brep/patch.cpp:50](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/patch.cpp:50)

```cpp
Control weighted(const Vec3& p, double w) { return {w * p.x, w * p.y, w * p.z, w}; }
```
<!-- context:end -->

## Connections
- [[Control]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[ellipse()]] - `calls` [EXTRACTED]
- [[from_spline()]] - `calls` [EXTRACTED]
- [[patch.cpp]] - `contains` [EXTRACTED]
- [[profile_of()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_116