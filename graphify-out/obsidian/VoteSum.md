---
source_file: "include/fieldgeom/brep/brick_tree.h"
type: "code"
community: "Community 120"
location: "L125"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_120
---

# VoteSum

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::brick::VoteSum` · in [[brick_tree.h]] · [include/fieldgeom/brep/brick_tree.h:125](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_tree.h:125)

```cpp
// What a chunk of a face's boundary says about a foot point.
struct VoteSum {
  Anchors<float> near;
  float lowest, nearest, in, out, tau;
};
```
<!-- context:end -->

## Connections
- [[Anchors]] - `references` [EXTRACTED]
- [[Batch]] - `references` [EXTRACTED]
- [[brick_tree.h]] - `contains` [EXTRACTED]
- [[in_1]] - `defines` [EXTRACTED]
- [[lowest]] - `defines` [EXTRACTED]
- [[near_3]] - `defines` [EXTRACTED]
- [[nearest_2]] - `defines` [EXTRACTED]
- [[out_3]] - `defines` [EXTRACTED]
- [[tau]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_120