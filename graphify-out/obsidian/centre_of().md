---
source_file: "include/fieldgeom/brep/brick_tree.h"
type: "code"
community: "Community 95"
location: "L49"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_95
---

# centre_of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brick_tree.h]] · [include/fieldgeom/brep/brick_tree.h:49](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_tree.h:49)

```cpp
FG_HD P<double> centre_of(const Plan& plan, const Place& at) {
  const double step = 1.0 / static_cast<double>(1U << at.level);
  return {plan.half * ((2.0 * at.x + 1.0) * step - 1.0),
          plan.half * ((2.0 * at.y + 1.0) * step - 1.0),
          plan.half * ((2.0 * at.z + 1.0) * step - 1.0)};
}
```
<!-- context:end -->

## Connections
- [[dot-centre()_1]] - `calls` [EXTRACTED]
- [[dot-pieces_of()]] - `calls` [EXTRACTED]
- [[dot-write()_3]] - `calls` [EXTRACTED]
- [[FG_HD_7]] - `references` [EXTRACTED]
- [[FG_HD_8]] - `references` [EXTRACTED]
- [[Place_1]] - `references` [EXTRACTED]
- [[Plan]] - `references` [EXTRACTED]
- [[brick_tree.h]] - `contains` [EXTRACTED]
- [[grow()_3]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_95