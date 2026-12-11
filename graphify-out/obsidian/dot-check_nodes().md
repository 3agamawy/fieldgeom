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

# .check_nodes()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::graph::Graph::check_nodes` · in [[graph.h]] · [include/fieldgeom/graph/graph.h:154](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/graph/graph.h:154)

```cpp
  // What is wrong with each node taken by itself, also one that no shape uses: its kind, how many
  // inputs and numbers it has, and the numbers. Empty when nothing is. The reader of a shape file
  // asks this, so that a file is never half understood.
  std::vector<Diagnostic> check_nodes() const;
```
<!-- context:end -->

## Connections
- [[Graph]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_35