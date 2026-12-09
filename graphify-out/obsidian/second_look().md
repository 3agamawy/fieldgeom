---
source_file: "include/fieldgeom/brep/brick_fine.h"
type: "code"
community: "Community 301"
location: "L72"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Community_301
---

# second_look()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brick_fine.h]] · [include/fieldgeom/brep/brick_fine.h:72](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/brick_fine.h:72)

```cpp
FG_HD Answer second_look(const View& view, double px, double py, double pz) {
  const std::uint32_t at = cell_at(view, px, py, pz);
  const Cell& cell = view.cells[at];
  const V3 p{static_cast<float>(px - cell.x), static_cast<float>(py - cell.y),
             static_cast<float>(pz - cell.z)};
  const Answer o = evaluate(cell, view.words, p, view.allow, view.slack,
                            FineVote{view.fine, P<double>{px, py, pz}});
  return o.state == kSideOpen ? settle_side(view, px, py, pz, o) : o;
}
```
<!-- context:end -->

## Connections
- [[FG_HD_2]] - `references` [EXTRACTED]
- [[View_13]] - `references` [EXTRACTED]
- [[brick_fine.h]] - `contains` [EXTRACTED]
- [[evaluate()_4]] - `calls` [INFERRED]
- [[lookup()]] - `calls` [INFERRED]
- [[score_solid()]] - `calls` [INFERRED]
- [[settle_side()]] - `calls` [INFERRED]

#graphify/code #graphify/INFERRED #community/Community_301