---
source_file: "include/fieldgeom/graph/graph.h"
type: "code"
community: "Community 18"
location: "L127"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_18
---

# .restore()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::graph::Graph::restore` · in [[graph.h]] · [include/fieldgeom/graph/graph.h:127](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/graph/graph.h:127)

```cpp
  // A graph from stored nodes and parameters, with the ids they were stored with
  // (graph/shape.h). False, with `out` untouched, unless the ids are above 0 and increasing and
  // the two next ids are above every id in use.
  static bool restore(std::vector<Node> nodes, std::vector<Param> params, std::uint64_t next_node,
                      std::uint64_t next_param, Graph& out);
```
<!-- context:end -->

## Connections
- [[Graph]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_18