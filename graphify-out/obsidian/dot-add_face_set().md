---
source_file: "include/fieldgeom/graph/graph.h"
type: "code"
community: "Community 35"
location: "L118"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_35
---

# .add_face_set()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::graph::Graph::add_face_set` · in [[graph.h]] · [include/fieldgeom/graph/graph.h:118](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/graph/graph.h:118)

```cpp
  // An imported solid. `exact` records what the importer found: every face is of a kind the kernel
  // evaluates exactly and the shell is closed and consistent.
  NodeId add_face_set(const ResourceId& solid, bool exact, std::string_view name = {});
```
<!-- context:end -->

## Connections
- [[Graph]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_35