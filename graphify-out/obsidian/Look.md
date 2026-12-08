---
source_file: "include/fieldgeom/prim/formula.h"
type: "code"
community: "Community 302"
location: "L980"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_302
---

# Look

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::prim::formula::Look` · in [[primformula.h]] · [include/fieldgeom/prim/formula.h:980](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/prim/formula.h:980)

```cpp
// How closely to look for the end that is missing.
enum Look {
  kQuick,  // only behind the nearest place of one shape
  kEdges,  // and by all faces and edges, for designs that have them, and none that is a kSpace
  kAll     // and for the others by the rim
};
```
<!-- context:end -->

## Connections
- [[kAll]] - `case_of` [EXTRACTED]
- [[kEdges]] - `case_of` [EXTRACTED]
- [[kQuick]] - `case_of` [EXTRACTED]
- [[primformula.h]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_302