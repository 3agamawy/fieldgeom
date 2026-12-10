---
source_file: "include/fieldgeom/prim/formula.h"
type: "code"
community: "Community 288"
location: "L88"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_288
---

# View

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::prim::formula::View` · in [[primformula.h]] · [include/fieldgeom/prim/formula.h:88](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/prim/formula.h:88)

```cpp
struct View {
  const Step* steps = nullptr;
  std::uint32_t count = 0;
  std::uint32_t edge_count = 0;
  const Edge* edges = nullptr;  // null: they are not known (formula_edges.h)
  double centre[3] = {0.0, 0.0, 0.0};
  std::uint32_t spaces = 0;            // it has edges that are kSpace
  std::uint32_t grown = 0;             // it has a kOffset
  float cell[3] = {0.0F, 0.0F, 0.0F};  // of the map, see cell_of(). 0: there can be no map
  const Active* map = nullptr;         // what matters in each cell. Null: every step is done
};
```
<!-- context:end -->

## Connections
- [[Active]] - `references` [EXTRACTED]
- [[Edge_2]] - `references` [EXTRACTED]
- [[Step]] - `references` [EXTRACTED]
- [[active_in()]] - `references` [EXTRACTED]
- [[all_steps()]] - `references` [EXTRACTED]
- [[cell_3]] - `defines` [EXTRACTED]
- [[centre_5]] - `defines` [EXTRACTED]
- [[close_look()]] - `references` [EXTRACTED]
- [[count_10]] - `defines` [EXTRACTED]
- [[edge_count]] - `defines` [EXTRACTED]
- [[edges_5]] - `defines` [EXTRACTED]
- [[evaluate()_2]] - `references` [EXTRACTED]
- [[finish()]] - `references` [EXTRACTED]
- [[grown_2]] - `defines` [EXTRACTED]
- [[in_space()]] - `references` [EXTRACTED]
- [[map_12]] - `defines` [EXTRACTED]
- [[map_cell()]] - `references` [EXTRACTED]
- [[point()_1]] - `references` [EXTRACTED]
- [[primformula.h]] - `contains` [EXTRACTED]
- [[rim_look()]] - `references` [EXTRACTED]
- [[run()_2]] - `references` [EXTRACTED]
- [[spaces_1]] - `defines` [EXTRACTED]
- [[stduint32_t cell_of()_1]] - `references` [EXTRACTED]
- [[step_at()]] - `references` [EXTRACTED]
- [[steps_3]] - `defines` [EXTRACTED]
- [[uint32_t_56]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_288