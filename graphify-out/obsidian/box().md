---
source_file: "tests/graph_test.cpp"
type: "code"
community: "Community 219"
location: "L29"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_219
---

# box()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[graph_test.cpp]] · [tests/graph_test.cpp:29](vscode://file/C:/Users/3agamawy/fieldgeom/tests/graph_test.cpp:29)

```cpp
NodeId box(Graph& g) { return g.add(Kind::Box, {}, {2.0, 3.0, 4.0}); }
```
<!-- context:end -->

## Connections
- [[Graph]] - `references` [EXTRACTED]
- [[NodeId]] - `references` [EXTRACTED]
- [[TEST()_12]] - `calls` [EXTRACTED]
- [[graph_test.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_219