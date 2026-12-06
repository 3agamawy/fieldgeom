---
source_file: "include/fieldgeom/brep/kernel.h"
type: "code"
community: "Product Readiness and Identity"
location: "L40"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Product_Readiness_and_Identity
---

# a

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[kernel.h]] · [include/fieldgeom/brep/kernel.h:40](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/brep/kernel.h:40)

```cpp
  CurveKind kind = CurveKind::Line;  // Line, Circle or Ellipse
  Frame3 frame;                      // line: origin + t * x
  double a = 0.0;                    // circle: the radius. Ellipse: the half axis along x
```
<!-- context:end -->

## Connections
- [[Stretch]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Product_Readiness_and_Identity