---
source_file: "include/fieldgeom/sweep/sweep.h"
type: "code"
community: "Community 14"
location: "L78"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_14
---

# SweptRange

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::sweep::SweptRange` · in [[sweep.h]] · [include/fieldgeom/sweep/sweep.h:78](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/sweep/sweep.h:78)

```cpp
struct SweptRange {
  Interval value;  // encloses the field at every point of the box
  bool lower_ok = false;
  bool upper_ok = true;
};
```
<!-- context:end -->

## Connections
- [[dot-range()_10]] - `references` [EXTRACTED]
- [[dot-range_all()]] - `references` [EXTRACTED]
- [[Interval]] - `references` [EXTRACTED]
- [[Sweptover()]] - `references` [EXTRACTED]
- [[lower_ok]] - `defines` [EXTRACTED]
- [[sweep.h]] - `contains` [EXTRACTED]
- [[upper_ok]] - `defines` [EXTRACTED]
- [[value_5]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_14