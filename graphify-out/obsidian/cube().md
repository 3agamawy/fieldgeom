---
source_file: "tests/cut_support.h"
type: "code"
community: "Community 367"
location: "L38"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_367
---

# cube()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[cut_support.h]] · [tests/cut_support.h:38](vscode://file/C:/Users/3agamawy/fieldgeom/tests/cut_support.h:38)

```cpp
// A cube with one corner at the origin.
inline graph::NodeId cube(graph::Graph& g, double size) {
  const graph::NodeId box = g.add(graph::Kind::Box, {}, {size, size, size});
  return g.add(graph::Kind::Transform, {box}, {size / 2, size / 2, size / 2});
}
```
<!-- context:end -->

## Connections
- [[Graph]] - `references` [EXTRACTED]
- [[NodeId]] - `references` [EXTRACTED]
- [[cusp_stock()]] - `calls` [EXTRACTED]
- [[cut_support.h]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_367