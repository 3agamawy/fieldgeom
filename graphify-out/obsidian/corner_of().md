---
source_file: "include/fieldgeom/brep/brick_tree.h"
type: "code"
community: "Community 67"
location: "L59"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_67
---

# corner_of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brick_tree.h]] · [include/fieldgeom/brep/brick_tree.h:59](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_tree.h:59)

```cpp
// From the centre of a cell to its corners.
FG_HD double corner_of(const Plan& plan, u32 level) {
  return half_of(plan, level) * 1.7320508075688772 * (1.0 + 1e-6) + plan.eps;
}
```
<!-- context:end -->

## Connections
- [[dot-H()]] - `calls` [EXTRACTED]
- [[dot-decide()]] - `calls` [EXTRACTED]
- [[dot-write()_3]] - `calls` [EXTRACTED]
- [[FG_HD_6]] - `references` [EXTRACTED]
- [[FG_HD_7]] - `references` [EXTRACTED]
- [[Plan]] - `references` [EXTRACTED]
- [[brick_tree.h]] - `contains` [EXTRACTED]
- [[half_of()]] - `calls` [EXTRACTED]
- [[u32]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_67