---
source_file: "include/fieldgeom/brep/brick_parts.h"
type: "code"
community: "Community 11"
location: "L658"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_11
---

# entry()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brick_parts.h]] · [include/fieldgeom/brep/brick_parts.h:658](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_parts.h:658)

```cpp
  FG_HD void entry(std::uint32_t use) {
    const UseT<double>& u = parts.uses[use];
    const CurveT<double>& k = parts.curves[u.curve];
    double radii = 0.0;
    if (curve(u, u.n, c, H, false, radii)) {
      worse(distance_error(H, D, radii) + k.off);
      cost += k.kind == kCircle ? 2 : 1;
    }
  }
```
<!-- context:end -->

## Connections
- [[FG_HD_1]] - `references` [EXTRACTED]
- [[brick_parts.h]] - `contains` [EXTRACTED]
- [[curve()_1]] - `calls` [EXTRACTED]
- [[distance_error()]] - `calls` [EXTRACTED]
- [[uint32_t_4]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_11