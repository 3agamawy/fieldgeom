---
source_file: "include/fieldgeom/brep/bezier.h"
type: "code"
community: "Community 6"
location: "L36"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_6
---

# pieces

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bezier.h]] · [include/fieldgeom/brep/bezier.h:36](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/bezier.h:36)

```cpp
  std::vector<IVec3> xyz;   // the control points, each multiplied by its weight
  std::vector<Interval> w;  // the weights, all positive
  std::vector<Piece> pieces;
```
<!-- context:end -->

## Connections
- [[PieceCurve]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_6