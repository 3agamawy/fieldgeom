---
source_file: "include/fieldgeom/brep/brick_kernel.h"
type: "code"
community: "Community 86"
location: "L677"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_86
---

# lookup()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brick_kernel.h]] · [include/fieldgeom/brep/brick_kernel.h:677](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_kernel.h:677)

```cpp
// The answer at a point of the world. Outside the cube the reference is asked.
template <bool kPatches = true>
FG_HD Answer lookup(const View& view, double px, double py, double pz) {
  const std::uint32_t at = cell_at(view, px, py, pz);
  if (at == kNoCell) {
    return Answer{};
  }
  const Cell& cell = view.cells[at];
  const V3 p{static_cast<float>(px - cell.x), static_cast<float>(py - cell.y),
             static_cast<float>(pz - cell.z)};
  const Answer o = evaluate<kPatches>(view, cell, p);
  return o.state == kSideOpen ? settle_side<kPatches>(view, px, py, pz, o) : o;
}
```
<!-- context:end -->

## Connections
- [[FG_HD_7]] - `references` [EXTRACTED]
- [[View]] - `references` [EXTRACTED]
- [[brick_kernel.h]] - `contains` [EXTRACTED]
- [[evaluate()_5]] - `calls` [EXTRACTED]
- [[settle_side()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_86