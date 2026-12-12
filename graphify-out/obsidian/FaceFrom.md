---
source_file: "include/fieldgeom/compile/program.h"
type: "code"
community: "Community 143"
location: "L57"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_143
---

# FaceFrom

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::compile::FaceFrom` · in [[program.h]] · [include/fieldgeom/compile/program.h:57](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/compile/program.h:57)

```cpp
// The piece of a design that a face comes from: its node, the node's face and its placement.
struct FaceFrom {
  graph::NodeId source;
  std::uint32_t face = 0;
  std::uint32_t instance = 0;
};
```
<!-- context:end -->

## Connections
- [[dot-origin()]] - `references` [EXTRACTED]
- [[Leaf]] - `references` [EXTRACTED]
- [[NodeId]] - `references` [EXTRACTED]
- [[face_6]] - `defines` [EXTRACTED]
- [[instance_2]] - `defines` [EXTRACTED]
- [[named()]] - `references` [EXTRACTED]
- [[program.h]] - `contains` [EXTRACTED]
- [[source_2]] - `defines` [EXTRACTED]
- [[uint32_t_18]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_143