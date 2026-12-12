---
source_file: "include/fieldgeom/graph/graph.h"
type: "code"
community: "Community 35"
location: "L154"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_35
---

# .validate()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::graph::Graph::validate` · in [[graph.h]] · [include/fieldgeom/graph/graph.h:154](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/graph/graph.h:154)

```cpp
  // Everything wrong with the graph under `root`. Empty when it can be compiled. Sizes of
  // primitives and imported data are checked later, by compile, which knows them.
  std::vector<Diagnostic> validate(NodeId root) const;
```
<!-- context:end -->

## Connections
- [[dot-read()_2]] - `calls` [INFERRED]
- [[Graph]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_35