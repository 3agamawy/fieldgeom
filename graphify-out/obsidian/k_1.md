---
source_file: "include/fieldgeom/brep/kernel.h"
type: "code"
community: "Community 30"
location: "L81"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_30
---

# k

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[kernel.h]] · [include/fieldgeom/brep/kernel.h:81](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/kernel.h:81)

```cpp
  double r = 0.0;  // sphere, cylinder: the radius. Cone: the radius at the origin. Torus: the tube
  double big = 0.0;  // torus: the radius of the tube's centre circle
  double k = 0.0;    // cone: the tangent of the half angle. The radius at height v is r + k v
```
<!-- context:end -->

## Connections
- [[SurfaceGeom]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_30