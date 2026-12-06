---
source_file: "include/fieldgeom/compile/program.h"
type: "code"
community: "Community 142"
location: "L61"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_142
---

# bounds

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[program.h]] · [include/fieldgeom/compile/program.h:61](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/compile/program.h:61)

```cpp
  graph::NodeId source;        // the node this leaf came from, for identity
  std::uint32_t instance = 0;  // index into Program::instances
  Box3 bounds;                 // a world box that contains the leaf's surface
```
<!-- context:end -->

## Connections
- [[Leaf]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_142