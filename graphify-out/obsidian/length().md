---
source_file: "include/fieldgeom/brep/brick_parts.h"
type: "code"
community: "Community 11"
location: "L63"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_11
---

# length()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brick_parts.h]] · [include/fieldgeom/brep/brick_parts.h:63](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_parts.h:63)

```cpp
template <class R>
FG_HD R length(R a, R b) {
  return root(a * a + b * b);
}
```
<!-- context:end -->

## Connections
- [[dot-beats()]] - `calls` [EXTRACTED]
- [[dot-beats_ring()]] - `calls` [EXTRACTED]
- [[FG_HD]] - `references` [EXTRACTED]
- [[brick_parts.h]] - `contains` [EXTRACTED]
- [[foot()_1]] - `calls` [EXTRACTED]
- [[near_to()]] - `calls` [EXTRACTED]
- [[root()]] - `calls` [EXTRACTED]
- [[spread()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_11