---
source_file: "include/fieldgeom/brep/brick_parts.h"
type: "code"
community: "Community 11"
location: "L59"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_11
---

# held()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brick_parts.h]] · [include/fieldgeom/brep/brick_parts.h:59](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_parts.h:59)

```cpp
template <class R>
FG_HD R held(R v, R lo, R hi) {
  return v < lo ? lo : (v > hi ? hi : v);
}
```
<!-- context:end -->

## Connections
- [[dot-beats()]] - `calls` [EXTRACTED]
- [[dot-beats_box()]] - `calls` [EXTRACTED]
- [[FG_HD_1]] - `references` [EXTRACTED]
- [[brick_parts.h]] - `contains` [EXTRACTED]
- [[grow()_3]] - `calls` [INFERRED]
- [[near_to()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_11