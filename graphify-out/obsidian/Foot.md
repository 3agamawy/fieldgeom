---
source_file: "include/fieldgeom/brep/kernel.h"
type: "code"
community: "Community 361"
location: "L89"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_361
---

# Foot

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::Foot` · in [[kernel.h]] · [include/fieldgeom/brep/kernel.h:89](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/kernel.h:89)

```cpp
struct Foot {
  Interval distance;  // contains the distance from p to the whole, untrimmed surface
  IVec3 point;        // contains a point of the surface no farther from p than distance.hi()
  Interval side;      // > 0: p lies on the side the surface normal points to. < 0: the other side
  IVec3 normal;       // the surface normal at the point (model.h says which way it points)
  bool apex = false;  // the point is the apex of a cone. There the normal is minus the axis
};
```
<!-- context:end -->

## Connections
- [[IVec3]] - `references` [EXTRACTED]
- [[Interval]] - `references` [EXTRACTED]
- [[apex_2]] - `defines` [EXTRACTED]
- [[distance_4]] - `defines` [EXTRACTED]
- [[kernel.h]] - `contains` [EXTRACTED]
- [[normal_10]] - `defines` [EXTRACTED]
- [[point_12]] - `defines` [EXTRACTED]
- [[side_18]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_361