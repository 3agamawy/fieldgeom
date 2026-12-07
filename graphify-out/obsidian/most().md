---
source_file: "include/fieldgeom/brep/brick_parts.h"
type: "code"
community: "Community 11"
location: "L55"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_11
---

# most()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brick_parts.h]] · [include/fieldgeom/brep/brick_parts.h:55](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_parts.h:55)

```cpp
template <class R>
FG_HD R most(R a, R b) {
  return a < b ? b : a;
}
```
<!-- context:end -->

## Connections
- [[dot-decide()]] - `calls` [INFERRED]
- [[FG_HD_1]] - `references` [EXTRACTED]
- [[brick_parts.h]] - `contains` [EXTRACTED]
- [[face()]] - `calls` [EXTRACTED]
- [[spread()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_11