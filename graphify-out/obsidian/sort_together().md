---
source_file: "src/view/cells.cpp"
type: "code"
community: "Community 246"
location: "L118"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_246
---

# sort_together()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[cells.cpp]] · [src/view/cells.cpp:118](vscode://file/C:/Users/3agamawy/fieldgeom/src/view/cells.cpp:118)

```cpp
void sort_together(std::vector<Cell>& cells, std::vector<std::uint8_t>& open) {
  std::vector<std::size_t> order(cells.size());
  for (std::size_t n = 0; n < order.size(); ++n) order[n] = n;
  std::sort(order.begin(), order.end(),
            [&](std::size_t a, std::size_t b) { return cells[a] < cells[b]; });
  std::vector<Cell> c(cells.size());
  std::vector<std::uint8_t> o(open.size());
  for (std::size_t n = 0; n < order.size(); ++n) {
    c[n] = cells[order[n]];
    o[n] = open[order[n]];
  }
  cells = std::move(c);
  open = std::move(o);
}
```
<!-- context:end -->

## Connections
- [[Cell_7]] - `references` [EXTRACTED]
- [[cells.cpp]] - `contains` [EXTRACTED]
- [[refill()_1]] - `calls` [EXTRACTED]
- [[surface_cells()]] - `calls` [EXTRACTED]
- [[uint8_t_8]] - `references` [EXTRACTED]
- [[vector_73]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_246