---
source_file: "include/fieldgeom/brep/brick_patch.h"
type: "code"
community: "Community 260"
location: "L47"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_260
---

# TrimNode

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::brick::TrimNode` · in [[brick_patch.h]] · [include/fieldgeom/brep/brick_patch.h:47](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_patch.h:47)

```cpp
struct TrimNode {
  float lo[2], hi[2];
  float band;              // the widest of the sides below it
  std::uint32_t child[2];  // kNoTrim: a leaf
  std::uint32_t first, count;
};
```
<!-- context:end -->

## Connections
- [[Engine]] - `references` [EXTRACTED]
- [[Patches]] - `references` [EXTRACTED]
- [[Pieces]] - `references` [EXTRACTED]
- [[Tables]] - `references` [EXTRACTED]
- [[band_1]] - `defines` [EXTRACTED]
- [[brick_patch.h]] - `contains` [EXTRACTED]
- [[child_3]] - `defines` [EXTRACTED]
- [[count_8]] - `defines` [EXTRACTED]
- [[first_8]] - `defines` [EXTRACTED]
- [[hi_13]] - `defines` [EXTRACTED]
- [[lo_14]] - `defines` [EXTRACTED]
- [[uint32_t_103]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_260