---
source_file: "include/fieldgeom/brep/brick_tree.h"
type: "code"
community: "Community 129"
location: "L853"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_129
---

# lay_out()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brick_tree.h]] · [include/fieldgeom/brep/brick_tree.h:853](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_tree.h:853)

```cpp
// The level that is laid out flat.
template <class Exec>
void lay_out(Exec& run, int deepest, Tree<Exec>& tree) {
  const int level = std::min(6, deepest);
  tree.grid_level = level;
  const u32 n = 1U << (3 * level);
  u32* grid = tree.grid.resize(n);
  const u32* nodes = tree.nodes.data();
  if (!run.ok()) {
    return;
  }
  run(n, [=] FG_STEP(u32 i) {
    const u32 mask = (1U << level) - 1U;
    const u32 x = i & mask;
    const u32 y = (i >> level) & mask;
    const u32 z = i >> (2 * level);
    u32 at = 0;
    for (int shift = level - 1; shift >= 0 && (at & kLeafBit) == 0U; --shift) {
      at = nodes[at + (((z >> shift) & 1U) << 2 | ((y >> shift) & 1U) << 1 | ((x >> shift) & 1U))];
    }
    grid[i] = at;
  });
}
```
<!-- context:end -->

## Connections
- [[Tree]] - `references` [EXTRACTED]
- [[brick_tree.h]] - `contains` [EXTRACTED]
- [[build_tree()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_129