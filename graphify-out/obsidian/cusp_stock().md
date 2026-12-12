---
source_file: "tests/cut_support.h"
type: "code"
community: "Community 367"
location: "L53"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_367
---

# cusp_stock()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[cut_support.h]] · [tests/cut_support.h:53](vscode://file/C:/Users/3agamawy/fieldgeom/tests/cut_support.h:53)

```cpp
inline process::Stock cusp_stock() {
  graph::Graph g;
  const graph::NodeId root = cube(g, 20.0);
  process::Stock stock(g, root);
  stock.cut(sweep::ball_end(2.0, 10.0), cusp_moves());
  return stock;
}
```
<!-- context:end -->

## Connections
- [[Stock]] - `references` [EXTRACTED]
- [[cube()]] - `calls` [EXTRACTED]
- [[cusp_moves()]] - `calls` [EXTRACTED]
- [[cut_support.h]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_367