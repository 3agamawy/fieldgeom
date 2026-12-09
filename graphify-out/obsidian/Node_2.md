---
source_file: "bench/freeform_trial.h"
type: "code"
community: "Community 245"
location: "L38"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_245
---

# Node

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::trial::Node` · in [[freeform_trial.h]] · [bench/freeform_trial.h:38](vscode://file/C:/Users/3agamawy/fieldgeom/bench/freeform_trial.h:38)

```cpp
struct Node {
  float lo[2][3], hi[2][3];  // the boxes of its two children, relative to the centre of the part
  std::uint32_t child[2];    // with the top bit: a piece
};
```
<!-- context:end -->

## Connections
- [[Part_1]] - `references` [EXTRACTED]
- [[child_2]] - `defines` [EXTRACTED]
- [[freeform_trial.h]] - `contains` [EXTRACTED]
- [[hi_11]] - `defines` [EXTRACTED]
- [[lo_11]] - `defines` [EXTRACTED]
- [[uint32_t_46]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_245