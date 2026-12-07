---
source_file: "include/fieldgeom/brep/brick_kernel.h"
type: "code"
community: "Community 170"
location: "L552"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_170
---

# std::uint32_t cell_of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::brick::std::uint32_t cell_of` · in [[brick_kernel.h]] · [include/fieldgeom/brep/brick_kernel.h:552](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_kernel.h:552)

```cpp
// The brick at a place given in whole steps of the finest level, as its place in View::cells.
FG_HD std::uint32_t cell_of(const View& view, std::uint32_t ix, std::uint32_t iy,
                            std::uint32_t iz) {
  int shift = kLevels - view.grid_level;
  std::uint32_t at =
      view.grid[(((iz >> shift) << view.grid_level | (iy >> shift)) << view.grid_level) |
                (ix >> shift)];
  while ((at & kLeafBit) == 0U) {
    --shift;
    at = view.nodes[at +
                    (((iz >> shift) & 1U) << 2 | ((iy >> shift) & 1U) << 1 | ((ix >> shift) & 1U))];
  }
  return at & ~kLeafBit;
}
```
<!-- context:end -->

## Connections
- [[FG_HD_2]] - `references` [EXTRACTED]
- [[View]] - `references` [EXTRACTED]
- [[brick_kernel.h]] - `contains` [EXTRACTED]
- [[uint32_t_16]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_170