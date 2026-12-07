---
source_file: "include/fieldgeom/brep/kernel.h"
type: "code"
community: "Brief, Phases and Plan"
location: "L27"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Brief_Phases_and_Plan
---

# Dir2

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::Dir2` · in [[kernel.h]] · [include/fieldgeom/brep/kernel.h:27](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/kernel.h:27)

```cpp
// A direction in the plane of a curve: (cos t, sin t) times any positive length.
struct Dir2 {
  double c = 1.0;
  double s = 0.0;
};
```
<!-- context:end -->

## Connections
- [[Stretch]] - `references` [EXTRACTED]
- [[arc_between()]] - `references` [EXTRACTED]
- [[c_1]] - `defines` [EXTRACTED]
- [[kernel.h]] - `contains` [EXTRACTED]
- [[s]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Brief_Phases_and_Plan