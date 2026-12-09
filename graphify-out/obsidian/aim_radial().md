---
source_file: "src/brep/kernel.cpp"
type: "code"
community: "Community 322"
location: "L38"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_322
---

# aim_radial()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[kernel.cpp]] · [src/brep/kernel.cpp:38](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/kernel.cpp:38)

```cpp
// The same, away from the frame's z axis.
IVec3 aim_radial(const IVec3& l) { return aim(l.x, l.y, Interval(0.0)); }
```
<!-- context:end -->

## Connections
- [[IVec3]] - `references` [EXTRACTED]
- [[aim()]] - `calls` [EXTRACTED]
- [[foot()_3]] - `calls` [EXTRACTED]
- [[kernel.cpp]] - `contains` [EXTRACTED]
- [[nearest_on_circle()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_322