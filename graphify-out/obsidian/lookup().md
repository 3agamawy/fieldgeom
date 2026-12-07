---
source_file: "include/fieldgeom/brep/brick_kernel.h"
type: "code"
community: "Community 86"
location: "L629"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_86
---

# lookup()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brick_kernel.h]] · [include/fieldgeom/brep/brick_kernel.h:629](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_kernel.h:629)

```cpp
// The answer at a point of the world. Outside the cube the reference is asked.
FG_HD Answer lookup(const View& view, double px, double py, double pz) {
  const std::uint32_t at = cell_at(view, px, py, pz);
  if (at == kNoCell) {
    return Answer{};
  }
  const Cell& cell = view.cells[at];
  const V3 p{static_cast<float>(px - cell.x), static_cast<float>(py - cell.y),
             static_cast<float>(pz - cell.z)};
  const Answer o = evaluate(cell, view.words, p, view.allow, view.slack);
  return o.state == kSideOpen ? settle_side(view, px, py, pz, o) : o;
}
```
<!-- context:end -->

## Connections
- [[FG_HD_2]] - `references` [EXTRACTED]
- [[View]] - `references` [EXTRACTED]
- [[brick_kernel.h]] - `contains` [EXTRACTED]
- [[evaluate()_2]] - `calls` [EXTRACTED]
- [[score_pose()]] - `calls` [INFERRED]
- [[settle_side()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_86