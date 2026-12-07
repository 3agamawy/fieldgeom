---
source_file: "src/brep/trim.cpp"
type: "code"
community: "Community 180"
location: "L31"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_180
---

# big

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[trim.cpp]] · [src/brep/trim.cpp:31](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/trim.cpp:31)

```cpp
  IVec3 u;           // Ruling: from the axis towards the path. The arcs: from the centre to the end
  IVec3 s;           // Tube: from the torus's axis towards the path
  double big = 0.0;  // Tube, Rim: the radius of the tube's centre circle
```
<!-- context:end -->

## Connections
- [[Path]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_180