---
source_file: "include/fieldgeom/brep/tessellate.h"
type: "code"
community: "Bounding Box Reach"
location: "L45"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Bounding_Box_Reach
---

# Arc

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::Reach::Arc` · in [[tessellate.h]] · [include/fieldgeom/brep/tessellate.h:45](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/tessellate.h:45)

```cpp
  struct Arc {  // an edge on a circle or an ellipse: frame.origin + a cos t x + b sin t y
    Frame3 frame;
    double a = 0.0, b = 0.0, t0 = 0.0, t1 = 0.0;
  };
```
<!-- context:end -->

## Connections
- [[Frame3]] - `references` [EXTRACTED]
- [[Reach]] - `contains` [EXTRACTED]
- [[a]] - `defines` [EXTRACTED]
- [[b]] - `defines` [EXTRACTED]
- [[frame_2]] - `defines` [EXTRACTED]
- [[t0_2]] - `defines` [EXTRACTED]
- [[t1_2]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Bounding_Box_Reach