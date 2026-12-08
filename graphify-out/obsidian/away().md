---
source_file: "include/fieldgeom/brep/brick_parts.h"
type: "code"
community: "Community 11"
location: "L67"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_11
---

# away()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brick_parts.h]] · [include/fieldgeom/brep/brick_parts.h:67](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_parts.h:67)

```cpp
template <class R>
FG_HD R away(R v) {
  return v < R(0) ? -v : v;
}
```
<!-- context:end -->

## Connections
- [[FG_HD]] - `references` [EXTRACTED]
- [[across()]] - `calls` [EXTRACTED]
- [[brick_parts.h]] - `contains` [EXTRACTED]
- [[foot()_1]] - `calls` [EXTRACTED]
- [[spread()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_11