---
source_file: "include/fieldgeom/brep/brick_tree.h"
type: "code"
community: "Community 66"
location: "L101"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_66
---

# Tree

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::brick::Tree` · in [[brick_tree.h]] · [include/fieldgeom/brep/brick_tree.h:101](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_tree.h:101)

```cpp
template <class Exec>
struct Tree {
  template <class T>
  using Array = typename Exec::template Array<T>;
  explicit Tree(Exec& run)
      : grid(run), nodes(run), cells(run), words(run), places(run), open(run) {}

  Array<u32> grid;
  Array<u32> nodes;
  Array<Cell> cells;
  Array<float> words;
  Array<Place> places;  // of the cells
  Array<u32> open;      // of the cells: the surface may pass through
  u32 blocks = 0;
  u32 cell_count = 0;
  u32 word_count = 0;
  int grid_level = 0;
};
```
<!-- context:end -->

## Connections
- [[dot-Tree()]] - `method` [EXTRACTED]
- [[Array_15]] - `references` [EXTRACTED]
- [[Cell_16]] - `references` [EXTRACTED]
- [[Engine]] - `references` [EXTRACTED]
- [[Place_1]] - `references` [EXTRACTED]
- [[blocks]] - `defines` [EXTRACTED]
- [[brick_tree.h]] - `contains` [EXTRACTED]
- [[build_all()]] - `references` [EXTRACTED]
- [[build_tree()]] - `references` [EXTRACTED]
- [[cell_count]] - `defines` [EXTRACTED]
- [[cells_10]] - `defines` [EXTRACTED]
- [[grid_3]] - `defines` [EXTRACTED]
- [[grid_level_1]] - `defines` [EXTRACTED]
- [[grow()_2]] - `references` [EXTRACTED]
- [[lay_out()]] - `references` [EXTRACTED]
- [[nodes_7]] - `defines` [EXTRACTED]
- [[open_16]] - `defines` [EXTRACTED]
- [[places_2]] - `defines` [EXTRACTED]
- [[sides()_1]] - `references` [EXTRACTED]
- [[u32]] - `references` [EXTRACTED]
- [[word_count]] - `defines` [EXTRACTED]
- [[words_3]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_66