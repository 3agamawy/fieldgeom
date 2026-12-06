---
source_file: "include/fieldgeom/brep/kernel.h"
type: "code"
community: "Community 174"
location: "L67"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_174
---

# Nearest

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::Nearest` · in [[kernel.h]] · [include/fieldgeom/brep/kernel.h:67](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/kernel.h:67)

```cpp
struct Nearest {
  Interval distance;       // contains the distance from p to the stretch
  IVec3 point;             // contains a point of the stretch no farther from p than distance.hi()
  std::uint8_t where = 0;  // every place the nearest point may be: kInside, kStart, kEnd
};
```
<!-- context:end -->

## Connections
- [[IVec3]] - `references` [EXTRACTED]
- [[Interval]] - `references` [EXTRACTED]
- [[distance_1]] - `defines` [EXTRACTED]
- [[kernel.h]] - `contains` [EXTRACTED]
- [[point_2]] - `defines` [EXTRACTED]
- [[uint8_t_2]] - `references` [EXTRACTED]
- [[where_1]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_174