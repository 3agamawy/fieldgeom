---
source_file: "src/brep/trim.cpp"
type: "code"
community: "Community 180"
location: "L32"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_180
---

# outer

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[trim.cpp]] · [src/brep/trim.cpp:32](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/trim.cpp:32)

```cpp
  IVec3 s;           // Tube: from the torus's axis towards the path
  double big = 0.0;  // Tube, Rim: the radius of the tube's centre circle
  bool outer = true;  // Rim: the path is on the larger of the two circles its plane cuts
```
<!-- context:end -->

## Connections
- [[Path]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_180