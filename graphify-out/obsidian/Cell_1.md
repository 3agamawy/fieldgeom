---
source_file: "include/fieldgeom/view/cells.h"
type: "code"
community: "Community 246"
location: "L33"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_246
---

# Cell

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::view::Cell` · in [[cells.h]] · [include/fieldgeom/view/cells.h:33](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/view/cells.h:33)

```cpp
struct Cell {
  std::int32_t i = 0;
  std::int32_t j = 0;
  std::int32_t k = 0;
  friend constexpr auto operator<=>(const Cell&, const Cell&) = default;
};
```
<!-- context:end -->

## Connections
- [[dot-box()_5]] - `references` [EXTRACTED]
- [[dot-middle()_2]] - `references` [EXTRACTED]
- [[SurfaceCells]] - `references` [EXTRACTED]
- [[cells.h]] - `contains` [EXTRACTED]
- [[i]] - `defines` [EXTRACTED]
- [[int32_t_1]] - `references` [EXTRACTED]
- [[j]] - `defines` [EXTRACTED]
- [[k_3]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_246