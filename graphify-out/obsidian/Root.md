---
source_file: "include/fieldgeom/brep/kernel.h"
type: "code"
community: "Community 141"
location: "L106"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_141
---

# Root

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::Root` · in [[kernel.h]] · [include/fieldgeom/brep/kernel.h:106](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/kernel.h:106)

```cpp
struct Root {
  Interval x;
  bool simple = false;  // exactly one root lies in x, and the polynomial changes sign there
};
```
<!-- context:end -->

## Connections
- [[Interval]] - `references` [EXTRACTED]
- [[kernel.h]] - `contains` [EXTRACTED]
- [[roots()]] - `references` [EXTRACTED]
- [[simple]] - `defines` [EXTRACTED]
- [[x_7]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_141