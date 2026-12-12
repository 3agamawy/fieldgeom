---
source_file: "tests/cut_support.h"
type: "code"
community: "Community 367"
location: "L45"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_367
---

# cusp_moves()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[cut_support.h]] · [tests/cut_support.h:45](vscode://file/C:/Users/3agamawy/fieldgeom/tests/cut_support.h:45)

```cpp
// The case of docs/specs/C1.md: a cube of 20 mm, a ball end of radius 2 mm, 41 moves along +x
// from x = -4 to 24 at y = 8.0, 8.1, ..., 12.0, the tip at z = 19.
inline std::vector<sweep::Move> cusp_moves() {
  std::vector<sweep::Move> moves;
  for (int j = 0; j <= 40; ++j) {
    const double y = 8.0 + 0.1 * j;
    moves.push_back({{-4.0, y, 19.0}, {24.0, y, 19.0}});
  }
  return moves;
}
```
<!-- context:end -->

## Connections
- [[Move_8]] - `references` [EXTRACTED]
- [[cusp_stock()]] - `calls` [EXTRACTED]
- [[cut_support.h]] - `contains` [EXTRACTED]
- [[vector_116]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_367