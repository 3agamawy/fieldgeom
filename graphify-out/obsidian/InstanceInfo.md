---
source_file: "include/fieldgeom/compile/program.h"
type: "code"
community: "Community 222"
location: "L117"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_222
---

# InstanceInfo

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::compile::InstanceInfo` · in [[program.h]] · [include/fieldgeom/compile/program.h:117](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/compile/program.h:117)

```cpp
// One placement of a sub-shape: the Transform and Scale nodes above it, outermost first. Leaves
// below the same nodes share an entry. Entry 0 is "placed nowhere": no transform above.
struct InstanceInfo {
  std::vector<graph::NodeId> path;
  friend bool operator==(const InstanceInfo&, const InstanceInfo&) = default;
};
```
<!-- context:end -->

## Connections
- [[dot-keep()_1]] - `references` [EXTRACTED]
- [[NodeId]] - `references` [EXTRACTED]
- [[Program]] - `references` [EXTRACTED]
- [[compile()]] - `references` [EXTRACTED]
- [[path_6]] - `defines` [EXTRACTED]
- [[program.h]] - `contains` [EXTRACTED]
- [[vector_66]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_222