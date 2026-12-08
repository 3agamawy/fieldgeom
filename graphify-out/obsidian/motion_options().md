---
source_file: "include/fieldgeom/brep/bricks.h"
type: "code"
community: "Community 158"
location: "L42"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_158
---

# motion_options()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bricks.h]] · [include/fieldgeom/brep/bricks.h:42](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/bricks.h:42)

```cpp
// For scores of motions (brick_score.h): a cube that has room for the tool and its holder, and an
// error that may grow with the distance, to 0.001 mm at 100 mm.
inline BrickOptions motion_options() {
  BrickOptions o;
  o.margin = 1.0;
  o.far_error = 1e-5;
  return o;
}
```
<!-- context:end -->

## Connections
- [[BrickOptions]] - `references` [EXTRACTED]
- [[bricks.h]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_158