---
source_file: "include/fieldgeom/brep/brick_kernel.h"
type: "code"
community: "Community 86"
location: "L392"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_86
---

# along()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brick_kernel.h]] · [include/fieldgeom/brep/brick_kernel.h:392](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_kernel.h:392)

```cpp
// The unit vector along g. Zero when g is.
FG_HD V3 along(V3 g) {
  const float length = norm(g);
  return length > 0.0F ? (1.0F / length) * g : V3{0.0F, 0.0F, 0.0F};
}
```
<!-- context:end -->

## Connections
- [[FG_HD_5]] - `references` [EXTRACTED]
- [[V3]] - `references` [EXTRACTED]
- [[brick_kernel.h]] - `contains` [EXTRACTED]
- [[evaluate()_3]] - `calls` [EXTRACTED]
- [[norm()_4]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_86