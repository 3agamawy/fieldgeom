---
source_file: "include/fieldgeom/brep/brick_parts.h"
type: "code"
community: "Community 318"
location: "L186"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_318
---

# FootT

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::brick::FootT` · in [[brick_parts.h]] · [include/fieldgeom/brep/brick_parts.h:186](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_parts.h:186)

```cpp
template <class R>
struct FootT {
  P<R> q;
  R dist;
  R rho;      // from the axis, or from the centre of a sphere
  R stretch;  // how much an error across the axis grows on the way to the surface
  bool ok;    // the foot is one point
};
```
<!-- context:end -->

## Connections
- [[dot-beats()]] - `references` [EXTRACTED]
- [[P]] - `references` [EXTRACTED]
- [[brick_parts.h]] - `contains` [EXTRACTED]
- [[dist_2]] - `defines` [EXTRACTED]
- [[ok_2]] - `defines` [EXTRACTED]
- [[q_2]] - `defines` [EXTRACTED]
- [[rho_1]] - `defines` [EXTRACTED]
- [[stretch_4]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_318