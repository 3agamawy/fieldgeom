---
source_file: "include/fieldgeom/brep/brick_tree.h"
type: "code"
community: "Community 160"
location: "L131"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_160
---

# FaceSum

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::brick::FaceSum` · in [[brick_tree.h]] · [include/fieldgeom/brep/brick_tree.h:131](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_tree.h:131)

```cpp
// A face and one child.
struct FaceSum {
  P<float> q;    // the foot of the centre
  float lower;   // the face is at least this far
  float upper;   // its surface is at most this far
  float own;     // what float32 may move q along the surface
  float wide;    // all feet of the cell are this near to q
  float limit;   // no piece of the boundary farther from q than this counts
  float lowest;  // the boundary is at least this far from q
  u32 ok;        // q is the one foot of the centre
  u32 told;      // a Vote, or kGone
};
```
<!-- context:end -->

## Connections
- [[Batch]] - `references` [EXTRACTED]
- [[P]] - `references` [EXTRACTED]
- [[brick_tree.h]] - `contains` [EXTRACTED]
- [[limit]] - `defines` [EXTRACTED]
- [[lower]] - `defines` [EXTRACTED]
- [[lowest_1]] - `defines` [EXTRACTED]
- [[ok_2]] - `defines` [EXTRACTED]
- [[own_1]] - `defines` [EXTRACTED]
- [[q_1]] - `defines` [EXTRACTED]
- [[told_1]] - `defines` [EXTRACTED]
- [[u32]] - `references` [EXTRACTED]
- [[upper_2]] - `defines` [EXTRACTED]
- [[wide]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_160