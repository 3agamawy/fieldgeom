---
source_file: "include/fieldgeom/brep/brick_parts.h"
type: "code"
community: "Community 198"
location: "L289"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_198
---

# NearT

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::brick::NearT` · in [[brick_parts.h]] · [include/fieldgeom/brep/brick_parts.h:289](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_parts.h:289)

```cpp
template <class R>
struct NearT {
  P<R> x;
  R dist;
  R w;
  bool on;  // it may speak: the nearest point is between the ends, or another link goes on there
};
```
<!-- context:end -->

## Connections
- [[P]] - `references` [EXTRACTED]
- [[brick_parts.h]] - `contains` [EXTRACTED]
- [[dist_1]] - `defines` [EXTRACTED]
- [[on_1]] - `defines` [EXTRACTED]
- [[w_2]] - `defines` [EXTRACTED]
- [[x_10]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_198