---
source_file: "include/fieldgeom/brep/brick_tree.h"
type: "code"
community: "Community 120"
location: "L120"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_120
---

# CellSum

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::brick::CellSum` · in [[brick_tree.h]] · [include/fieldgeom/brep/brick_tree.h:120](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_tree.h:120)

```cpp
// What a child knows about the solid around its centre.
struct CellSum {
  Anchors<float> near;
  float upper;
};
```
<!-- context:end -->

## Connections
- [[Anchors]] - `references` [EXTRACTED]
- [[Batch]] - `references` [EXTRACTED]
- [[brick_tree.h]] - `contains` [EXTRACTED]
- [[near_2]] - `defines` [EXTRACTED]
- [[upper_1]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_120