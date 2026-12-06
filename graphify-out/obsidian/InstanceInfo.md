---
source_file: "include/fieldgeom/compile/program.h"
type: "code"
community: "Community 120"
location: "L77"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_120
---

# InstanceInfo

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::compile::InstanceInfo` · in [[program.h]] · [include/fieldgeom/compile/program.h:77](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/compile/program.h:77)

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
- [[NodeId]] - `references` [EXTRACTED]
- [[Program]] - `references` [EXTRACTED]
- [[path_3]] - `defines` [EXTRACTED]
- [[program.h]] - `contains` [EXTRACTED]
- [[vector_11]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_120