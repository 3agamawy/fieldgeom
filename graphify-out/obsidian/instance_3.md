---
source_file: "include/fieldgeom/compile/program.h"
type: "code"
community: "Community 143"
location: "L69"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_143
---

# instance

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[program.h]] · [include/fieldgeom/compile/program.h:69](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/compile/program.h:69)

```cpp
  std::uint32_t resource = 0;  // FaceSet: index into Program::face_sets
  graph::NodeId source;        // the node this leaf came from, for identity
  std::uint32_t instance = 0;  // index into Program::instances
```
<!-- context:end -->

## Connections
- [[Leaf]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_143