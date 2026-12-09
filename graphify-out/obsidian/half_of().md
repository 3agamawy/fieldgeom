---
source_file: "include/fieldgeom/brep/brick_tree.h"
type: "code"
community: "Community 95"
location: "L55"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_95
---

# half_of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brick_tree.h]] · [include/fieldgeom/brep/brick_tree.h:55](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_tree.h:55)

```cpp
FG_HD double half_of(const Plan& plan, u32 level) {
  return plan.half / static_cast<double>(1U << level);
}
```
<!-- context:end -->

## Connections
- [[dot-corners()_4]] - `calls` [EXTRACTED]
- [[FG_HD_7]] - `references` [EXTRACTED]
- [[FG_HD_8]] - `references` [EXTRACTED]
- [[Plan]] - `references` [EXTRACTED]
- [[brick_tree.h]] - `contains` [EXTRACTED]
- [[corner_of()]] - `calls` [EXTRACTED]
- [[sides()_1]] - `calls` [EXTRACTED]
- [[u32]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_95