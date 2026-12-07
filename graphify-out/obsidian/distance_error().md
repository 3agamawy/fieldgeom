---
source_file: "include/fieldgeom/brep/brick_parts.h"
type: "code"
community: "Community 11"
location: "L544"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_11
---

# distance_error()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brick_parts.h]] · [include/fieldgeom/brep/brick_parts.h:544](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_parts.h:544)

```cpp
FG_HD double distance_error(double H, double D, double radii) {
  return kUnit * (70.0 * H + 12.0 * (D + radii));
}
```
<!-- context:end -->

## Connections
- [[dot-decide()]] - `calls` [INFERRED]
- [[FG_HD_1]] - `references` [EXTRACTED]
- [[brick_parts.h]] - `contains` [EXTRACTED]
- [[entry()]] - `calls` [EXTRACTED]
- [[face()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_11