---
source_file: "include/fieldgeom/prim/formula.h"
type: "code"
community: "Community 211"
location: "L127"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_211
---

# point()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[primformula.h]] · [include/fieldgeom/prim/formula.h:127](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/prim/formula.h:127)

```cpp
FG_HD Point point(const View& v, double x, double y, double z) {
  const double d[3] = {x - v.centre[0], y - v.centre[1], z - v.centre[2]};
  Point p;
  p.hi = {static_cast<float>(d[0]), static_cast<float>(d[1]), static_cast<float>(d[2])};
  p.lo = {static_cast<float>(d[0] - static_cast<double>(p.hi.x)),
          static_cast<float>(d[1] - static_cast<double>(p.hi.y)),
          static_cast<float>(d[2] - static_cast<double>(p.hi.z))};
  return p;
}
```
<!-- context:end -->

## Connections
- [[FG_HD_2]] - `references` [EXTRACTED]
- [[View_1]] - `references` [EXTRACTED]
- [[primformula.h]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_211