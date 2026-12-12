---
source_file: "src/view/cells.cpp"
type: "code"
community: "Community 246"
location: "L20"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_246
---

# box_of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[cells.cpp]] · [src/view/cells.cpp:20](vscode://file/C:/Users/3agamawy/fieldgeom/src/view/cells.cpp:20)

```cpp
Box3 box_of(const Cell& c, double side) {
  return {{c.i * side, c.j * side, c.k * side},
          {(c.i + 1) * side, (c.j + 1) * side, (c.k + 1) * side}};
}
```
<!-- context:end -->

## Connections
- [[Box3]] - `references` [EXTRACTED]
- [[Cell_7]] - `references` [EXTRACTED]
- [[cells.cpp]] - `contains` [EXTRACTED]
- [[descend()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_246